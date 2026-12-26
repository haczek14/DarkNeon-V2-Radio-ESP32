// DarkNeon V2 by Haczek - (c) 2026 Haczek. Wszelkie prawa zastrzezone. Patrz LICENSE.txt.
// ui.h - cala grafika DarkNeon V2 (ekran startowy, glowny, korektor). Dolaczany z radio_esp32s3.ino
// Wszystkie teksty sa wygladzone (antyaliasing) i skladane w pamieci, a na ekran trafiaja jednym przeslaniem,
// dzieki temu nie ma migotania ani "szarpania".
#pragma once
#include <math.h>
#include "fonts.h"
#include "WxIcons.h"
#include "BgPhoto.h"

// ===================== BUFORY =====================
#define TB_PX (480 * 44)
#define BIG_PX 40000
#define RING_S 160
#define CX 240
#define CY 154
static uint16_t *tb = nullptr, *bigBuf = nullptr, *ringBase = nullptr, *ringOut = nullptr;
static uint16_t ib[64 * 48];

// ---- uklad ekranu glownego (edytowany ze strony WWW, zakladka "Uklad") ----
// grupy: 0 zegar, 1 Wi-Fi, 2 glosnosc, 3 panel pogody, 4 panel "Teraz gra", 5 dolne lewe pole, 6 srodkowa pastylka, 7 dolne prawe pole
#define LO_N 8
static int16_t LO[LO_N][3];            // dx, dy, krok rozmiaru czcionki glownego tekstu grupy
static int BGY = 244, BGH = 36;         // obłok w tle: srodek (y) i polowa wysokosci
static const int16_t LOB[LO_N][4] = {{139, 6, 202, 64}, {10, 22, 112, 26}, {360, 22, 118, 26}, {6, 79, 156, 177}, {318, 79, 156, 177}, {6, 265, 189, 47}, {207, 244, 66, 58}, {285, 265, 189, 47}};
static const char *LO_NAMES[LO_N] = {"Zegar", "Wi-Fi (dBm)", "Głośność", "Panel pogody", "Panel „Teraz gra”", "Dolne lewe pole", "Środek (NA ŻYWO)", "Dolne prawe pole"};
#define GX(g) (LO[g][0])
#define GY(g) (LO[g][1])
// ---- elementy (pojedyncze napisy, ikony, linie) - kazdy ma wlasne przesuniecie, rozmiar, grubosc i widocznosc ----
enum { E_TIME, E_DATE, E_CITY, E_PIN, E_WXICO, E_TEMP, E_TEMPC, E_DESC, E_MIN, E_MAX, E_DIV, E_HUMICO, E_HUM, E_WINDICO, E_WIND,
       E_NOWLBL, E_NOTEICO, E_ARTIST, E_TITLE, E_SPEC, E_PROG, E_PTIME, E_BUF, E_STAR, E_COUNT, E_CODEC, E_BITRATE, E_STATION, E_N };
static int16_t LE[E_N][4];             // dx, dy, krok rozmiaru, flagi (bit0 = ukryj, bit1 = odwroc grubosc)
static const int16_t LEB[E_N][4] = {{144, 8, 192, 40}, {141, 48, 198, 18}, {40, 88, 116, 18}, {20, 88, 14, 18}, {14, 108, 62, 48}, {76, 114, 68, 42}, {145, 119, 12, 18},
  {16, 159, 140, 18}, {14, 178, 70, 18}, {88, 178, 70, 18}, {16, 200, 138, 3}, {18, 210, 12, 16}, {38, 210, 118, 18}, {16, 232, 18, 14}, {38, 230, 118, 18},
  {340, 88, 90, 15}, {444, 83, 16, 20}, {340, 108, 120, 28}, {340, 137, 120, 22}, {340, 176, 120, 40}, {340, 224, 120, 5}, {340, 232, 56, 15}, {396, 232, 64, 15},
  {16, 280, 18, 18}, {42, 279, 60, 20}, {104, 279, 46, 20}, {142, 279, 42, 20}, {297, 279, 165, 20}};
static const uint8_t LEP[E_N] = {0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 7};
// ustawienia fabryczne ukladu (Twoj uklad): "Przywroc domyslny" wraca do nich, zapisany uklad z panelu ma pierwszenstwo
static const int16_t LODEF[LO_N][3] = {{0,0,0},{0,0,0},{0,0,0},{0,0,0},{0,0,0},{0,0,0},{0,-6,0},{0,0,0}};
static const int16_t LEDEF[E_N][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{2,0,0,0},{-4,-2,0,0},{-2,0,0,0},{-2,0,0,0},{0,0,0,0}};
static void layoutDefaults() {
  for (int g = 0; g < LO_N; g++) for (int k = 0; k < 3; k++) LO[g][k] = LODEF[g][k];
  for (int e = 0; e < E_N; e++) for (int k = 0; k < 4; k++) LE[e][k] = LEDEF[e][k];
}
#define EH(e) (LE[e][3] & 1)
#define EX(e, g) (GX(g) + LE[e][0])
#define EY(e, g) (GY(g) + LE[e][1])
static void loClamp() {
  for (int g = 0; g < LO_N; g++) {
    int x = LOB[g][0], y = LOB[g][1], w = LOB[g][2], h = LOB[g][3];
    LO[g][0] = constrain((int)LO[g][0], -x, 480 - x - w); LO[g][1] = constrain((int)LO[g][1], -y, 320 - y - h); LO[g][2] = 0;
  }
  for (int e = 0; e < E_N; e++) {
    int g = LEP[e], x = LEB[e][0] + GX(g), y = LEB[e][1] + GY(g), w = LEB[e][2], h = LEB[e][3];
    LE[e][0] = constrain((int)LE[e][0], -x, 480 - x - w); LE[e][1] = constrain((int)LE[e][1], -y, 320 - y - h);
    LE[e][2] = constrain((int)LE[e][2], -4, 4); LE[e][3] &= 3;
  }
  BGY = constrain(BGY, 100, 320); BGH = constrain(BGH, 10, 90);
}

// dlugie rysowanie nie moze zatrzymac dzwieku: co pewien czas podajemy dane do dekodera
static inline void pumpAudio() { if (audioLoopOn) callLoop(audio, 0); }

static void *allocBuf(size_t bytes) {
  void *p = psramFound() ? ps_malloc(bytes) : nullptr;
  return p ? p : malloc(bytes);
}
// Lustrzany bufor ekranu (PSRAM) - podglad radia na zywo w panelu WWW. Kazde rysowanie na ekran trafia tez do mirCv.
static Arduino_Canvas *mirCv = nullptr; static Arduino_GFX *mirSkipGfx = nullptr;
static uint32_t mirSnapUntil = 0;   // okno, w ktorym odbijamy tez ruchome elementy (ustawiane przez zapytanie o podglad)
static bool mirDyn = true;
#define GF(fn, ...) do { gfx->fn(__VA_ARGS__); if (mirCv && mirDyn && gfx != mirSkipGfx) mirCv->fn(__VA_ARGS__); } while (0)
static void mirInit() {
  if (mirCv) return;
  mirCv = new Arduino_Canvas(480, 320, (Arduino_G *)gfx);
  if (!mirCv->begin(GFX_SKIP_OUTPUT_BEGIN)) { delete mirCv; mirCv = nullptr; return; }
  mirCv->fillScreen(0x0000);
}
static bool uiInit() {
  tb = (uint16_t *)allocBuf(TB_PX * 2);
  bigBuf = (uint16_t *)allocBuf(BIG_PX * 2);
  ringBase = (uint16_t *)allocBuf(RING_S * RING_S * 2);
  ringOut = (uint16_t *)allocBuf(RING_S * RING_S * 2);
  return tb && bigBuf && ringBase && ringOut;
}

// ===================== KOLORY =====================
static inline float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
static inline uint8_t a8(float a) { return (uint8_t)(clamp01(a) * 255.0f + 0.5f); }
static inline uint16_t blend565(uint16_t d, uint16_t s, uint8_t a) {
  uint32_t a5 = (a + 4) >> 3;
  uint32_t d32 = (d | ((uint32_t)d << 16)) & 0x07E0F81F;
  uint32_t s32 = (s | ((uint32_t)s << 16)) & 0x07E0F81F;
  uint32_t r = ((((s32 - d32) * a5) >> 5) + d32) & 0x07E0F81F;
  return (uint16_t)((r >> 16) | r);
}
static inline uint16_t lerp565(uint32_t c1, uint32_t c2, float t) { return blend565(rgb(c1), rgb(c2), a8(t)); }

// Tlo: nocne niebo z lekka poswiata przy horyzoncie
static bool photoBg = false;   // true: zdjecie w tle (ekran glowny i pogoda), false: proceduralne tlo (korektor, ustawienia)
static uint16_t bgAt(int x, int y) {
  if (photoBg) { x = constrain(x, 0, 479); y = constrain(y, 0, 319); return pgm_read_word(&BG_PHOTO[y * 480 + x]); }
  float fy = y * (1.0f / 320.0f);
  float r = 3 + fy * 7, g = 6 + fy * 10, b = 14 + fy * 30;
  float dx = (x - 240) * (1.0f / 170.0f), dy = (y - BGY) * (1.0f / BGH);
  float t = 1.0f - (dx * dx + dy * dy);
  if (t > 0) { t *= t; r += 70 * t; g += 36 * t; b += 6 * t; }
  static const uint8_t BAYER[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};  // rozpraszanie, zeby gradient nie mial pasow
  float dth = (BAYER[(y & 3) * 4 + (x & 3)] + 0.5f) / 16.0f;
  int ri = (int)(r + dth * 8), gi = (int)(g + dth * 4), bi = (int)(b + dth * 8);
  if (ri > 255) ri = 255;
  if (gi > 255) gi = 255;
  if (bi > 255) bi = 255;
  return (ri & 0xF8) << 8 | (gi & 0xFC) << 3 | (bi >> 3);
}
static void drawBackground() {
  for (int y0 = 0; y0 < 320; y0 += 16) {
    for (int yy = 0; yy < 16; yy++) for (int x = 0; x < 480; x++) tb[yy * 480 + x] = bgAt(x, y0 + yy);
    GF(draw16bitRGBBitmap, 0, y0, tb, 480, 16);
    pumpAudio();
  }
}

// ===================== TEKST WYGLADZONY =====================
static uint32_t u8next(const String &s, size_t &i) {
  uint8_t c = s[i++];
  if (c < 0x80) return c;
  int n = (c & 0xE0) == 0xC0 ? 1 : ((c & 0xF0) == 0xE0 ? 2 : 3);
  uint32_t cp = c & (0x3F >> n);
  while (n-- && i < s.length()) cp = (cp << 6) | (s[i++] & 0x3F);
  return cp;
}
static const AAGlyph *findG(const AAFont &f, uint32_t cp) {
  int lo = 0, hi = f.n - 1;
  while (lo <= hi) {
    int m = (lo + hi) >> 1;
    if (f.g[m].cp == cp) return &f.g[m];
    if (f.g[m].cp < cp) lo = m + 1; else hi = m - 1;
  }
  return nullptr;
}
static int aaWidth(const AAFont &f, const String &s) {
  size_t i = 0; int sum = 0;
  while (i < s.length()) {
    const AAGlyph *g = findG(f, u8next(s, i));
    if (!g) g = findG(f, '?');
    if (g) sum += g->adv;
  }
  return (sum + 8) >> 4;
}
static String fitText(const AAFont &f, String s, int maxW) {
  if (aaWidth(f, s) <= maxW) return s;
  while (s.length() > 1) {
    int i = s.length() - 1;
    while (i > 0 && (((uint8_t)s[i]) & 0xC0) == 0x80) i--;
    s.remove(i);
    if (aaWidth(f, s + "…") <= maxW) return s + "…";
  }
  return s;
}
static void aaDraw(uint16_t *buf, int bw, int bh, int pen16, int base, const AAFont &f, const String &s, uint16_t fg) {
  size_t i = 0;
  while (i < s.length()) {
    const AAGlyph *g = findG(f, u8next(s, i));
    if (!g) g = findG(f, '?');
    if (!g) continue;
    if (g->w) {
      int gx = ((pen16 + 8) >> 4) + g->xo, gy = base + g->yo;
      const uint8_t *bm = f.bmp + g->off;
      for (int y = 0; y < g->h; y++) {
        int py = gy + y;
        if (py < 0 || py >= bh) continue;
        uint16_t *row = buf + py * bw;
        for (int x = 0; x < g->w; x++) {
          uint8_t a = bm[y * g->w + x];
          if (!a) continue;
          int px = gx + x;
          if (px < 0 || px >= bw) continue;
          row[px] = a >= 250 ? fg : blend565(row[px], fg, a);
        }
      }
    }
    pen16 += g->adv;
  }
}
// align: 0 lewo, 1 srodek, 2 prawo; scroll >= 0 = plynne przewijanie (w pikselach)
static bool underOn = false;   // true: napisy/ikony skladane na prawdziwym tle (zdjecie + panele), a nie na plaskim kolorze
static uint16_t underAt(int sx, int sy);
static void aaText(int x, int base, const AAFont &f, const String &s, uint16_t fg, uint16_t bg, int w, int align = 0, int scroll = -1, int gap = 0) {
  int h = f.lh;
  if (w * h > TB_PX || w <= 0) return;
  if (underOn) { int y0 = base - f.asc; for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) tb[py * w + px] = underAt(x + px, y0 + py); }
  else for (int i = 0; i < w * h; i++) tb[i] = bg;
  if (scroll < 0) {
    String v = fitText(f, s, w);
    int tw = aaWidth(f, v);
    int st = align == 0 ? 0 : (align == 1 ? (w - tw) / 2 : w - tw);
    aaDraw(tb, w, h, st * 16, f.asc, f, v, fg);
  } else {
    int tw = aaWidth(f, s);
    aaDraw(tb, w, h, -scroll * 16, f.asc, f, s, fg);
    aaDraw(tb, w, h, (-scroll + tw + gap) * 16, f.asc, f, s, fg);
  }
  GF(draw16bitRGBBitmap, x, base - f.asc, tb, w, h);
}

static int adv16(const AAFont &f, const String &s) {
  size_t i = 0; int sum = 0;
  while (i < s.length()) { const AAGlyph *g = findG(f, u8next(s, i)); if (!g) g = findG(f, '?'); if (g) sum += g->adv; }
  return sum;
}
// kilka fragmentow tekstu w roznych kolorach w jednej linii (wysrodkowane lub do lewej)
static void aaSegs(int x, int base, const AAFont &f, const String *txt, const uint16_t *col, int n, uint16_t bg, int w, int align) {
  int h = f.lh; if (w * h > TB_PX || w <= 0) return;
  if (underOn) { int y0 = base - f.asc; for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) tb[py * w + px] = underAt(x + px, y0 + py); }
  else for (int i = 0; i < w * h; i++) tb[i] = bg;
  int total = 0; for (int i = 0; i < n; i++) total += adv16(f, txt[i]);
  int pen = align == 1 ? (w * 16 - total) / 2 : 0; if (pen < 0) pen = 0;
  for (int i = 0; i < n; i++) { aaDraw(tb, w, h, pen, f.asc, f, txt[i], col[i]); pen += adv16(f, txt[i]); }
  GF(draw16bitRGBBitmap, x, base - f.asc, tb, w, h);
}
// kolor dnia tygodnia: sobota zawsze niebieska, niedziela zawsze czerwona
static uint16_t dayCol(int wd, uint16_t normal) { return wd == 6 ? rgb(0x3da5ff) : (wd == 0 ? rgb(0xff4a4a) : normal); }

struct Mq { String t; int x, base, w; const AAFont *f; uint16_t fg, bg; int tw; bool sc; int off; uint32_t next, pause; int al; int stepMs = 45; bool cont = true; };
static void mqDraw(Mq &m) { aaText(m.x, m.base, *m.f, m.t, m.fg, m.bg, m.w, m.al, m.sc ? m.off : -1, 36); }
static void mqSet(Mq &m, const String &s) {
  m.t = s; m.tw = aaWidth(*m.f, s); m.sc = m.tw > m.w; m.off = 0; m.pause = m.cont ? 0 : millis() + 1800; m.next = 0; mqDraw(m);
}
static void mqTick(Mq &m) {
  if (!m.sc || millis() < m.pause || millis() - m.next < (uint32_t)m.stepMs) return;
  m.next = millis(); m.off++;
  if (m.off >= m.tw + 36) { m.off = 0; if (!m.cont) m.pause = millis() + 1200; }
  mqDraw(m);
}

// ===================== PRYMITYWY RYSUNKOWE W PAMIECI (wygladzone) =====================
static uint16_t *cvB; static int cvW, cvH;
static void cvUse(uint16_t *b, int w, int h) { cvB = b; cvW = w; cvH = h; }
static void cvFill(uint16_t c) { for (int i = 0; i < cvW * cvH; i++) cvB[i] = c; }
static uint16_t bgAt(int x, int y);
static void cvFillBg(int sx, int sy) { for (int y = 0; y < cvH; y++) for (int x = 0; x < cvW; x++) cvB[y * cvW + x] = bgAt(sx + x, sy + y); }
static inline void cvPx(int x, int y, uint16_t c, float a) {
  if (x < 0 || y < 0 || x >= cvW || y >= cvH || a <= 0) return;
  uint16_t *p = &cvB[y * cvW + x];
  *p = a >= 1 ? c : blend565(*p, c, a8(a));
}
static void cvCircle(float cx, float cy, float r, uint16_t c) {
  for (int y = (int)floorf(cy - r - 1); y <= (int)ceilf(cy + r + 1); y++)
    for (int x = (int)floorf(cx - r - 1); x <= (int)ceilf(cx + r + 1); x++) {
      float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
      cvPx(x, y, c, 0.5f - (sqrtf(dx * dx + dy * dy) - r));
    }
}
static void cvRing(float cx, float cy, float r, float th, uint16_t c, float a0 = 0, float a1 = 360) {
  float R = r + th;
  for (int y = (int)floorf(cy - R - 1); y <= (int)ceilf(cy + R + 1); y++)
    for (int x = (int)floorf(cx - R - 1); x <= (int)ceilf(cx + R + 1); x++) {
      float dx = x + 0.5f - cx, dy = y + 0.5f - cy, d = sqrtf(dx * dx + dy * dy);
      float cov = 0.5f - (fabsf(d - r) - th / 2);
      if (cov <= 0) continue;
      if (!(a0 == 0 && a1 == 360)) {
        float ang = atan2f(dy, dx) * 57.29578f; if (ang < 0) ang += 360;
        bool in = a0 <= a1 ? (ang >= a0 && ang <= a1) : (ang >= a0 || ang <= a1);
        if (!in) continue;
      }
      cvPx(x, y, c, cov);
    }
}
static void cvLine(float x0, float y0, float x1, float y1, float th, uint16_t c) {
  float vx = x1 - x0, vy = y1 - y0, l2 = vx * vx + vy * vy;
  for (int y = (int)floorf(fminf(y0, y1) - th - 1); y <= (int)ceilf(fmaxf(y0, y1) + th + 1); y++)
    for (int x = (int)floorf(fminf(x0, x1) - th - 1); x <= (int)ceilf(fmaxf(x0, x1) + th + 1); x++) {
      float px = x + 0.5f - x0, py = y + 0.5f - y0;
      float t = l2 > 0 ? clamp01((px * vx + py * vy) / l2) : 0;
      float dx = px - t * vx, dy = py - t * vy;
      cvPx(x, y, c, 0.5f - (sqrtf(dx * dx + dy * dy) - th / 2));
    }
}
static void cvRRect(float x, float y, float w, float h, float r, uint16_t c) {
  for (int py = (int)floorf(y - 1); py <= (int)ceilf(y + h + 1); py++)
    for (int px = (int)floorf(x - 1); px <= (int)ceilf(x + w + 1); px++) {
      float qx = fabsf(px + 0.5f - (x + w / 2)) - (w / 2 - r), qy = fabsf(py + 0.5f - (y + h / 2)) - (h / 2 - r);
      float d = sqrtf(fmaxf(qx, 0) * fmaxf(qx, 0) + fmaxf(qy, 0) * fmaxf(qy, 0)) + fminf(fmaxf(qx, qy), 0) - r;
      cvPx(px, py, c, 0.5f - d);
    }
}
static void cvPoly(const float *p, int n, uint16_t c) {
  float minx = 1e9, maxx = -1e9, miny = 1e9, maxy = -1e9;
  for (int i = 0; i < n; i++) { minx = fminf(minx, p[2 * i]); maxx = fmaxf(maxx, p[2 * i]); miny = fminf(miny, p[2 * i + 1]); maxy = fmaxf(maxy, p[2 * i + 1]); }
  for (int y = (int)floorf(miny); y <= (int)ceilf(maxy); y++)
    for (int x = (int)floorf(minx); x <= (int)ceilf(maxx); x++) {
      int hit = 0;
      for (int sy = 0; sy < 4; sy++) for (int sx = 0; sx < 4; sx++) {
        float fx = x + (sx + 0.5f) / 4, fy = y + (sy + 0.5f) / 4; bool in = false;
        for (int i = 0, j = n - 1; i < n; j = i++) {
          float xi = p[2 * i], yi = p[2 * i + 1], xj = p[2 * j], yj = p[2 * j + 1];
          if (((yi > fy) != (yj > fy)) && (fx < (xj - xi) * (fy - yi) / (yj - yi) + xi)) in = !in;
        }
        if (in) hit++;
      }
      if (hit) cvPx(x, y, c, hit / 16.0f);
    }
}
// jeden piksel panelu z zaokraglonymi rogami, obwodka i poswiata (SDF): c = kolor tla, zwraca kolor z panelem
static inline uint16_t glowPx(int sx, int sy, int x, int y, int w, int h, int r, uint16_t c, uint16_t fill, uint16_t border, uint16_t glow, float glowAmt) {
  const float GM = 6.0f, BW = 2.0f;
  float cx = x + w / 2.0f, cy = y + h / 2.0f;
  float qx = fabsf(sx + 0.5f - cx) - (w / 2.0f - r), qy = fabsf(sy + 0.5f - cy) - (h / 2.0f - r);
  float d = sqrtf(fmaxf(qx, 0) * fmaxf(qx, 0) + fmaxf(qy, 0) * fmaxf(qy, 0)) + fminf(fmaxf(qx, qy), 0) - r;
  if (d >= GM) return c;
  if (d > 0 && glowAmt > 0) { float t = 1 - d / GM; c = blend565(c, glow, a8(t * t * 0.6f * glowAmt)); }
  float fa = clamp01(0.5f - d);
  if (fa > 0) c = blend565(c, fill, a8(fa));
  float ba = clamp01(0.5f - (fabsf(d + BW / 2) - BW / 2));
  if (ba > 0) c = blend565(c, border, a8(ba));
  return c;
}
// panel narysowany do bufora, ktorego lewy gorny rog to (ox,oy) na ekranie
static void glowBoxBuf(int ox, int oy, int x, int y, int w, int h, int r, uint16_t fill, uint16_t border, uint16_t glow, float glowAmt = 1.0f) {
  for (int py = 0; py < cvH; py++)
    for (int px = 0; px < cvW; px++) {
      int sx = ox + px, sy = oy + py;
      cvB[py * cvW + px] = glowPx(sx, sy, x, y, w, h, r, bgAt(sx, sy), fill, border, glow, glowAmt);
    }
}
// boczne panele (pogoda, teraz gra) - wspolne wymiary
#define PL_X (6 + GX(3))
#define PR_X (318 + GX(4))
#define PL_Y (79 + GY(3))
#define PR_Y (79 + GY(4))
#define PNL_W 156
#define PNL_H 177
static inline uint16_t sidePanelsOver(int sx, int sy, uint16_t c) {
  c = glowPx(sx, sy, PL_X, PL_Y, PNL_W, PNL_H, 10, c, K(C_PANEL), K(C_FWX), K(C_FWX), 1.0f);
  return glowPx(sx, sy, PR_X, PR_Y, PNL_W, PNL_H, 10, c, K(C_PANEL), K(C_FNOW), K(C_FNOW), 1.0f);
}
static uint16_t underAt(int sx, int sy) {
  sx = constrain(sx, 0, 479); sy = constrain(sy, 0, 319);
  uint16_t c = bgAt(sx, sy);
  const int bs[6][5] = {{139 + GX(0), 6 + GY(0), 202, 64, 12}, {PL_X, PL_Y, PNL_W, PNL_H, 10}, {PR_X, PR_Y, PNL_W, PNL_H, 10},
                        {6 + GX(5), 265 + GY(5), 189, 47, 10}, {207 + GX(6), 244 + GY(6), 66, 58, 10}, {285 + GX(7), 265 + GY(7), 189, 47, 10}};
  const int cs[6] = {C_FCLOCK, C_FWX, C_FNOW, C_FBL, C_FPILL, C_FBR};
  for (int i = 0; i < 6; i++) {
    if (sx < bs[i][0] - 7 || sx >= bs[i][0] + bs[i][2] + 7 || sy < bs[i][1] - 7 || sy >= bs[i][1] + bs[i][3] + 7) continue;
    c = glowPx(sx, sy, bs[i][0], bs[i][1], bs[i][2], bs[i][3], bs[i][4], c, K(C_PANEL), K(cs[i]), K(cs[i]), 1.0f);
  }
  return c;
}
static void glowBox(int x, int y, int w, int h, int r, uint16_t fill, uint16_t border, uint16_t glow) {
  int rx = max(0, x - 7), ry = max(0, y - 7), rw = min(480, x + w + 7) - rx, rh = min(320, y + h + 7) - ry;
  int band = BIG_PX / rw;   // duze panele rysujemy pasami, zeby zmiescic sie w buforze
  for (int y0 = 0; y0 < rh; y0 += band) {
    int bh = min(band, rh - y0);
    cvUse(bigBuf, rw, bh);
    glowBoxBuf(rx, ry + y0, x, y, w, h, r, fill, border, glow);
    GF(draw16bitRGBBitmap, rx, ry + y0, bigBuf, rw, bh);
    pumpAudio();
  }
}

// ===================== IKONY (rysowane w biezacym buforze cv, ox/oy = przesuniecie) =====================
static uint16_t iconBg = 0;
static void iconBegin(int w, int h, uint16_t bg) { cvUse(ib, w, h); cvFill(bg); iconBg = bg; }
static inline void blit(int x, int y, uint16_t *b, int w, int h) { if (x < 0 || y < 0 || x + w > 480 || y + h > 320) return; GF(draw16bitRGBBitmap, x, y, b, w, h); }
static void iconEnd(int x, int y) {
  if (underOn) for (int py = 0; py < cvH; py++) for (int px = 0; px < cvW; px++) if (ib[py * cvW + px] == iconBg) ib[py * cvW + px] = underAt(x + px, y + py);
  blit(x, y, ib, cvW, cvH);
}
// drabinka czcionek: rozmiary 10,11,12,14,16,18,22,34 (34 tylko cyfry) w grubosci zwyklej (R) i pogrubionej (B)
static const AAFont *FR_[8] = {&F10R, &F11R, &F12R, &F14R, &F16R, &F18R, &F22R, &F34R};
static const AAFont *FB_[8] = {&F10B, &F11B, &F12B, &F14B, &F16B, &F18B, &F22B, &F34B};
static const AAFont &ef(int e, const AAFont &base, int maxIdx = 6) {
  int i = -1; bool bold = true;
  for (int k = 0; k < 8; k++) { if (FB_[k] == &base) { i = k; bold = true; } if (FR_[k] == &base) { i = k; bold = false; } }
  if (i < 0) return base;
  i = constrain(i + LE[e][2], 0, maxIdx);
  if (LE[e][3] & 2) bold = !bold;
  return bold ? *FB_[i] : *FR_[i];
}
static void icoWifi(float ox, float oy, uint16_t c) {
  cvCircle(ox + 11, oy + 13.5f, 1.8f, c);
  for (int k = 1; k <= 3; k++) cvRing(ox + 11, oy + 14, 4.2f * k, 2.0f, c, 225, 315);
}
static void icoSpeaker(float ox, float oy, uint16_t c) {
  const float p[] = {ox + 1, oy + 5, ox + 5, oy + 5, ox + 10, oy + 1, ox + 10, oy + 15, ox + 5, oy + 11, ox + 1, oy + 11};
  cvPoly(p, 6, c);
  cvRing(ox + 10, oy + 8, 5, 1.6f, c, 315, 45); cvRing(ox + 10, oy + 8, 8.5f, 1.6f, c, 315, 45);
}
static void icoPin(float ox, float oy, uint16_t c, uint16_t bg) {
  cvCircle(ox + 7, oy + 6.5f, 6, c);
  const float p[] = {ox + 2.2f, oy + 9.5f, ox + 11.8f, oy + 9.5f, ox + 7, oy + 17.5f};
  cvPoly(p, 3, c); cvCircle(ox + 7, oy + 6.5f, 2.3f, bg);
}
static void icoNote(float ox, float oy, uint16_t c) {
  cvCircle(ox + 5, oy + 14, 3.4f, c); cvLine(ox + 8, oy + 14, ox + 8, oy + 3, 1.9f, c);
  const float p[] = {ox + 8, oy + 3, ox + 14, oy + 6, ox + 14, oy + 9.5f, ox + 8, oy + 6.5f};
  cvPoly(p, 4, c);
}
static void icoDrop(float ox, float oy, uint16_t c) {
  cvCircle(ox + 6, oy + 10.5f, 4.9f, c);
  const float p[] = {ox + 6, oy + 1, ox + 10.5f, oy + 8.5f, ox + 1.5f, oy + 8.5f};
  cvPoly(p, 3, c);
}
static void icoWind(float ox, float oy, uint16_t c) {
  cvLine(ox + 1, oy + 3.5f, ox + 12, oy + 3.5f, 1.7f, c); cvRing(ox + 12, oy + 5.7f, 2.2f, 1.7f, c, 270, 90);
  cvLine(ox + 1, oy + 7.5f, ox + 15, oy + 7.5f, 1.7f, c);
  cvLine(ox + 1, oy + 11.5f, ox + 9, oy + 11.5f, 1.7f, c); cvRing(ox + 9, oy + 9.3f, 2.2f, 1.7f, c, 90, 270);
}
static void icoRadio(float ox, float oy, uint16_t c, uint16_t bg) {
  cvRRect(ox + 1, oy + 6, 26, 15, 3.5f, c); cvRRect(ox + 2.7f, oy + 7.7f, 22.6f, 11.6f, 2.2f, bg);
  cvCircle(ox + 19.5f, oy + 13.5f, 3.2f, c);
  cvLine(ox + 5, oy + 11, ox + 13, oy + 11, 1.4f, c); cvLine(ox + 5, oy + 14, ox + 13, oy + 14, 1.4f, c); cvLine(ox + 5, oy + 17, ox + 10, oy + 17, 1.4f, c);
  cvLine(ox + 6, oy + 6, ox + 22, oy + 1.5f, 1.5f, c);
}
static void icoSliders(float ox, float oy, uint16_t c) {
  for (int i = 0; i < 3; i++) cvLine(ox + 4 + i * 8, oy + 2, ox + 4 + i * 8, oy + 20, 2, c);
  cvCircle(ox + 4, oy + 14, 3.3f, c); cvCircle(ox + 12, oy + 7, 3.3f, c); cvCircle(ox + 20, oy + 12, 3.3f, c);
}
static void icoGear(float ox, float oy, uint16_t c, uint16_t bg) {
  for (int k = 0; k < 8; k++) {
    float a = k * 0.7853982f;
    cvLine(ox + 12 + cosf(a) * 7, oy + 12 + sinf(a) * 7, ox + 12 + cosf(a) * 10.4f, oy + 12 + sinf(a) * 10.4f, 3.6f, c);
  }
  cvCircle(ox + 12, oy + 12, 8, c); cvCircle(ox + 12, oy + 12, 3.4f, bg);
}
static void icoAntenna(float ox, float oy, uint16_t c) {
  cvLine(ox + 13, oy + 9, ox + 7, oy + 23, 1.9f, c); cvLine(ox + 13, oy + 9, ox + 19, oy + 23, 1.9f, c);
  cvLine(ox + 9.6f, oy + 17, ox + 16.4f, oy + 17, 1.4f, c); cvCircle(ox + 13, oy + 7, 2.3f, c);
  cvRing(ox + 13, oy + 7, 6, 1.6f, c, 140, 220); cvRing(ox + 13, oy + 7, 6, 1.6f, c, 320, 40);
  cvRing(ox + 13, oy + 7, 10, 1.6f, c, 140, 220); cvRing(ox + 13, oy + 7, 10, 1.6f, c, 320, 40);
}
static void icoStar(float ox, float oy, uint16_t c) {
  float p[20];
  for (int i = 0; i < 10; i++) { float a = -1.5707963f + i * 0.6283185f, r = (i & 1) ? 3.7f : 8.6f; p[2 * i] = ox + 9 + cosf(a) * r; p[2 * i + 1] = oy + 9 + sinf(a) * r; }
  cvPoly(p, 10, c);
}
static const char *wxDesc(int code) {
  if (code == 0) return "Bezchmurnie";
  if (code == 1) return "Pogodnie";
  if (code == 2) return "Zmienne zachm.";
  if (code == 3) return "Pochmurno";
  if (code == 45 || code == 48) return "Mgła";
  if (code >= 51 && code <= 57) return "Mżawka";
  if (code >= 61 && code <= 67) return "Deszcz";
  if (code >= 71 && code <= 77) return "Śnieg";
  if (code >= 80 && code <= 82) return "Ulewy";
  if (code == 85 || code == 86) return "Śnieżyca";
  if (code >= 95) return "Burza";
  return "—";
}
// Gotowe ikony pogody (WxIcons.h, 18 ikon 64x64 RGB565 na czarnym tle, kody 01d..50n) skalowane do 48x48 z usrednianiem
// kolejnosc w WEATHER_ICONS: 01d 01n 02d 02n 03d 03n 04d 04n 09d 09n 10d 10n 11d 11n 13d 13n 50d 50n
static int wxKind(int code, bool day) {
  int k;
  if (code == 0 || code == 1) k = 0;                       // bezchmurnie
  else if (code == 2) k = 2;                               // czesciowe zachmurzenie
  else if (code == 3) k = 6;                               // pochmurno
  else if (code == 45 || code == 48) k = 16;               // mgla
  else if ((code >= 51 && code <= 57) || (code >= 80 && code <= 82)) k = 8;  // mzawka, ulewy
  else if (code >= 61 && code <= 67) k = 10;               // deszcz
  else if ((code >= 71 && code <= 77) || code == 85 || code == 86) k = 14;   // snieg
  else if (code >= 95) k = 12;                             // burza
  else k = 6;
  return k + (day ? 0 : 1);
}
static void drawWxIcon(int x, int y, int code, bool day, uint16_t bg) {
  const int OW = 48, OH = 48;
  const uint16_t *src = WEATHER_ICONS[wxKind(code, day)];
  int br = ((bg >> 11) & 31) * 255 / 31, bgc = ((bg >> 5) & 63) * 255 / 63, bb = (bg & 31) * 255 / 31;
  const bool un = underOn;
  const float fx = (float)WX_ICON_W / OW, fy = (float)WX_ICON_H / OH;
  for (int oy = 0; oy < OH; oy++) for (int ox = 0; ox < OW; ox++) {
    float sr = 0, sg = 0, sb = 0, sa = 0;
    for (int j = 0; j < 3; j++) for (int i = 0; i < 3; i++) {
      int px = (int)((ox + (i + 0.5f) / 3) * fx), py = (int)((oy + (j + 0.5f) / 3) * fy);
      if (px >= WX_ICON_W) px = WX_ICON_W - 1; if (py >= WX_ICON_H) py = WX_ICON_H - 1;
      uint16_t c = pgm_read_word(&src[py * WX_ICON_W + px]);
      int r = ((c >> 11) & 31) * 255 / 31, g = ((c >> 5) & 63) * 255 / 63, b = (c & 31) * 255 / 31;
      int m = r > g ? r : g; if (b > m) m = b;
      sr += r; sg += g; sb += b; sa += m / 255.0f;
    }
    sr /= 9; sg /= 9; sb /= 9; sa /= 9;                  // kolor na czarnym tle: alfa ~ najjasniejszy kanal
    if (un) { uint16_t ub = underAt(x + ox, y + oy); br = ((ub >> 11) & 31) * 255 / 31; bgc = ((ub >> 5) & 63) * 255 / 63; bb = (ub & 31) * 255 / 31; }
    float k = 1.0f - sa;
    int R = (int)(sr + br * k + 0.5f), G = (int)(sg + bgc * k + 0.5f), B = (int)(sb + bb * k + 0.5f);
    if (R > 255) R = 255; if (G > 255) G = 255; if (B > 255) B = 255;
    ib[oy * OW + ox] = rgb(((uint32_t)R << 16) | ((uint32_t)G << 8) | B);
  }
  GF(draw16bitRGBBitmap, x, y, ib, OW, OH);
}

// ===================== STAN EKRANU GLOWNEGO =====================
static Mq mArt, mTit, mSt;
static String cTime, cDate, cDbm, cLine3, cName, cCnt, cKb, cPT, cCodec;
static int cVol = -9, cBuf = -1, cPill = -1, cLv = -9, cPlay = -9;
static uint32_t tClk = 0, tBars = 0, tInfo = 0, tTgt = 0;
static uint16_t topBg = 0;
static int barLv[12], barTg[12];
static const int BAR_BASE = 216;
static const char *DAYS_PL[] = {"Niedziela", "Poniedziałek", "Wtorek", "Środa", "Czwartek", "Piątek", "Sobota"};
static const char *MONTHS_PL[] = {"stycznia", "lutego", "marca", "kwietnia", "maja", "czerwca", "lipca", "sierpnia", "września", "października", "listopada", "grudnia"};

// ---- pierscien i winyl (rysowane raz, wygladzone) ----
static void renderRingBase() {
  const Theme &t = thMain; (void)t;
  for (int py = 0; py < RING_S; py++) {
    pumpAudio();
    for (int px = 0; px < RING_S; px++) {
      float dx = px + 0.5f - 80, dy = py + 0.5f - 80, r = sqrtf(dx * dx + dy * dy);
      uint16_t c = sidePanelsOver(CX - 80 + px, CY - 80 + py, bgAt(CX - 80 + px, CY - 80 + py));
      float ang = atan2f(dy, dx) * 57.29578f; if (ang < 0) ang += 360;
      bool blue = ang >= 102 && ang <= 258, orange = ang >= 282 || ang <= 78;
      if ((blue || orange) && r > 62 && r < 82) {
        float yy = clamp01((dy + 80) / 160);
        uint16_t ac = blue ? blend565(K(C_RINGA1), K(C_RINGA2), a8(yy)) : blend565(K(C_RINGB1), K(C_RINGB2), a8(yy));
        float gl = r > 73.5f ? clamp01(1 - (r - 73.5f) / 7) : clamp01(1 - (68 - r) / 5);
        if (r > 73.5f || r < 68) c = blend565(c, ac, a8(gl * gl * 0.5f));
        float cov = clamp01(r - 68 + 0.5f) * clamp01(73.5f - r + 0.5f);
        if (cov > 0) c = blend565(c, ac, a8(cov));
      }
      if (r < 66.5f) {
        float cov = clamp01(65.5f - r + 0.5f);
        float g = 5 * sinf(r * 2.4f);
        float sh = powf(fmaxf(0, cosf(2 * (ang * 0.0174533f - 0.9f))), 8) * 42 * clamp01((r - 30) / 30);
        float rr = ((CUSR[C_DISC] >> 16) & 255) + g + sh * 0.8f, gg = ((CUSR[C_DISC] >> 8) & 255) + g + sh * 0.85f, bb = (CUSR[C_DISC] & 255) + g + sh;
        if (rr < 0) rr = 0; if (gg < 0) gg = 0; if (bb < 0) bb = 0;
        uint16_t vc = ((int)fminf(rr, 255) & 0xF8) << 8 | ((int)fminf(gg, 255) & 0xFC) << 3 | ((int)fminf(bb, 255) >> 3);
        if (r < 48.5f) {
          float lc = clamp01(48.5f - r + 0.5f);
          vc = blend565(vc, rgb(0x15181f), a8(lc));
          if (r < 46) vc = rgb(0x03040a);
        }
        c = blend565(c, vc, a8(cov));
      }
      ringBase[py * RING_S + px] = c;
    }
  }
}
static void renderCenter() {
  memcpy(ringOut, ringBase, RING_S * RING_S * 2);
  if (logoOk) {
    for (int y = 0; y < LOGO_SZ; y++)
      for (int x = 0; x < LOGO_SZ; x++) {
        float dx = x + 0.5f - LOGO_SZ / 2.0f, dy = y + 0.5f - LOGO_SZ / 2.0f;
        float a = 0.5f - (sqrtf(dx * dx + dy * dy) - 42.5f);
        if (a <= 0) continue;
        int bx = 80 - LOGO_SZ / 2 + x, by = 80 - LOGO_SZ / 2 + y;
        ringOut[by * RING_S + bx] = blend565(ringOut[by * RING_S + bx], logoBuf[y * LOGO_SZ + x], a8(a));
      }
  } else {
    String n = previewName.length() ? previewName : "DarkNeon V2";
    int sp = n.indexOf(' ');
    String w1 = sp > 0 ? n.substring(0, sp) : n, w2 = sp > 0 ? n.substring(sp + 1) : "";
    w1 = fitText(F16B, w1, 80); w2 = fitText(F16B, w2, 80);
    int b1 = w2.length() ? 76 : 86;
    aaDraw(ringOut, RING_S, RING_S, ((160 - aaWidth(F16B, w1)) / 2) * 16, b1, F16B, w1, thMain.text);
    if (w2.length()) aaDraw(ringOut, RING_S, RING_S, ((160 - aaWidth(F16B, w2)) / 2) * 16, 96, F16B, w2, thMain.b);
  }
  GF(draw16bitRGBBitmap, CX - 80, CY - 80, ringOut, RING_S, RING_S);
}

static void drawWifiWidget() {
  const Theme &t = thMain;
  int rssi = WiFi.RSSI();
  String d = String(rssi) + " dBm";
  if (d == cDbm) return;
  cDbm = d;
  cvUse(bigBuf, 112, 26); cvFillBg(10 + GX(1), 22 + GY(1));
  icoWifi(2, 5, K(C_WIFI));
  aaDraw(bigBuf, 112, 26, 34 * 16, 19, F14B, d, K(C_DBM));
  blit(10 + GX(1), 22 + GY(1), bigBuf, 112, 26);
}
static void drawVolWidget() {
  const Theme &t = thMain;
  int v = muted ? -1 : S.vol;
  if (v == cVol) return;
  cVol = v;
  cvUse(bigBuf, 118, 26); cvFillBg(360 + GX(2), 22 + GY(2));
  icoSpeaker(0, 5, muted ? t.muted : K(C_VOL));
  cvRRect(28, 10, 40, 6, 3, t.track);
  if (!muted && S.vol > 0) cvRRect(28, 10, fmaxf(6, 40 * S.vol / 100.0f), 6, 3, K(C_VOL));
  aaDraw(bigBuf, 118, 26, 74 * 16, 19, F14B, muted ? String("MUTE") : String(S.vol) + "%", muted ? t.b : K(C_VOLTXT));
  blit(360 + GX(2), 22 + GY(2), bigBuf, 118, 26);
}
static void drawClockBox() {
  const Theme &t = thMain;
  struct tm ti; ti.tm_year = 0; String tm_, dt;
  if (getLocalTime(&ti, 0)) {
    char b[8]; snprintf(b, 8, "%02d:%02d", ti.tm_hour, ti.tm_min); tm_ = b;
    dt = String(DAYS_PL[ti.tm_wday]) + ", " + ti.tm_mday + " " + MONTHS_PL[ti.tm_mon] + " " + (ti.tm_year + 1900);
  } else { tm_ = "--:--"; dt = "Synchronizacja czasu…"; }
  if (tm_ != cTime) { cTime = tm_; if (!EH(E_TIME)) aaText(144 + EX(E_TIME, 0), 40 + EY(E_TIME, 0), ef(E_TIME, F34B, 7), tm_, K(C_CLOCK), t.panel, 192, 1); }
  if (dt != cDate) {
    cDate = dt;
    if (ti.tm_year > 100) {
      String seg[4] = {String(DAYS_PL[ti.tm_wday]) + ", ", String(ti.tm_mday) + " ", String(MONTHS_PL[ti.tm_mon]) + " ", String(ti.tm_year + 1900)};
      uint16_t col[4] = {dayCol(ti.tm_wday, K(C_DATE)), K(C_DAYNUM), K(C_MONTH), K(C_YEAR)};
      const AAFont &f0 = ef(E_DATE, F14B), &f = (adv16(f0, dt) <= 198 * 16) ? f0 : F12B;   // najdluzsze daty zmniejszaja czcionke
      if (!EH(E_DATE)) aaSegs(141 + EX(E_DATE, 0), 62 + EY(E_DATE, 0), f, seg, col, 4, t.panel, 198, 1);
    } else if (!EH(E_DATE)) aaText(144 + EX(E_DATE, 0), 62 + EY(E_DATE, 0), ef(E_DATE, F14B), dt, K(C_DATE), t.panel, 192, 1);
  }
}
static void drawWeatherPanel() {
  const Theme &t = thMain; const int G = 3;
  if (!EH(E_CITY)) aaText(40 + EX(E_CITY, G), 102 + EY(E_CITY, G), ef(E_CITY, F14B), S.wxLabel.length() ? S.wxLabel : S.city, K(C_CITY), t.panel, 116);
  if (!wx.ok) {
    if (!EH(E_DESC)) aaText(16 + EX(E_DESC, G), 173 + EY(E_DESC, G), ef(E_DESC, F14B), "Pobieranie pogody…", t.muted, t.panel, 140);
    return;
  }
  if (!EH(E_WXICO)) drawWxIcon(21 + EX(E_WXICO, G), 108 + EY(E_WXICO, G), wx.code, wx.day, t.panel);
  // temperatura: zawsze ta sama wielkosc cyfr, zmienia sie tylko wartosc; male "C" u gory po prawej zamiast °C
  char b[24]; snprintf(b, 24, "%d", (int)lroundf(wx.t));
  if (!EH(E_TEMP)) aaText(76 + EX(E_TEMP, G), 147 + EY(E_TEMP, G), ef(E_TEMP, F34B, 7), String(b), K(C_TEMP), t.panel, 68, 2);
  if (!EH(E_TEMPC)) aaText(145 + EX(E_TEMPC, G), 133 + EY(E_TEMPC, G), ef(E_TEMPC, F14B), "C", K(C_TEMP), t.panel, 12);
  if (!EH(E_DESC)) aaText(16 + EX(E_DESC, G), 173 + EY(E_DESC, G), ef(E_DESC, F14B), wxDesc(wx.code), K(C_DESC), t.panel, 140);
  // min i maks: sama litera C, bez kreski rozdzielajacej, nieco wieksza czcionka
  String smin, smax;
  snprintf(b, 24, "Min %d C", (int)lroundf(wx.tmin)); smin = b;
  snprintf(b, 24, "Maks %d C", (int)lroundf(wx.tmax)); smax = b;
  const AAFont &fmn = ef(E_MIN, F14B), &fmx = ef(E_MAX, F14B);
  int wmin = aaWidth(fmn, smin), wmax = aaWidth(fmx, smax);
  if (!EH(E_MIN)) aaText(14 + EX(E_MIN, G), 192 + EY(E_MIN, G), fmn, smin, K(C_MIN), t.panel, wmin + 2);
  if (!EH(E_MAX)) aaText(158 + EX(E_MAX, G) - wmax, 192 + EY(E_MAX, G), fmx, smax, K(C_MAX), t.panel, wmax + 2);
  snprintf(b, 24, "Wilg.: %d%%", wx.hum); if (!EH(E_HUM)) aaText(38 + EX(E_HUM, G), 224 + EY(E_HUM, G), ef(E_HUM, F14B), b, K(C_INFO), t.panel, 118);
  snprintf(b, 24, "Wiatr: %.0f km/h", wx.wind); if (!EH(E_WIND)) aaText(38 + EX(E_WIND, G), 244 + EY(E_WIND, G), ef(E_WIND, F14B), b, K(C_INFO), t.panel, 118);
}
static void drawPill() {
  const Theme &t = thMain;
  bool live = audio.isRunning();
  uint32_t br = live ? audio.getBitRate() / 1000 : 0;
  (void)br;
  if (cPill == (int)live) return;
  cPill = live;
  uint16_t col = live ? K(C_LIVE) : t.muted;
  cvUse(bigBuf, 62, 54); cvFill(t.panel);
  icoAntenna(18, 4, col);
  String l1 = live ? "NA ŻYWO" : "ŁĄCZENIE…";
  aaDraw(bigBuf, 62, 54, ((62 - aaWidth(F12B, l1)) / 2) * 16, 42, F12B, l1, col);
  blit(209 + GX(6), 247 + GY(6), bigBuf, 62, 54);
}
static void drawBottomRight() {
  const Theme &t = thMain;
  String nm = previewName.length() ? previewName : "—";
  if (nm != cName) { cName = nm; mqSet(mSt, nm); }
  int n = colCount();
  String cnt = String(curIdx + 1) + "/" + String(n);
  // rodzaj strumienia i bitrate: odczytane raz po starcie stacji i trzymane na stale (bez odswiezania)
  static int latchSt = -2; static String codec, kbs;
  if (playingSt != latchSt) { latchSt = playingSt; codec = ""; kbs = ""; }
  if (audio.isRunning()) {
    if (!codec.length()) { String c = audio.getCodecname(); c.trim(); c.toUpperCase(); if (c.length() && c.length() <= 6 && c != "UNKNOWN") codec = c; }
    if (!kbs.length()) { uint32_t b = audio.getBitRate() / 1000; if (b) kbs = String(b) + "k"; }
  }
  String ckey = codec + "|" + kbs;
  if (cnt != cCnt || ckey != cCodec) {
    cCnt = cnt; cCodec = ckey;
    // stale pozycje: nic sie nie przesuwa przy zmianie liczb; kazdy element ma wlasne ustawienia
    if (!EH(E_CODEC) && codec.length()) aaText(104 + EX(E_CODEC, 5), 295 + EY(E_CODEC, 5), ef(E_CODEC, F16B), codec, K(C_KBPS), t.panel, 46, 0);
    if (!EH(E_BITRATE) && kbs.length()) aaText(142 + EX(E_BITRATE, 5), 295 + EY(E_BITRATE, 5), ef(E_BITRATE, F16B), kbs, K(C_BITRATE), t.panel, 42, 2);
    if (!EH(E_STAR)) { iconBegin(18, 18, t.panel); icoStar(0, 0, K(C_STAR)); iconEnd(16 + EX(E_STAR, 5), 280 + EY(E_STAR, 5)); }
    const AAFont &fc = ef(E_COUNT, F14B);
    if (!EH(E_COUNT)) aaText(42 + EX(E_COUNT, 5), 297 + EY(E_COUNT, 5), fc, cnt, K(C_COUNTER), t.panel, 60, 0);
  }
}
static void blockDraw(int i, int j, bool on) {
  if (EH(E_SPEC)) return;
  int x = 340 + EX(E_SPEC, 4) + i * 10, y = BAR_BASE + EY(E_SPEC, 4) - (j + 1) * 4 + 1;
  GF(fillRoundRect, x, y, 7, 3, 1, on ? blend565(K(C_SPEC1), K(C_SPEC2), a8(j / 8.0f)) : thMain.panel);
}
static int eqMode = 0;   // 0 animacja / cisza, 2 widmo z muzyki (biblioteka)
static void barsStep() {
  bool run = audio.isRunning() && !muted;
  bool live = run && (millis() - spAt < 500);   // widmo z biblioteki (15 pasm) -> 12 slupkow
  if (live) {
    static float pk = 60;
    int mx = 0; for (int i = 0; i < 15; i++) mx = max(mx, (int)spBand[i]);
    pk = max(pk * 0.997f, (float)mx); if (pk < 40) pk = 40;   // automatyczne dopasowanie czulosci do glosnosci utworu
    for (int b = 0; b < 12; b++) { int idx = (b * 14 + 5) / 11; barTg[b] = constrain((int)lroundf(spBand[idx] / pk * 9.6f), 0, 9); }
    tTgt = millis(); eqMode = 2;
  } else if (run && millis() - startedAt > 6000) {   // biblioteka nie podaje widma: dawna animacja
    if (millis() - tTgt > 220) { tTgt = millis(); for (int i = 0; i < 12; i++) barTg[i] = random(2, 10); }
    eqMode = 0;
  } else if (millis() - tTgt > 220) { tTgt = millis(); for (int i = 0; i < 12; i++) barTg[i] = 0; eqMode = 0; }
  for (int i = 0; i < 12; i++) {
    int n = barLv[i];
    if (barTg[i] > n) n = live ? min(barTg[i], n + 5) : n + 1; else if (barTg[i] < n) n = max(barTg[i], n - 2);
    if (n == barLv[i]) continue;
    if (n > barLv[i]) for (int j = barLv[i]; j < n; j++) blockDraw(i, j, true);
    else for (int j = n; j < barLv[i]; j++) blockDraw(i, j, false);
    barLv[i] = n;
  }
}
static void drawInfo() {
  const Theme &t = thMain;
  uint32_t fi = audio.inBufferFilled(), fr = audio.inBufferFree();
  int pct = (fi + fr) ? fi * 100 / (fi + fr) : 0;
  if (pct != cBuf) {
    cBuf = pct;
    if (!EH(E_PROG)) {
      GF(fillRoundRect, 340 + EX(E_PROG, 4), 224 + EY(E_PROG, 4), 120, 5, 2, t.track);
      if (pct > 0) GF(fillRoundRect, 340 + EX(E_PROG, 4), 224 + EY(E_PROG, 4), max(4, 120 * pct / 100), 5, 2, K(C_PROG));
    }
    if (!EH(E_BUF)) aaText(396 + EX(E_BUF, 4), 244 + EY(E_BUF, 4), ef(E_BUF, F12R), String("Bufor ") + pct + "%", K(C_BUF), t.panel, 64, 2);
  }
  int sec = audio.isRunning() ? (millis() - startedAt) / 1000 : 0;
  if (sec != cPlay) {
    cPlay = sec; char b[12];
    if (sec >= 3600) snprintf(b, 12, "%d:%02d:%02d", sec / 3600, (sec / 60) % 60, sec % 60); else snprintf(b, 12, "%02d:%02d", sec / 60, sec % 60);
    if (!EH(E_PTIME)) aaText(340 + EX(E_PTIME, 4), 244 + EY(E_PTIME, 4), ef(E_PTIME, F12R), b, K(C_PTIME), t.panel, 56);
  }
}
static bool listOn = false; static uint32_t listAt = 0;   // okienko z lista stacji (kreceniem galki stacji)
static Arduino_GFX *gfxReal = nullptr; static Arduino_Canvas *mainCv = nullptr; static bool mainCvFail = false, mainCache = false;
// ===================== WLASNY EKRAN (projektant w panelu WWW, zakladka "Projektant") =====================
// Elementy: prostokat (r = promien rogow; kolo = kwadrat z r = w/2), linia, napis, pole z danymi. Zapis: JSON pod kluczem "scr".
// Pola z danymi rysowane sa zawsze na wierzchu; zmieniaja sie tylko gdy zmieni sie ich tekst.
struct CEl { char t = 'r'; int16_t x = 0, y = 0, w = 0, h = 0, x2 = 0, y2 = 0; uint8_t r = 0, bw = 0, al = 0, d = 0; const AAFont *f = nullptr; uint16_t cf = 0, cb = 0, c = 0; bool hf = false, hb = false; String s, last; };
static std::vector<CEl> cel; static bool cOn = false, cPhoto = false; static uint16_t cBg = 0; static uint16_t *cBase = nullptr; static uint32_t cT0 = 0;
static const char *CFLD[] = {"time", "times", "date", "dates", "day", "station", "artist", "title", "nowplaying", "temp", "city", "minmax", "hum", "wind", "vol", "dbm", "codec"};
static bool custOn() { return cOn && !cel.empty(); }
static uint16_t custCol(const char *h) {
  if (!h || h[0] != '#' || strlen(h) < 7) return 0;
  uint32_t v = strtoul(h + 1, nullptr, 16);
  return ((v >> 8) & 0xF800) | ((v >> 5) & 0x07E0) | ((v >> 3) & 0x001F);
}
static const AAFont *custFont(const String &k) {
  struct FK { const char *n; const AAFont *f; };
  static const FK fk[] = {{"10R", &F10R}, {"10B", &F10B}, {"11R", &F11R}, {"11B", &F11B}, {"12R", &F12R}, {"12B", &F12B}, {"14R", &F14R}, {"14B", &F14B},
                          {"16R", &F16R}, {"16B", &F16B}, {"18R", &F18R}, {"18B", &F18B}, {"22R", &F22R}, {"22B", &F22B}, {"34R", &F34R}, {"34B", &F34B}};
  for (const FK &e : fk) if (k == e.n) return e.f;
  return &F14R;
}
static void custLoad() {
  cel.clear(); cOn = false;
  String js = storeLoad("scr"); if (!js.length()) return;
  JsonDocument d; if (deserializeJson(d, js) != DeserializationError::Ok) return;
  cOn = d["on"] | false; cPhoto = d["ph"] | false; cBg = custCol(d["bg"] | "#000000");
  JsonArray a = d["el"].as<JsonArray>();
  for (JsonObject o : a) {
    if (cel.size() >= 60) break;
    CEl e; String t = o["t"] | "rect";
    e.t = t == "line" ? 'l' : (t == "text" ? 't' : (t == "data" ? 'd' : 'r'));
    e.x = o["x"] | 0; e.y = o["y"] | 0; e.w = o["w"] | 0; e.h = o["h"] | 0; e.x2 = o["x2"] | 0; e.y2 = o["y2"] | 0;
    e.r = o["r"] | 0; e.bw = o["bw"] | 0; e.al = o["al"] | 0;
    const char *fs = o["f"] | ""; e.hf = fs[0] == '#'; e.cf = custCol(fs);
    const char *bs = o["b"] | ""; e.hb = bs[0] == '#'; e.cb = custCol(bs);
    e.c = custCol(o["c"] | "#ffffff");
    e.f = custFont(String((const char *)(o["fn"] | "14R")));
    e.s = String((const char *)(o["s"] | ""));
    String dn = o["d"] | "time"; e.d = 0; for (uint8_t i = 0; i < sizeof(CFLD) / sizeof(CFLD[0]); i++) if (dn == CFLD[i]) e.d = i;
    cel.push_back(e);
  }
}
static void custReset() { for (auto &e : cel) e.last = "\x01"; cT0 = 0; }
// zaokraglony prostokat z wygladzaniem (pole odleglosci), wypelnienie i/lub ramka wewnatrz obrysu
static void custRR(int x, int y, int w, int h, int r, int bw, bool hf, uint16_t cf, bool hb, uint16_t cb) {
  if (w <= 0 || h <= 0 || (!hf && !(hb && bw > 0))) return;
  float rr = fminf((float)r, fminf(w, h) * 0.5f), cx = x + w * 0.5f, cy = y + h * 0.5f, hx = w * 0.5f - rr, hy = h * 0.5f - rr;
  int x0 = max(0, x - 1), x1 = min(480, x + w + 1), y0 = max(0, y - 1), y1 = min(320, y + h + 1);
  bool bord = hb && bw > 0;
  for (int py = y0; py < y1; py++) for (int px = x0; px < x1; px++) {
    float qx = fabsf(px + 0.5f - cx) - hx, qy = fabsf(py + 0.5f - cy) - hy;
    float mx = fmaxf(qx, 0), my = fmaxf(qy, 0);
    float dd = sqrtf(mx * mx + my * my) + fminf(fmaxf(qx, qy), 0) - rr;
    float ao = clamp01(0.5f - dd); if (ao <= 0) continue;
    float ai = bord ? clamp01(0.5f - (dd + bw)) : ao;
    uint16_t *p = &cBase[py * 480 + px];
    if (bord) {
      if (hf) { *p = blend565(*p, cb, a8(ao)); *p = blend565(*p, cf, a8(ai)); }
      else *p = blend565(*p, cb, a8(ao - ai));
    } else *p = blend565(*p, cf, a8(ao));
  }
}
static void custTextAt(uint16_t *dst, int dw, int dh, int ox, int oy, const CEl &e, const String &v) {   // dst = bufor o szerokosci dw; (ox,oy) = lewy gorny rog pola w tym buforze
  const AAFont &f = *e.f; String t = fitText(f, v, e.w); int tw = aaWidth(f, t);
  int st = e.al == 0 ? 0 : (e.al == 1 ? (e.w - tw) / 2 : e.w - tw);
  aaDraw(dst, dw, dh, (ox + st) * 16, oy + f.asc, f, t, e.c);
}
static String custVal(uint8_t d) {
  struct tm ti; bool ok = getLocalTime(&ti, 0); char b[28];
  switch (d) {
    case 0: if (!ok) return "--:--"; snprintf(b, 28, "%02d:%02d", ti.tm_hour, ti.tm_min); return b;
    case 1: if (!ok) return "--:--:--"; snprintf(b, 28, "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec); return b;
    case 2: if (!ok || ti.tm_year <= 100) return "Synchronizacja czasu…"; return String(DAYS_PL[ti.tm_wday]) + ", " + ti.tm_mday + " " + MONTHS_PL[ti.tm_mon] + " " + (ti.tm_year + 1900);
    case 3: if (!ok || ti.tm_year <= 100) return "--.--.----"; snprintf(b, 28, "%02d.%02d.%04d", ti.tm_mday, ti.tm_mon + 1, ti.tm_year + 1900); return b;
    case 4: if (!ok || ti.tm_year <= 100) return ""; return DAYS_PL[ti.tm_wday];
    case 5: return playingSt >= 0 ? stations[playingSt].name : String("");
    case 6: return artist;
    case 7: return titleTxt;
    case 8: return artist.length() ? (titleTxt.length() ? artist + " - " + titleTxt : artist) : titleTxt;
    case 9: return wx.ok ? String((int)lroundf(wx.t)) + "°C" : String("--");
    case 10: return S.wxLabel.length() ? S.wxLabel : S.city;
    case 11: return wx.ok ? String((int)lroundf(wx.tmin)) + "° / " + (int)lroundf(wx.tmax) + "°" : String("--");
    case 12: return wx.ok ? String(wx.hum) + "%" : String("--");
    case 13: return wx.ok ? String((int)lroundf(wx.wind)) + " km/h" : String("--");
    case 14: return muted ? String("MUTE") : String(S.vol) + "%";
    case 15: return String(WiFi.RSSI()) + " dBm";
    case 16: return audio.isRunning() ? String(audio.getCodecname()) + " " + (int)(audio.getBitRate() / 1000) + " kb/s" : String("");
  }
  return "";
}
static void custDraw() {
  if (!cBase) cBase = (uint16_t *)allocBuf(480 * 320 * 2);
  if (!cBase) return;
  photoBg = cPhoto; underOn = false;
  if (cPhoto) { for (int y = 0; y < 320; y++) for (int x = 0; x < 480; x++) cBase[y * 480 + x] = bgAt(x, y); }
  else for (int i = 0; i < 480 * 320; i++) cBase[i] = cBg;
  for (const CEl &e : cel) {
    if (e.t == 'r') custRR(e.x, e.y, e.w, e.h, e.r, e.bw, e.hf, e.cf, e.hb, e.cb);
    else if (e.t == 'l') { cvUse(cBase, 480, 320); cvLine(e.x, e.y, e.x2, e.y2, max(1, (int)e.bw), e.c); }
    else if (e.t == 't') custTextAt(cBase, 480, 320, e.x, e.y, e, e.s);
  }
  GF(draw16bitRGBBitmap, 0, 0, cBase, 480, 320);
  custReset();
}
static void custDataDraw(const CEl &e, const String &v) {
  const AAFont &f = *e.f; int w = min((int)e.w, 480), h = f.lh;
  if (w <= 0 || w * h > TB_PX) return;
  int x = constrain((int)e.x, 0, 480 - w), y = constrain((int)e.y, 0, 320 - h);
  for (int py = 0; py < h; py++) memcpy(tb + py * w, cBase + (y + py) * 480 + x, w * 2);
  CEl t = e; t.x = 0; t.y = 0; t.w = w;
  custTextAt(tb, w, h, 0, 0, t, v);
  GF(draw16bitRGBBitmap, x, y, tb, w, h);
}
static void custTick() {
  uint32_t n = millis(); if (n - cT0 < 200 || !cBase) return; cT0 = n;
  for (auto &e : cel) {
    if (e.t != 'd') continue;
    String v = custVal(e.d); if (v == e.last) continue;
    e.last = v; custDataDraw(e, v);
  }
}

static void mainStaticState() {
  const Theme &t = thMain;
  listOn = false;
  if (custOn()) { photoBg = cPhoto; underOn = false; custReset(); return; }
  topBg = bgAt(240, 36);
  photoBg = true; underOn = true;
  mArt = {"", 340 + EX(E_ARTIST, 4), 130 + EY(E_ARTIST, 4), EH(E_ARTIST) ? 0 : 120, &ef(E_ARTIST, F22B), K(C_ARTIST), t.panel, 0, false, 0, 0, 0};
  mTit = {"", 340 + EX(E_TITLE, 4), 155 + EY(E_TITLE, 4), EH(E_TITLE) ? 0 : 120, &ef(E_TITLE, F18B), K(C_TITLE), t.panel, 0, false, 0, 0, 0};
  mSt = {"", 297 + EX(E_STATION, 7), 295 + EY(E_STATION, 7), EH(E_STATION) ? 0 : 165, &ef(E_STATION, F16B), K(C_STATION), t.panel, 0, false, 0, 0, 0, 1};
  mArt.stepMs = mTit.stepMs = mSt.stepMs = 45; mArt.cont = mTit.cont = mSt.cont = true;
  for (int i = 0; i < 12; i++) { barLv[i] = 0; barTg[i] = 0; }
  cTime = cDate = cDbm = cLine3 = cName = cCnt = cKb = ""; cVol = -9; cBuf = -1; cPill = -1; cLv = -9; cPlay = -9;
  dirtyNow = dirtyLogo = dirtyBottom = dirtyVol = dirtyWx = true;
}
static void drawMainStaticDraw() {
  const Theme &t = thMain;
  listOn = false;
  if (custOn()) { custDraw(); return; }
  topBg = bgAt(240, 36);
  photoBg = true; underOn = true;
  drawBackground();
  for (int x = 0; x < 480; x++) { if (x > 139 + GX(0) && x < 341 + GX(0)) continue; GF(drawPixel, x, 61, K(C_SEP)); GF(drawPixel, x, 60, blend565(bgAt(x, 60), K(C_SEP), 70)); GF(drawPixel, x, 62, blend565(bgAt(x, 62), K(C_SEP), 70)); }
  uint16_t sepD = rgbScale(CUSR[C_SEP], 0.55f);
  GF(drawFastVLine, 126 + GX(1), 26, 26, sepD); GF(drawFastVLine, 354 + GX(2), 22, 30, sepD);
  glowBox(139 + GX(0), 6 + GY(0), 202, 64, 12, K(C_PANEL), K(C_FCLOCK), K(C_FCLOCK));
  glowBox(PL_X, PL_Y, PNL_W, PNL_H, 10, K(C_PANEL), K(C_FWX), K(C_FWX));
  glowBox(PR_X, PR_Y, PNL_W, PNL_H, 10, K(C_PANEL), K(C_FNOW), K(C_FNOW));
  glowBox(6 + GX(5), 265 + GY(5), 189, 47, 10, K(C_PANEL), K(C_FBL), K(C_FBL));
  glowBox(207 + GX(6), 244 + GY(6), 66, 58, 10, K(C_PANEL), K(C_FPILL), K(C_FPILL));
  glowBox(285 + GX(7), 265 + GY(7), 189, 47, 10, K(C_PANEL), K(C_FBR), K(C_FBR));
  // lewy panel
  if (!EH(E_PIN)) { iconBegin(14, 18, t.panel); icoPin(0, 0, K(C_ICON), t.panel); iconEnd(20 + EX(E_PIN, 3), 88 + EY(E_PIN, 3)); }
  if (!EH(E_DIV)) GF(drawFastHLine, 16 + EX(E_DIV, 3), 201 + EY(E_DIV, 3), 138, sepD);
  if (!EH(E_HUMICO)) { iconBegin(12, 16, t.panel); icoDrop(0, 0, K(C_DROP)); iconEnd(18 + EX(E_HUMICO, 3), 210 + EY(E_HUMICO, 3)); }
  if (!EH(E_WINDICO)) { iconBegin(18, 14, t.panel); icoWind(0, 0, K(C_WINDI)); iconEnd(16 + EX(E_WINDICO, 3), 232 + EY(E_WINDICO, 3)); }
  // prawy panel
  if (!EH(E_NOWLBL)) aaText(340 + EX(E_NOWLBL, 4), 100 + EY(E_NOWLBL, 4), ef(E_NOWLBL, F12R), "Teraz gra:", K(C_NOWLBL), t.panel, 90);
  if (!EH(E_NOTEICO)) { iconBegin(16, 20, t.panel); icoNote(0, 0, K(C_NOTE)); iconEnd(444 + EX(E_NOTEICO, 4), 83 + EY(E_NOTEICO, 4)); }
  // dolne menu: puste pole (na razie bez napisow i ikon)
  // winyl
  renderRingBase();
}
static void mirCopyMain() { if (mirCv && mainCv) memcpy(mirCv->getFramebuffer(), mainCv->getFramebuffer(), 480 * 320 * 2); }
// Warstwa statyczna ekranu glownego jest rysowana do bufora w PSRAM i wypychana jednym przebiegiem: powrot z listy stacji jest wtedy blyskawiczny
static void drawMainStatic() {
  if (!gfxReal) gfxReal = gfx;
  if (!mainCv && !mainCvFail) {
    mainCv = new Arduino_Canvas(480, 320, (Arduino_G *)gfxReal);
    if (!mainCv->begin(GFX_SKIP_OUTPUT_BEGIN)) { delete mainCv; mainCv = nullptr; mainCvFail = true; }
  }
  mainCache = false;
  mirSkipGfx = mainCv;
  if (mainCv) { gfx = mainCv; drawMainStaticDraw(); gfx = gfxReal; mainCv->flush(); mirCopyMain(); mainCache = true; }
  else drawMainStaticDraw();
  mainStaticState();
}
static void restoreMainStatic() {
  if (mainCache && mainCv) { mainCv->flush(); mirCopyMain(); mainStaticState(); } else drawMainStatic();
}
static void layoutNow() {
  // gora: nazwa stacji; dol: "wykonawca - tytul" (plynnie przewijane); gdy brak tytulu - pusto albo "Laczenie..."
  mqSet(mArt, playingSt >= 0 ? stations[playingSt].name : String(""));
  String line = artist.length() ? (titleTxt.length() ? artist + " - " + titleTxt : artist) : titleTxt;
  if (!line.length() && !audio.isRunning()) line = "Łączenie…";
  mqSet(mTit, line);
}
// ---- lista stacji przy kreceniu galka (opcjonalna: S.stList): caly ekran, 8 wierszy, ">" przy stacji, ktora aktualnie gra ----
static uint16_t *listBuf = nullptr;
static String fitStr(const AAFont &f, String s, int maxw) {
  if (aaWidth(f, s) <= maxw) return s;
  while (s.length() > 1 && aaWidth(f, s + "…") > maxw) { int k = s.length() - 1; while (k > 0 && (s[k] & 0xC0) == 0x80) k--; s.remove(k); }
  return s + "…";
}
// Lista skladana w calosci w pamieci i wypychana jednym blitem: zadnego migania ani kasowania; zaznaczona stacja zawsze w srodku (stala ramka)
static void drawStationRows() {
  int n = colCount(); if (n <= 0) return;
  const int LW = 448, RH = 31, ROWS = 8, LH = ROWS * RH;
  if (!listBuf) listBuf = (uint16_t *)allocBuf(LW * LH * 2);
  if (!listBuf) return;
  cvUse(listBuf, LW, LH); cvFill(K(C_PANEL));
  int rows = n < ROWS ? n : ROWS;
  const uint16_t selBg = K(C_LSELBG);
  for (int r = 0; r < rows; r++) {
    int idx = n < ROWS ? r : ((curIdx + r - ROWS / 2) % n + n) % n;
    int si = colStation(idx); if (si < 0) continue;
    int y = r * RH;
    bool sel = (idx == curIdx);
    if (sel) { cvRRect(2, y + 1, LW - 4, RH - 2, 8, K(C_LSELFR)); cvRRect(3.5f, y + 2.5f, LW - 7, RH - 5, 6.5f, selBg); }
    uint16_t bgc = sel ? selBg : K(C_PANEL);
    (void)bgc;
    uint16_t fg = sel ? K(C_LSEL) : K(C_LTXT);
    const AAFont &fn = sel ? F16B : F14R;
    char nb[8]; snprintf(nb, 8, "%d.", idx + 1);
    aaDraw(listBuf, LW, LH, (54 - aaWidth(fn, String(nb))) * 16, y + 22, fn, String(nb), sel ? K(C_LSELFR) : K(C_LNUM));   // numer: stala kolumna, do prawej
    const AAFont &fm = sel ? F18B : F16R;
    aaDraw(listBuf, LW, LH, 66 * 16, y + 22, fm, fitStr(fm, stations[si].name, si == playingSt ? 290 : 340), fg);     // nazwa: stala kolumna
    if (idx == 0) cvLine(6, y, LW - 6, y, 1.6f, K(C_LFR));   // kreska przed stacja nr 1: tu zaczyna sie lista od poczatku
    if (si == playingSt) {   // ta stacja gra teraz: LIVE + strzalka
      aaDraw(listBuf, LW, LH, (410 - aaWidth(F10B, String("LIVE"))) * 16, y + 19, F10B, String("LIVE"), K(C_LLIVE));
      for (int dy = 0; dy < 15; dy++) { int w = 12 - abs(dy - 7) * 12 / 7; for (int dx = 0; dx < w; dx++) listBuf[(y + 8 + dy) * LW + 418 + dx] = K(C_LLIVE); }
    }
  }
  GF(draw16bitRGBBitmap, 16, 52, listBuf, LW, LH);
}
static void showStationList() {
  if (screen != SCR_MAIN || colCount() <= 0) return;
  bool underSave = underOn; underOn = false;
  if (!listOn) {
    photoBg = true; drawBackground();
    glowBox(8, 8, 464, 304, 12, K(C_PANEL), K(C_LFR), K(C_LFR));
    aaText(24, 36, F16B, cols[curCol], K(C_LFR), K(C_PANEL), 280);
    GF(drawFastHLine, 20, 44, 440, rgbScale(CUSR[C_LFR], 0.5f));
  }
  char b[16]; snprintf(b, 16, "%d / %d", curIdx + 1, colCount());
  GF(fillRect, 330, 16, 130, 24, K(C_PANEL));
  aaText(330, 36, F14R, String(b), thMain.muted, K(C_PANEL), 130, 2);
  underOn = underSave;
  listOn = true; listAt = millis();
  drawStationRows();
}
static void mainTick() {
  uint32_t n = millis();
  if (listOn) {   // lista przykrywa caly ekran: nic innego nie rysujemy, az zniknie
    if (n - listAt > 1800 && pendingSt < 0) { listOn = false; restoreMainStatic(); }
    return;
  }
  if (icyDirty) {
    icyDirty = false; String s = icyBuf; s.trim();
    String nm = playingSt >= 0 ? stations[playingSt].name : "";
    int p = s.indexOf(" - ");
    if (p > 0) { artist = s.substring(0, p); titleTxt = s.substring(p + 3); } else { artist = ""; titleTxt = s; }   // nazwa stacji jest na dole
    dirtyNow = true;
  }
  { static bool lastRun = false; static int lastSt = -2; bool r = audio.isRunning();
    if (r != lastRun || playingSt != lastSt) { lastRun = r; lastSt = playingSt; dirtyNow = true; } }
  if (custOn()) { dirtyNow = dirtyLogo = dirtyBottom = dirtyVol = dirtyWx = false; custTick(); return; }   // wlasny ekran z projektanta
  if (dirtyNow) { dirtyNow = false; layoutNow(); }
  if (dirtyLogo) { dirtyLogo = false; renderCenter(); }
  if (dirtyBottom) { dirtyBottom = false; drawBottomRight(); }
  if (dirtyVol) { dirtyVol = false; drawVolWidget(); }
  if (dirtyWx) { dirtyWx = false; drawWeatherPanel(); }
  // Ruchome elementy (zegar, bufor, korektor, przewijane napisy) trafiaja do podgladu na stronie tylko krotko po jego odswiezeniu
  // (okno mirSnapUntil) - dzieki temu podglad nie obciaza radia i nie przerywa dzwieku.
  bool win = true; static bool wasWin = true;   // podglad: odbijamy wszystko zawsze (zegar, antena, korektor) - bez okienek
  mirDyn = win;
  if (win && !wasWin) { tClk = 0; tInfo = 0; mqDraw(mArt); mqDraw(mTit); mqDraw(mSt); }
  wasWin = win;
  if (n - tClk > 500) { tClk = n; drawClockBox(); drawWifiWidget(); drawPill(); drawVolWidget(); }
  if (n - tInfo > 1000) { tInfo = n; drawInfo(); drawBottomRight(); }
  if (n - tBars > 35) { tBars = n; barsStep(); }
  mqTick(mArt); mqTick(mTit); mqTick(mSt);
  mirDyn = true;
}

// ===================== EKRAN STARTOWY =====================
static void drawStart(const char *line, int pct) {
  const Theme &t = thStart;
  static bool base = false;
#ifdef START_LOGO_W
  if (START_LOGO_W >= SCR_W && START_LOGO_H >= SCR_H) {
    if (!base) { GF(draw16bitRGBBitmap, 0, 0, (uint16_t *)START_LOGO, SCR_W, SCR_H); base = true; }
    // Normalnie widac tylko samo logo (bez napisow i paska). Komunikat pojawia sie wylacznie w trybie
    // konfiguracji Wi-Fi (pct == 0), bo wtedy uzytkownik musi wiedziec, z czym sie polaczyc.
    if (pct == 0 && line && line[0]) {
      GF(fillRect, 0, SCR_H - 34, SCR_W, 34, 0x0000);
      aaText(0, SCR_H - 12, F12R, line, t.text, 0x0000, SCR_W, 1);
    }
    return;
  }
#endif
  if (!base) {
    GF(fillScreen, t.bg);
#ifdef START_LOGO_W
    GF(draw16bitRGBBitmap, (SCR_W - START_LOGO_W) / 2, 40, (uint16_t *)START_LOGO, START_LOGO_W, START_LOGO_H);
#else
    aaText(0, 140, F22B, "DarkNeon V2", t.text, t.bg, SCR_W, 1);
#endif
    base = true;
  }
  GF(fillRoundRect, 150, 252, 180, 6, 3, t.track);
  if (pct > 0) GF(fillRoundRect, 150, 252, 180 * pct / 100, 6, 3, t.a);
  aaText(0, 284, F12R, line, t.muted, t.bg, SCR_W, 1);
}

// ===================== EKRAN POGODY NA 7 DNI =====================
static uint32_t wxOpenAt = 0, wxTickAt = 0;
static const char *DAYS_SHORT[] = {"Nie", "Pon", "Wt", "Śr", "Czw", "Pt", "Sob"};
static void drawTopBar() {
  topBg = bgAt(240, 36);
  for (int x = 0; x < 480; x++) { if (x > 139 + GX(0) && x < 341 + GX(0)) continue; GF(drawPixel, x, 61, K(C_SEP)); GF(drawPixel, x, 60, blend565(bgAt(x, 60), K(C_SEP), 70)); GF(drawPixel, x, 62, blend565(bgAt(x, 62), K(C_SEP), 70)); }
  uint16_t sepD = rgbScale(CUSR[C_SEP], 0.55f);
  GF(drawFastVLine, 126 + GX(1), 26, 26, sepD); GF(drawFastVLine, 354 + GX(2), 22, 30, sepD);
  glowBox(139 + GX(0), 6 + GY(0), 202, 64, 12, K(C_PANEL), K(C_FCLOCK), K(C_FCLOCK));
  cTime = cDate = cDbm = ""; cVol = -9; dirtyVol = true;
}
static void drawWxCol(int i) {
  const Theme &t = thMain;
  int x0 = 18 + i * 64, y0 = 118; bool today = i == 0;
  uint16_t bg = t.panel;
  if (today) bg = blend565(t.panel, K(C_FWX), 38);
  if (today) GF(fillRoundRect, x0, y0, 60, 164, 9, bg);
  const Day &d = fc[i]; char b[24];
  uint16_t dc = dayCol(d.wd, today ? K(C_FWX) : K(C_CITY));
  aaText(x0, y0 + 20, F14B, today ? String("Dziś") : String(DAYS_SHORT[d.wd]), dc, bg, 60, 1);
  snprintf(b, 24, "%02d.%02d", d.md, d.mo);
  aaText(x0, y0 + 34, F11R, b, dayCol(d.wd, t.muted), bg, 60, 1);
  drawWxIcon(x0 + 6, y0 + 40, d.code, true, bg);
  snprintf(b, 24, "%d°", (int)lroundf(d.tmax)); aaText(x0, y0 + 112, F22B, b, K(C_MAX), bg, 60, 1);
  snprintf(b, 24, "%d°", (int)lroundf(d.tmin)); aaText(x0, y0 + 134, F16B, b, K(C_MIN), bg, 60, 1);
  snprintf(b, 24, "%d%%", d.pop);
  int tw = aaWidth(F11R, b), gx = x0 + (60 - (14 + tw)) / 2;
  iconBegin(12, 16, bg); icoDrop(0, 0, K(C_RAIN)); iconEnd(gx, y0 + 145);
  aaText(gx + 14, y0 + 158, F11R, b, K(C_RAIN), bg, tw + 2, 0);
  if (today) {   // pelna obramowka dnia rysowana na koncu, zeby nic jej nie zamazalo
    GF(drawRoundRect, x0, y0, 60, 164, 9, K(C_FWX));
    GF(drawRoundRect, x0 + 1, y0 + 1, 58, 162, 8, K(C_FWX));
  }
}
static int wxSel = -1;   // wybrany dzien (-1 = widok 7 dni)
static void drawWxDetail() {
  const Theme &t = thMain;
  const Day &d = fc[wxSel]; char b[40];
  for (int i = 0; i < fcN && i < 7; i++) {   // zakladki dni
    int tx = 18 + i * 64; bool sel = i == wxSel;
    uint16_t tb = t.panel;
    if (sel) { tb = blend565(t.panel, K(C_FWX), 60); GF(fillRoundRect, tx, 112, 60, 26, 7, tb); GF(drawRoundRect, tx, 112, 60, 26, 7, K(C_FWX)); }
    aaText(tx, 130, F14B, i == 0 ? String("Dziś") : String(DAYS_SHORT[fc[i].wd]), dayCol(fc[i].wd, sel ? K(C_CITY) : t.muted), tb, 60, 1);
  }
  snprintf(b, 40, "%s, %02d.%02d", DAYS_PL[d.wd], d.md, d.mo);
  aaText(22, 168, F14B, String(b), dayCol(d.wd, K(C_CITY)), t.panel, 170);
  drawWxIcon(24, 176, d.code, true, t.panel);
  snprintf(b, 40, "%d°", (int)lroundf(d.tmax)); aaText(84, 204, F22B, String(b), K(C_MAX), t.panel, 90);
  snprintf(b, 40, "%d°", (int)lroundf(d.tmin)); aaText(84, 226, F16B, String(b), K(C_MIN), t.panel, 90);
  aaText(22, 252, F14B, String(wxDesc(d.code)), K(C_DESC), t.panel, 170);
  iconBegin(12, 16, t.panel); icoDrop(0, 0, K(C_RAIN)); iconEnd(22, 263);
  snprintf(b, 40, "%d%%", d.pop); aaText(38, 277, F14B, String(b), K(C_RAIN), t.panel, 60);
  auto fld = [&](int x, int y, const char *lab, String val, uint16_t col) {
    val.replace('.', ',');
    aaText(x, y + 11, F11R, String(lab), t.muted, t.panel, 124);
    aaText(x, y + 30, F16B, val, col, t.panel, 124);
  };
  const uint16_t vc = K(C_INFO);
  const int AX = 206, BX = 340;
  snprintf(b, 40, "%d° / %d°", (int)lroundf(d.fmax), (int)lroundf(d.fmin)); fld(AX, 146, "Odczuwalna maks. / min.", b, vc);
  snprintf(b, 40, "%.1f mm", d.rain); fld(AX, 182, "Opady", b, K(C_RAIN));
  snprintf(b, 40, "%d%%", d.pop); fld(AX, 218, "Szansa opadów", b, K(C_RAIN));
  snprintf(b, 40, "%.0f", d.uv); fld(AX, 254, "Indeks UV (maks.)", b, vc);
  snprintf(b, 40, "%d km/h", (int)lroundf(d.wind)); fld(BX, 146, "Wiatr (maks.)", b, vc);
  snprintf(b, 40, "%d km/h", (int)lroundf(d.gust)); fld(BX, 182, "Porywy", b, vc);
  fld(BX, 218, "Wschód słońca", String(d.sr), vc);
  fld(BX, 254, "Zachód słońca", String(d.ss), vc);
}
// wnetrze panelu pogody (siatka 7 dni albo szczegoly dnia) - przerysowywane bez ruszania reszty ekranu
static void drawWxBody() {
  const Theme &t = thMain;
  bool us = underOn; underOn = false;
  GF(fillRect, 12, 90, 456, 218, t.panel);
  aaText(40, 102, F14B, S.wxLabel.length() ? S.wxLabel : S.city, K(C_CITY), t.panel, 230);
  iconBegin(14, 18, t.panel); icoPin(0, 0, K(C_ICON), t.panel); iconEnd(22, 88);
  aaText(300, 101, F12R, wxSel >= 0 ? "Szczegóły dnia" : "Prognoza na 7 dni", t.muted, t.panel, 158, 2);
  if (!fcOk) aaText(18, 205, F14B, S.wxManual ? "Prognoza niedostępna przy pogodzie wpisanej ręcznie" : "Pobieranie prognozy…", t.muted, t.panel, 444, 1);
  else if (wxSel >= 0 && wxSel < fcN) drawWxDetail();
  else for (int i = 0; i < fcN && i < 7; i++) drawWxCol(i);
  aaText(18, 303, F11R, wxSel >= 0 ? "Pokrętło: inny dzień  ·  Naciśnij: wróć  ·  Przytrzymaj: radio" : "Pokrętło: wybór dnia  ·  Naciśnij lub przytrzymaj: radio", t.muted, t.panel, 444, 1);
  underOn = us;
}
static void drawWxScr() {
  photoBg = true; underOn = false;
  if (wxSel >= fcN) wxSel = -1;
  drawBackground();
  drawTopBar();
  glowBox(8, 80, 464, 232, 10, K(C_PANEL), K(C_FWX), K(C_FWX));
  drawWxBody();
  wxOpenAt = millis(); wxTickAt = 0; fcDirty = false;
}
static void wxStep(int d) {
  int n = min(fcN, 7); if (n <= 0) return;
  wxSel = wxSel < 0 ? (d > 0 ? 0 : n - 1) : ((wxSel + d) % n + n) % n;
  drawWxBody();
}
static void openWx() { screen = SCR_WEATHER; wxSel = -1; drawWxScr(); }
static void closeWx() { screen = SCR_MAIN; wxSel = -1; drawMainStatic(); }
static void wxTick() {
  if (millis() - wxOpenAt > 10000) { closeWx(); return; }   // 10 s bez ruchu = powrot do radia
  if (fcDirty) { drawWxScr(); return; }
  if (dirtyVol) { dirtyVol = false; drawVolWidget(); }
  if (millis() - wxTickAt > 500) { wxTickAt = millis(); drawClockBox(); drawWifiWidget(); drawVolWidget(); }
}

// ===================== EKRAN KOREKTORA =====================
static int eqSel = 0; static bool eqEdit = false; static uint32_t eqLast = 0;
static const char *EQ_NAMES[] = {"Basy", "Średnie", "Soprany"};
static void renderEqCol(int i) {
  const Theme &t = thEq;
  int x = 36 + i * 140, y = 62, w = 128, h = 196, rx = x - 7, ry = y - 7, bw = w + 14, bh = h + 14;
  bool sel = i == eqSel;
  cvUse(bigBuf, bw, bh);
  glowBoxBuf(rx, ry, x, y, w, h, 12, t.panel, sel ? t.a : t.border, t.a, sel ? 1.0f : 0.0f);
  uint16_t col = sel ? t.a : t.muted;
  String nm = EQ_NAMES[i];
  aaDraw(bigBuf, bw, bh, ((bw - aaWidth(F14B, nm)) / 2) * 16, (y - ry) + 30, F14B, nm, t.text);
  int tx = (x - rx) + w / 2 - 5, ty = (y - ry) + 52, th = 104;
  cvRRect(tx, ty, 10, th, 5, t.track);
  int zy = ty + (EQ_MAX - 0) * th / (EQ_MAX - EQ_MIN);
  cvLine(tx - 8, zy, tx + 18, zy, 1.3f, t.muted);
  float ky = ty + (EQ_MAX - S.eq[i]) * (float)th / (EQ_MAX - EQ_MIN);
  cvRRect(tx, ky, 10, ty + th - ky, 5, col);
  cvCircle(tx + 5, ky, 11, col); cvCircle(tx + 5, ky, 6, (sel && eqEdit) ? col : t.text);
  String v = String(S.eq[i] > 0 ? "+" : "") + S.eq[i] + " dB";
  aaDraw(bigBuf, bw, bh, ((bw - aaWidth(F16B, v)) / 2) * 16, (y - ry) + h - 18, F16B, v, sel ? t.a : t.text);
  GF(draw16bitRGBBitmap, rx, ry, bigBuf, bw, bh);
}
static void drawEqHint() {
  const Theme &t = thEq;
  aaText(0, 296, F12R, eqEdit ? "Obróć: zmień wartość · Naciśnij: zatwierdź" : "Obróć: wybór pasma · Naciśnij: edycja · Przytrzymaj: wyjście", t.muted, bgAt(240, 290), SCR_W, 1);
}
static void drawEq() {
  const Theme &t = thEq;
  photoBg = false; underOn = false;
  drawBackground();
  aaText(24, 44, F22B, "Korektor", t.a, bgAt(60, 30), 200);
  aaText(300, 40, F12R, String(WiFi.RSSI()) + " dBm", t.muted, bgAt(380, 30), 156, 2);
  for (int i = 0; i < 3; i++) renderEqCol(i);
  drawEqHint();
}
static void openEq() { screen = SCR_EQ; eqSel = 0; eqEdit = false; eqLast = millis(); drawEq(); }
static void closeEq() { saveSettings(); screen = SCR_MAIN; drawMainStatic(); }
static void eqInput(int d, BtnEv ev) {
  if (d) {
    if (!eqEdit) { int o = eqSel; eqSel = (eqSel + d % 3 + 3) % 3; renderEqCol(o); renderEqCol(eqSel); }
    else { S.eq[eqSel] = constrain(S.eq[eqSel] + d, EQ_MIN, EQ_MAX); applyEq(); renderEqCol(eqSel); }
    eqLast = millis();
  }
  if (ev == BTN_SHORT) { eqEdit = !eqEdit; renderEqCol(eqSel); drawEqHint(); eqLast = millis(); }
  if (ev == BTN_LONG) closeEq();
  else if (millis() - eqLast > 8000) closeEq();
}

// ===================== EKRAN USTAWIEN (adres strony WWW + diagnostyka) =====================
static uint32_t infoAt = 0, infoDraw = 0;
static void infoRows() {
  const Theme &t = thMain; uint16_t bg = t.panel;
  aaText(40, 126, F22B, "http://" + WiFi.localIP().toString(), K(C_FRAME), bg, 400, 1);
  aaText(40, 146, F12R, "lub http://radio.local", t.muted, bg, 400, 1);
  uint32_t up = millis() / 1000;
  String st = audio.isRunning() ? String(audio.getCodecname()) + " " + (int)(audio.getBitRate() / 1000) + " kbps" : String("nie gra");
  uint32_t fi = audio.inBufferFilled(), fr = audio.inBufferFree();
  int y = 172, dy = 16;
  const int LX = 40, RX = 250, CW = 205;
  aaText(LX, y, F12R, String("Wi-Fi: ") + WiFi.SSID(), t.text, bg, CW);                         aaText(RX, y, F12R, String("Sygnał: ") + WiFi.RSSI() + " dBm", t.text, bg, CW);
  aaText(LX, y + dy, F12R, String("Audio: ") + st, t.text, bg, CW);                              aaText(RX, y + dy, F12R, String("Bufor audio: ") + ((fi + fr) ? (int)(fi * 100 / (fi + fr)) : 0) + "%", t.text, bg, CW);
  aaText(LX, y + 2 * dy, F12R, String("Stacje: ") + (int)stations.size() + "   Kolekcje: " + (int)cols.size(), t.text, bg, CW);
  aaText(RX, y + 2 * dy, F12R, String("Czas pracy: ") + (up / 86400) + " d " + ((up / 3600) % 24) + " h " + ((up / 60) % 60) + " min", t.text, bg, CW);
  aaText(LX, y + 3 * dy, F12R, String("Pamięć plików: ") + (fsOk ? "OK" : "BŁĄD"), t.text, bg, CW);   aaText(RX, y + 3 * dy, F12R, String("RAM: ") + ESP.getFreeHeap() / 1024 + " KB   PSRAM: " + ESP.getFreePsram() / 1024 + " KB", t.text, bg, CW);
  aaText(LX, y + 4 * dy, F12R, String("Pogoda: ") + wxMsg, t.text, bg, CW);                       aaText(RX, y + 4 * dy, F12R, String("Temperatura układu: ") + String(temperatureRead(), 0) + " °C", t.text, bg, CW);
  aaText(LX, y + 5 * dy, F12R, String("Komunikat audio: ") + audioMsg, t.muted, bg, CW);          aaText(RX, y + 5 * dy, F12R, String("Kompilacja: ") + __DATE__, t.muted, bg, CW);
}
static void openInfo() {
  screen = SCR_INFO; infoAt = millis(); infoDraw = millis();
  photoBg = false; underOn = false;
  drawBackground();
  aaText(24, 44, F22B, "Ustawienia", K(C_FRAME), bgAt(60, 30), 240);
  glowBox(20, 62, 440, 212, 12, K(C_PANEL), K(C_FRAME), K(C_FRAME));
  aaText(40, 94, F12R, "Panel WWW – wpisz ten adres w przeglądarce:", thMain.muted, thMain.panel, 400, 1);
  infoRows();
  aaText(0, 292, F12R, "Naciśnij dowolny przycisk, aby wrócić", thMain.muted, bgAt(240, 282), SCR_W, 1);
  aaText(0, 308, F14B, "DarkNeon V2  ·  by Haczek", K(C_FRAME), bgAt(240, 302), SCR_W, 1);
}
static void closeInfo() { screen = SCR_MAIN; drawMainStatic(); }
static void infoTick() {
  if (millis() - infoAt > 60000) { closeInfo(); return; }
  if (millis() - infoDraw > 2000) { infoDraw = millis(); infoRows(); }
}
