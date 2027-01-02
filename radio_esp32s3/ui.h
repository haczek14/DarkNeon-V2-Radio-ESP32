// DarkNeon V2 by Haczek - (c) 2026 Haczek. Wszelkie prawa zastrzezone. Patrz LICENSE.txt.
// ui.h - cala grafika DarkNeon V2 (ekran startowy, glowny, korektor). Dolaczany z radio_esp32s3.ino
// Wszystkie teksty sa wygladzone (antyaliasing) i skladane w pamieci, a na ekran trafiaja jednym przeslaniem,
// dzieki temu nie ma migotania ani "szarpania".
#pragma once
#include <math.h>
#include "fonts.h"
#include "Fonts2.h"
#include "WxIcons.h"
#include "BgPhoto.h"

// ===================== BUFORY =====================
#define TB_PX (480 * 160)   // bufor roboczy w PSRAM: korektor i pola do 480x160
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
static const int16_t LOB[LO_N][4] = {{139, 6, 202, 64}, {10, 22, 112, 26}, {360, 22, 118, 26}, {6, 79, 156, 177}, {318, 79, 156, 177}, {6, 265, 189, 47}, {205, 242, 70, 62}, {285, 265, 189, 47}};
static const char *LO_NAMES[LO_N] = {"Zegar", "Wi-Fi (dBm)", "Głośność", "Panel pogody", "Panel „Teraz gra”", "Dolne lewe pole", "Środek (NA ŻYWO)", "Dolne prawe pole"};
#define GX(g) (LO[g][0])
#define GY(g) (LO[g][1])
// ---- elementy (pojedyncze napisy, ikony, linie) - kazdy ma wlasne przesuniecie, rozmiar, grubosc i widocznosc ----
enum { E_TIME, E_DATE, E_CITY, E_PIN, E_WXICO, E_TEMP, E_TEMPC, E_DESC, E_MIN, E_MAX, E_DIV, E_HUMICO, E_HUM, E_WINDICO, E_WIND,
       E_NOWLBL, E_NOTEICO, E_ARTIST, E_TITLE, E_SPEC, E_PROG, E_PTIME, E_BUF, E_STAR, E_COUNT, E_CODEC, E_BITRATE, E_STATION, E_SEPH, E_SEPV1, E_SEPV2, E_N };
static int16_t LE[E_N][4];             // dx, dy, krok rozmiaru, flagi (bit0 = ukryj, bit1 = odwroc grubosc)
static const int16_t LEB[E_N][4] = {{144, 8, 192, 40}, {141, 48, 198, 18}, {40, 88, 116, 18}, {20, 88, 14, 18}, {14, 108, 62, 48}, {76, 114, 68, 42}, {145, 119, 12, 18},
  {16, 159, 140, 18}, {14, 178, 70, 18}, {88, 178, 70, 18}, {16, 200, 138, 3}, {18, 210, 12, 16}, {38, 210, 118, 18}, {16, 232, 18, 14}, {38, 230, 118, 18},
  {326, 88, 90, 15}, {450, 83, 16, 20}, {326, 108, 140, 28}, {326, 137, 140, 22}, {326, 176, 140, 40}, {326, 224, 140, 5}, {326, 232, 56, 15}, {402, 232, 64, 15},
  {16, 280, 18, 18}, {42, 279, 60, 20}, {104, 279, 46, 20}, {142, 279, 42, 20}, {297, 279, 165, 20}, {0, 60, 480, 3}, {126, 26, 2, 26}, {354, 22, 2, 30}};
static const uint8_t LEP[E_N] = {0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 7, 0, 1, 2};
// ustawienia fabryczne ukladu (Twoj uklad): "Przywroc domyslny" wraca do nich, zapisany uklad z panelu ma pierwszenstwo
static const int16_t LODEF[LO_N][3] = {{0,0,0},{0,0,0},{0,0,0},{-4,0,0},{4,0,0},{0,0,0},{0,-6,0},{0,0,0}};
static const int16_t LEDEF[E_N][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{2,0,0,0},{-4,-2,0,0},{-2,0,0,0},{-2,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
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
static inline uint16_t ditherLerp(uint16_t c1, uint16_t c2, float t, int x, int y) {   // przejscie kolorow z rozpraszaniem (bez pasow na 16-bitowym ekranie)
  static const uint8_t B[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
  t = clamp01(t); float th = (B[((y & 3) << 2) | (x & 3)] + 0.5f) / 16.0f;
  int r1 = (c1 >> 8) & 0xF8, g1 = (c1 >> 3) & 0xFC, b1 = (c1 << 3) & 0xF8, r2 = (c2 >> 8) & 0xF8, g2 = (c2 >> 3) & 0xFC, b2 = (c2 << 3) & 0xF8;
  int r = (int)(r1 + (r2 - r1) * t + th * 8), g = (int)(g1 + (g2 - g1) * t + th * 4), b = (int)(b1 + (b2 - b1) * t + th * 8);
  r = r > 255 ? 255 : r; g = g > 255 ? 255 : g; b = b > 255 ? 255 : b;
  return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

// Tlo: nocne niebo z lekka poswiata przy horyzoncie
static bool photoBg = false;   // true: zdjecie w tle (ekran glowny i pogoda), false: proceduralne tlo (korektor, ustawienia)
static uint16_t bgAt(int x, int y) {
  if (photoBg) { x = constrain(x, 0, 479); y = constrain(y, 0, 319); if (bgActive) return bgCust[y * 480 + x]; return pgm_read_word(&BG_PHOTO[y * 480 + x]); }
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
// tytul ze strumienia w starym kodowaniu (Windows-1250 / ISO-8859-2) -> UTF-8; poprawny UTF-8 zostaje bez zmian
static uint16_t icyPl(uint8_t c, bool iso) {
  switch (c) {
    case 0xC6: return 0x106; case 0xE6: return 0x107; case 0xCA: return 0x118; case 0xEA: return 0x119; case 0xA3: return 0x141; case 0xB3: return 0x142;
    case 0xD1: return 0x143; case 0xF1: return 0x144; case 0xAF: return 0x17B; case 0xBF: return 0x17C;
    case 0xA5: return iso ? 0 : 0x104; case 0xB9: return iso ? 0 : 0x105; case 0x8C: return iso ? 0 : 0x15A; case 0x9C: return iso ? 0 : 0x15B; case 0x8F: return iso ? 0 : 0x179; case 0x9F: return iso ? 0 : 0x17A;
    case 0xA1: return iso ? 0x104 : 0; case 0xB1: return iso ? 0x105 : 0; case 0xA6: return iso ? 0x15A : 0; case 0xB6: return iso ? 0x15B : 0; case 0xAC: return iso ? 0x179 : 0; case 0xBC: return iso ? 0x17A : 0;
  }
  return 0;
}
static String icyFix(const String &s) {
  int n = s.length(); bool hi = false, utf = true, w1250 = false, iso = false;
  for (int i = 0; i < n; i++) {
    uint8_t c = s[i]; if (c < 0x80) continue; hi = true;
    int need = (c >= 0xC2 && c <= 0xDF) ? 1 : (c >= 0xE0 && c <= 0xEF) ? 2 : (c >= 0xF0 && c <= 0xF4) ? 3 : -1;
    if (need < 0) { utf = false; break; }
    for (int k = 1; k <= need; k++) { if (i + k >= n || ((uint8_t)s[i + k] & 0xC0) != 0x80) { utf = false; break; } }
    if (!utf) break; i += need;
  }
  if (!hi || utf) return s;
  for (int i = 0; i < n; i++) { uint8_t c = s[i]; if (c == 0x8C || c == 0x8F || c == 0x9C || c == 0x9F || c == 0xA5 || c == 0xB9) w1250 = true; if (c == 0xA1 || c == 0xA6 || c == 0xAC || c == 0xB1 || c == 0xB6 || c == 0xBC) iso = true; }
  bool useIso = iso && !w1250; String o; o.reserve(n + 8);
  for (int i = 0; i < n; i++) {
    uint8_t c = s[i]; if (c < 0x80) { o += (char)c; continue; }
    uint16_t cp = icyPl(c, useIso); if (!cp) cp = c >= 0xA0 ? c : '?';
    if (cp < 0x80) o += (char)cp; else { o += (char)(0xC0 | (cp >> 6)); o += (char)(0x80 | (cp & 0x3F)); }
  }
  return o;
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
static float panOp = 1.0f;
static float cFillA = 1.0f;   // przezroczystosc wypelnien prostokatow na wlasnej stronie (1 = pelne)
static float PNO[6] = {1,1,1,1,1,1};   // panele ekranu glownego: nieprzezroczystosc wypelnienia (0 = bez tla)
static float PNB[6] = {1,1,1,1,1,1};   // panele ekranu glownego: ramka i poswiata (0 = wylaczone)   // nieprzezroczystosc wypelnienia paneli na ekranie glownym (1 = pelne, jak dotad)
static bool aaGr = false; static uint16_t aaG2 = 0;   // napis z przejsciem dwoch kolorow (tekst zastepczy dolnych pol)
static void aaTxG(uint16_t *buf, int bw, int bh, int pen16, int base, const AAFont &f, const String &s, uint16_t fg);
static void aaText(int x, int base, const AAFont &f, const String &s, uint16_t fg, uint16_t bg, int w, int align = 0, int scroll = -1, int gap = 0) {
  int h = f.lh;
  if (w * h > TB_PX || w <= 0) return;
  if (underOn) { int y0 = base - f.asc; for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) tb[py * w + px] = underAt(x + px, y0 + py); }
  else for (int i = 0; i < w * h; i++) tb[i] = bg;
  if (scroll < 0) {
    String v = fitText(f, s, w);
    int tw = aaWidth(f, v);
    int st = align == 0 ? 0 : (align == 1 ? (w - tw) / 2 : w - tw);
    aaTxG(tb, w, h, st * 16, f.asc, f, v, fg);
  } else {
    int tw = aaWidth(f, s);
    aaTxG(tb, w, h, -scroll * 16, f.asc, f, s, fg);
    aaTxG(tb, w, h, (-scroll + tw + gap) * 16, f.asc, f, s, fg);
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

struct Mq { String t; int x, base, w; const AAFont *f; uint16_t fg, bg; int tw; bool sc; int off; uint32_t next, pause; int al; int stepMs = 45; bool cont = true; uint16_t laps = 0; bool gr = false; uint16_t g2 = 0; };   // laps: ile razy napis przejechal w calosci
static void mqDraw(Mq &m) { aaGr = m.gr; aaG2 = m.g2; aaText(m.x, m.base, *m.f, m.t, m.fg, m.bg, m.w, m.al, m.sc ? m.off : -1, 36); aaGr = false; }
static void mqSet(Mq &m, const String &s) {
  m.t = s; m.laps = 0; m.tw = aaWidth(*m.f, s); m.sc = m.tw > m.w; m.off = 0; m.pause = m.cont ? 0 : millis() + 1800; m.next = 0; mqDraw(m);
}
static bool mqTick(Mq &m) {   // true, gdy napis przejechal cale okrazenie (albo nie wymaga przewijania) - wtedy kolej na nastepny
  if (!m.sc) return true;
  if (millis() < m.pause || millis() - m.next < (uint32_t)m.stepMs) return false;
  m.next = millis(); m.off++; bool end = false;
  if (m.off >= m.tw + 36) { m.off = 0; end = true; m.laps++; if (!m.cont) m.pause = millis() + 1200; }
  mqDraw(m);
  return end;
}
static void mqTurn(Mq **a, int n) {   // przewijanie naprzemienne: w danej chwili przesuwa sie tylko jeden napis, pozostale stoja na poczatku
  static int cur = 0; if (cur >= n) cur = 0;
  if (!mqTick(*a[cur])) return;
  for (int i = 1; i <= n; i++) { int k = (cur + i) % n; if (a[k]->sc) { cur = k; return; } }
}

// ===================== PRYMITYWY RYSUNKOWE W PAMIECI (wygladzone) =====================
static uint16_t *cvB; static int cvW, cvH; static int cvY0 = 0, cvY1 = 319;   // cvY0..cvY1: pas wierszy, w ktorym wolno rysowac (zwykle caly ekran; przy skladaniu zdjecia w tle - waski pasek)
static void cvUse(uint16_t *b, int w, int h) { cvB = b; cvW = w; cvH = h; }
static void cvFill(uint16_t c) { for (int i = 0; i < cvW * cvH; i++) cvB[i] = c; }
static uint16_t bgAt(int x, int y);
// linia pod gornym paskiem: srodek (zegar) pominiety; zamiast tysiecy pojedynczych pikseli - jedna linia i dwa wiersze z bufora
static void sepLine(int sy, int gx, uint16_t col) {
  static uint16_t rb[480];
  int seg[2][2] = {{0, constrain(140 + gx, 0, 480)}, {constrain(341 + gx, 0, 480), 480}};
  for (int s = 0; s < 2; s++) {
    int xs = seg[s][0], n = seg[s][1] - xs; if (n <= 0) continue;
    GF(drawFastHLine, xs, sy, n, col);
    for (int d = -1; d <= 1; d += 2) {
      for (int i = 0; i < n; i++) rb[i] = blend565(bgAt(xs + i, sy + d), col, 70);
      GF(draw16bitRGBBitmap, xs, sy + d, rb, n, 1);
    }
  }
}
static void cvFillBg(int sx, int sy) { for (int y = 0; y < cvH; y++) for (int x = 0; x < cvW; x++) cvB[y * cvW + x] = bgAt(sx + x, sy + y); }
static inline void cvPx(int x, int y, uint16_t c, float a) {
  if (x < 0 || y < 0 || x >= cvW || y >= cvH || a <= 0 || y < cvY0 || y > cvY1) return;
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
static inline uint16_t glowPx(int sx, int sy, int x, int y, int w, int h, int r, uint16_t c, uint16_t fill, uint16_t border, uint16_t glow, float glowAmt, float fo = 1.0f, float bo = 1.0f) {
  glowAmt *= bo;
  const float GM = 6.0f, BW = 2.0f;
  float cx = x + w / 2.0f, cy = y + h / 2.0f;
  float qx = fabsf(sx + 0.5f - cx) - (w / 2.0f - r), qy = fabsf(sy + 0.5f - cy) - (h / 2.0f - r);
  float d = sqrtf(fmaxf(qx, 0) * fmaxf(qx, 0) + fmaxf(qy, 0) * fmaxf(qy, 0)) + fminf(fmaxf(qx, qy), 0) - r;
  if (d >= GM) return c;
  if (d > 0 && glowAmt > 0) { float t = 1 - d / GM; c = blend565(c, glow, a8(t * t * 0.6f * glowAmt)); }
  float fa = clamp01(0.5f - d);
  fa *= fo;   // przezroczystosc panelu (ekran glowny: napisy sa skladane na prawdziwym tle)
  if (fa > 0) c = blend565(c, fill, a8(fa));
  float ba = clamp01(0.5f - (fabsf(d + BW / 2) - BW / 2)) * bo;
  if (ba > 0) c = blend565(c, border, a8(ba));
  return c;
}
// panel narysowany do bufora, ktorego lewy gorny rog to (ox,oy) na ekranie
static void glowBoxBuf(int ox, int oy, int x, int y, int w, int h, int r, uint16_t fill, uint16_t border, uint16_t glow, float glowAmt = 1.0f, int pi = -1) {
  float fo = pi >= 0 ? PNO[pi] : 1.0f, bo = pi >= 0 ? PNB[pi] : 1.0f;
  for (int py = 0; py < cvH; py++)
    for (int px = 0; px < cvW; px++) {
      int sx = ox + px, sy = oy + py;
      cvB[py * cvW + px] = glowPx(sx, sy, x, y, w, h, r, bgAt(sx, sy), fill, border, glow, glowAmt, fo, bo);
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
  c = glowPx(sx, sy, PL_X, PL_Y, PNL_W, PNL_H, 10, c, K(C_PANEL), K(C_FWX), K(C_FWX), 1.0f, PNO[1], PNB[1]);
  return glowPx(sx, sy, PR_X, PR_Y, PNL_W, PNL_H, 10, c, K(C_PANEL), K(C_FNOW), K(C_FNOW), 1.0f, PNO[2], PNB[2]);
}
static uint16_t underAt(int sx, int sy) {
  sx = constrain(sx, 0, 479); sy = constrain(sy, 0, 319);
  uint16_t c = bgAt(sx, sy);
  const int bs[6][5] = {{139 + GX(0), 6 + GY(0), 202, 64, 12}, {PL_X, PL_Y, PNL_W, PNL_H, 10}, {PR_X, PR_Y, PNL_W, PNL_H, 10},
                        {6 + GX(5), 265 + GY(5), 189, 47, 10}, {205 + GX(6), 242 + GY(6), 70, 62, 10}, {285 + GX(7), 265 + GY(7), 189, 47, 10}};
  const int cs[6] = {C_FCLOCK, C_FWX, C_FNOW, C_FBL, C_FPILL, C_FBR};
  static const int pn[6] = {0, 1, 2, 3, 4, 5};
  for (int i = 0; i < 6; i++) {
    if (sx < bs[i][0] - 7 || sx >= bs[i][0] + bs[i][2] + 7 || sy < bs[i][1] - 7 || sy >= bs[i][1] + bs[i][3] + 7) continue;
    c = glowPx(sx, sy, bs[i][0], bs[i][1], bs[i][2], bs[i][3], bs[i][4], c, K(C_PANEL), K(cs[i]), K(cs[i]), 1.0f, PNO[pn[i]], PNB[pn[i]]);
  }
  return c;
}
static void glowBox(int x, int y, int w, int h, int r, uint16_t fill, uint16_t border, uint16_t glow, int pi = -1) {
  int rx = max(0, x - 7), ry = max(0, y - 7), rw = min(480, x + w + 7) - rx, rh = min(320, y + h + 7) - ry;
  int band = BIG_PX / rw;   // duze panele rysujemy pasami, zeby zmiescic sie w buforze
  for (int y0 = 0; y0 < rh; y0 += band) {
    int bh = min(band, rh - y0);
    cvUse(bigBuf, rw, bh);
    glowBoxBuf(rx, ry + y0, x, y, w, h, r, fill, border, glow, 1.0f, pi);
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
static const uint16_t *wxBase = nullptr;   // gdy ustawione: tlo ikony pogody pobierane piksel po pikselu z tego obrazu (480x320)
static void drawWxIcon(int x, int y, int code, bool day, uint16_t bg, int sz = 48) {
  sz = constrain(sz, 16, 140); const int OW = sz, OH = sz; uint16_t *ob = (sz <= 48) ? ib : tb;   // wieksze ikony rysowane przez bufor tb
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
    if (wxBase && x + ox >= 0 && y + oy >= 0 && x + ox < 480 && y + oy < 320) { uint16_t ub = wxBase[(y + oy) * 480 + x + ox]; br = ((ub >> 11) & 31) * 255 / 31; bgc = ((ub >> 5) & 63) * 255 / 63; bb = (ub & 31) * 255 / 31; }
    else if (un) { uint16_t ub = underAt(x + ox, y + oy); br = ((ub >> 11) & 31) * 255 / 31; bgc = ((ub >> 5) & 63) * 255 / 63; bb = (ub & 31) * 255 / 31; }
    float k = 1.0f - sa;
    int R = (int)(sr + br * k + 0.5f), G = (int)(sg + bgc * k + 0.5f), B = (int)(sb + bb * k + 0.5f);
    if (R > 255) R = 255; if (G > 255) G = 255; if (B > 255) B = 255;
    ob[oy * OW + ox] = rgb(((uint32_t)R << 16) | ((uint32_t)G << 8) | B);
  }
  GF(draw16bitRGBBitmap, x, y, ob, OW, OH);
}

// ===================== STAN EKRANU GLOWNEGO =====================
static Mq mArt, mTit, mSt, mSb = {"", 16, 295, 0, nullptr, 0, 0, 0, false, 0, 0, 0};   // mSb: dolne lewe pole, gdy ma wlaczone przewijanie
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
  if (S.phMode > 0 && phOk && phBuf) {   // tryb zdjec: bez logo i nazwy stacji
    if (S.phMode == 2) memcpy(ringOut, phBuf, RING_S * RING_S * 2);   // kwadrat bez lukow
    else {                                                            // kolo ze zdjeciem, luki zostaja dookola
      for (int y = 0; y < RING_S; y++)
        for (int x = 0; x < RING_S; x++) {
          float dx = x + 0.5f - 80, dy = y + 0.5f - 80;
          float a = clamp01(66.0f - sqrtf(dx * dx + dy * dy) + 0.5f);
          if (a <= 0) continue;
          ringOut[y * RING_S + x] = a >= 1 ? phBuf[y * RING_S + x] : blend565(ringOut[y * RING_S + x], phBuf[y * RING_S + x], a8(a));
        }
    }
    GF(draw16bitRGBBitmap, CX - 80, CY - 80, ringOut, RING_S, RING_S);
    return;
  }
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
  icoWifi(14, 5, K(C_WIFI));   // ikona przesunieta w prawo (do srodka); liczba w stalym polu (prawa krawedz 72), "dBm" nieruchomo obok
  String ns = String(rssi);
  aaDraw(bigBuf, 112, 26, (72 - aaWidth(F14B, ns)) * 16, 19, F14B, ns, K(C_DBM));
  aaDraw(bigBuf, 112, 26, 76 * 16, 19, F14B, String("dBm"), K(C_DBM));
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
static void pillLogo(int cx, int cy, int d, int shape) {   // logo stacji (kolo albo kwadrat) o boku d, w buforze bigBuf (szerokosc 66)
  float k = (float)LOGO_SZ / d, rr = 7.0f;
  for (int y = 0; y < d; y++)
    for (int x = 0; x < d; x++) {
      float dx = x + 0.5f - d / 2.0f, dy = y + 0.5f - d / 2.0f, a;
      if (shape == 1) { float qx = fabsf(dx) - (d / 2.0f - rr), qy = fabsf(dy) - (d / 2.0f - rr); a = clamp01(0.5f - (sqrtf(fmaxf(qx, 0) * fmaxf(qx, 0) + fmaxf(qy, 0) * fmaxf(qy, 0)) - rr)); }
      else a = clamp01(d / 2.0f - sqrtf(dx * dx + dy * dy) + 0.5f);
      if (a <= 0) continue;
      int r = 0, g = 0, b = 0;
      for (int sy = 0; sy < 2; sy++) for (int sx = 0; sx < 2; sx++) {
        int ix = constrain((int)((x + 0.25f + 0.5f * sx) * k), 0, LOGO_SZ - 1), iy = constrain((int)((y + 0.25f + 0.5f * sy) * k), 0, LOGO_SZ - 1);
        uint16_t c = logoBuf[iy * LOGO_SZ + ix]; r += (c >> 11) & 31; g += (c >> 5) & 63; b += c & 31;
      }
      uint16_t c = ((r / 4) << 11) | ((g / 4) << 5) | (b / 4);
      int idx = (cy + y) * 66 + cx + x;
      bigBuf[idx] = a >= 1 ? c : blend565(bigBuf[idx], c, a8(a));
    }
}
static void drawPill() {
  const Theme &t = thMain;
  bool live = audio.isRunning();
  int mode = (logoOk && logoBuf) ? S.pillMode : 0;
  int key = (int)live | (mode << 1) | (logoOk ? 8 : 0) | (int)((logoVer & 0xFFFF) << 4) | (S.pillShape << 20);
  if (cPill == key) return;
  cPill = key;
  uint16_t col = live ? K(C_LIVE) : t.muted;
  cvUse(bigBuf, 66, 58);
  if (underOn) { for (int py = 0; py < 58; py++) for (int px = 0; px < 66; px++) bigBuf[py * 66 + px] = underAt(207 + GX(6) + px, 245 + GY(6) + py); }
  else cvFill(t.panel);
  String l1 = live ? "NA ŻYWO" : "ŁĄCZENIE…";
  const AAFont &pf = aaWidth(F11B, l1) > 56 ? F10B : F11B;   // mniejszy napis, zeby nie dobijal do krawedzi pastylki
  if (mode == 1) pillLogo(5, 1, 56, S.pillShape);
  else if (mode == 2) { pillLogo(15, 2, 36, S.pillShape); aaDraw(bigBuf, 66, 58, ((66 - aaWidth(pf, l1)) / 2) * 16, 53, pf, l1, col); }
  else { icoAntenna(20, 6, col); aaDraw(bigBuf, 66, 58, ((66 - aaWidth(pf, l1)) / 2) * 16, 45, pf, l1, col); }
  blit(207 + GX(6), 245 + GY(6), bigBuf, 66, 58);
}
static int latchSt = -2; static String codec, kbs;   // rodzaj strumienia i bitrate aktualnej stacji
struct Fb {   // 2.111: co pokazac, gdy nie ma przypomnienia (1-3 pozycje na zmiane) i jak pokazywac tekst pola
  uint8_t n = 0, md = 0; uint16_t sec = 10; bool hc = false, hg = false, c0h = false, wait = false; uint8_t sd = 0; uint16_t c = 0, cg = 0, cg0 = 0; String pre; uint8_t d[4] = {0, 0, 0, 0}; String a[4], p[4];   // md: 0 jak dotad, 1 zapala sie, 2 plynnie, 3 przewija sie
  uint8_t src = 0, i = 0, ph = 0, al = 255; bool done = false, fresh = true; uint32_t t0 = 0, tp = 0, tv = 0, phT = 0, id = 0; int part = 0;   // src: 1 przypomnienie, 2 tekst zastepczy
  std::vector<String> ps; String full, cur; const AAFont *pf = nullptr, *cf = nullptr; uint8_t csrc = 0; uint16_t c0 = 0; uint8_t gm0 = 0;
};
static Fb fbB[2]; static String fbBk[2];   // dolne pola ekranu glownego: 0 lewe, 1 prawe
static void fbSync(int side); static String fbScroll(Fb &b, const String &rem, bool isLong, uint32_t nm); static void fbMainStep(uint32_t nm);
static inline bool fbLit(const Fb &b) { return b.md == 1 || b.md == 2; }
static inline bool fbMainLit(int side) { if ((side ? S.brMode : S.blMode) != 8) return false; fbSync(side); return fbLit(fbB[side]); }
static String fieldText(int mode, int def);
static String fieldFb(int def) {   // zawartosc zastepcza dolnego pola wg dawnego wyboru
  int fb = def == 2 ? S.blFb : S.brFb; if (fb == 8 || fb == 10) fb = 0; const String &ft = def == 2 ? S.blFt : S.brFt;
  if (fb == 6) return ft; if (fb == 7) return String("");
  if (fb == 9) { String h = holidayText(); return h.length() ? h : fieldText(def, def); }
  return fieldText(fb, def);
}
static String fieldText(int mode, int def) {   // zawartosc dolnego pola: 0 = domyslna (def)
  if (mode == 0) mode = def;
  char b[40];
  switch (mode) {
    case 1: return previewName.length() ? previewName : String("—");
    case 2: return String(curIdx + 1) + "/" + String(colCount());
    case 3: { String r = codec; if (kbs.length()) r += (r.length() ? " " : "") + kbs; return r.length() ? r : String("—"); }
    case 4: { struct tm ti; if (!getLocalTime(&ti, 0) || ti.tm_year <= 100) return String("--:--"); snprintf(b, 40, "%02d:%02d  %d.%02d", ti.tm_hour, ti.tm_min, ti.tm_mday, ti.tm_mon + 1); return String(b); }
    case 5: return WiFi.status() == WL_CONNECTED ? WiFi.SSID() : String("brak Wi-Fi");
    case 8: {
      { int sd = def == 2 ? 0 : 1; if ((sd ? S.brFb : S.blFb) == 10) { fbSync(sd); Mq &m = sd ? mSt : mSb; if (m.laps) { fbB[sd].done = true; m.laps = 0; } return fbScroll(fbB[sd], remText(), m.sc, millis()); } }   // wybrane dane na zmiane
      String r = remText(); if (r.length()) return r;
      return fieldFb(def);
    }   // przypomnienia, a gdy brak - wybrany zamiennik (domyslnie zawartosc domyslna)   // przypomnienia, a gdy brak - zawartosc domyslna
    default: return String("");
  }
}
static void drawBottomRight() {
  const Theme &t = thMain;
  if (playingSt != latchSt) { latchSt = playingSt; codec = ""; kbs = ""; }
  if (audio.isRunning()) {
    if (!codec.length()) { String c = audio.getCodecname(); c.trim(); c.toUpperCase(); if (c.length() && c.length() <= 6 && c != "UNKNOWN") codec = c; }
    if (!kbs.length()) { uint32_t b = audio.getBitRate() / 1000; if (b) kbs = String(b) + "k"; }
  }
  String nm = S.brMode == 6 ? S.brTxt : (S.brMode == 7 ? String("") : fieldText(S.brMode, 1));
  if (!nm.length()) nm = " ";
  if (fbMainLit(1)) { if (cName != "\x02") { cName = "\x02"; mSt.sc = false; fbB[1].fresh = true; } }   // pole rysuje fbMainStep()
  else if (nm != cName) { cName = nm; if (S.brMode == 8 && S.brFb == 10) mSt.fg = fbB[1].src == 2 && fbB[1].hc ? fbB[1].c : K(C_STATION); mSt.gr = S.brMode == 8 && S.brFb == 10 && fbB[1].src == 2 && fbB[1].hg; mSt.g2 = fbB[1].cg; mqSet(mSt, nm); }
  if (fbMainLit(0)) { if (cCnt != "\x02") { cCnt = "\x02"; fbB[0].fresh = true; } return; }
  if (S.blMode != 0) {   // wlasna zawartosc dolnego lewego pola
    String lt = S.blMode == 6 ? S.blTxt : (S.blMode == 7 ? String("") : fieldText(S.blMode, 2));
    String key = "#" + String(S.blMode) + lt;
    if (key != cCnt) {
      cCnt = key; uint16_t lc = S.blMode == 8 && S.blFb == 10 && fbB[0].src == 2 && fbB[0].hc ? fbB[0].c : K(C_STATION); const bool lg = S.blMode == 8 && S.blFb == 10 && fbB[0].src == 2 && fbB[0].hg;
      if (S.blMode == 8 && fbB[0].md == 3) { mSb = {"", 16, 295, 172, &F16B, lc, t.panel, 0, false, 0, 0, 0}; mSb.gr = lg; mSb.g2 = fbB[0].cg; mqSet(mSb, lt.length() ? lt : String(" ")); }
      else { aaGr = lg; aaG2 = fbB[0].cg; aaText(16, 295, F16B, lt.length() ? lt : String(" "), lc, t.panel, 172, 0); aaGr = false; }
    }
    return;
  }
  int n = colCount();
  String cnt = String(curIdx + 1) + "/" + String(n);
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
  int x = 326 + EX(E_SPEC, 4) + i * 12, y = BAR_BASE + EY(E_SPEC, 4) - (j + 1) * 4 + 1;
  if (!on && underOn && PNO[2] < 0.999f) {   // przezroczysty panel: wygaszony slupek = prawdziwe tlo
    uint16_t px[8 * 3];
    for (int yy = 0; yy < 3; yy++) for (int xx = 0; xx < 8; xx++) px[yy * 8 + xx] = underAt(x + xx, y + yy);
    GF(draw16bitRGBBitmap, x, y, px, 8, 3);
    return;
  }
  GF(fillRoundRect, x, y, 8, 3, 1, on ? blend565(K(C_SPEC1), K(C_SPEC2), a8(j / 8.0f)) : thMain.panel);
}
static int eqMode = 0;   // 0 animacja / cisza, 2 widmo z muzyki (biblioteka)
static bool eqUpdate() {   // wyznacza docelowe poziomy slupkow (barTg); zwraca true, gdy widmo jest z muzyki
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
  return live;
}
static void barsStep() {
  bool live = eqUpdate();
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
      GF(fillRoundRect, 326 + EX(E_PROG, 4), 224 + EY(E_PROG, 4), 140, 5, 2, t.track);
      if (pct > 0) GF(fillRoundRect, 326 + EX(E_PROG, 4), 224 + EY(E_PROG, 4), max(4, 140 * pct / 100), 5, 2, K(C_PROG));
    }
    if (!EH(E_BUF)) {   // "Bufor" stoi w miejscu, zmieniaja sie tylko cyfry (pole 36 px, wyrownane do prawej, lekko w lewo)
      const AAFont &fb = ef(E_BUF, F12B);
      aaText(383 + EX(E_BUF, 4), 244 + EY(E_BUF, 4), fb, String("Bufor"), K(C_BUF), t.panel, 43, 0);
      aaText(426 + EX(E_BUF, 4), 244 + EY(E_BUF, 4), fb, String(pct) + "%", K(C_BUF), t.panel, 36, 2);
    }
  }
  int sec = audio.isRunning() ? (millis() - startedAt) / 1000 : 0;
  if (sec != cPlay) {
    cPlay = sec; char b[12];
    if (sec >= 3600) snprintf(b, 12, "%d:%02d:%02d", sec / 3600, (sec / 60) % 60, sec % 60); else snprintf(b, 12, "%02d:%02d", sec / 60, sec % 60);
    if (!EH(E_PTIME)) aaText(326 + EX(E_PTIME, 4), 244 + EY(E_PTIME, 4), ef(E_PTIME, F12B), b, K(C_PTIME), t.panel, 56);
  }
}
static bool listOn = false; static uint32_t listAt = 0;   // okienko z lista stacji (kreceniem galki stacji)
static Arduino_GFX *gfxReal = nullptr; static Arduino_Canvas *mainCv = nullptr; static bool mainCvFail = false, mainCache = false;
// ===================== WLASNY EKRAN (projektant w panelu WWW, zakladka "Projektant") =====================
// Elementy: prostokat (r = promien rogow; kolo = kwadrat z r = w/2), linia, napis, pole z danymi. Zapis: JSON pod kluczem "scr".
// Pola z danymi rysowane sa zawsze na wierzchu; zmieniaja sie tylko gdy zmieni sie ich tekst.
#include "Icons.h"
#define CUST_PICS 10    // najwiecej zdjec w jednym oknie "Wlasne zdjecie"
#define CUST_LIVE 5     // strony 1-5 sa w obiegu galka
#define CUST_WORK 6     // strona 6 = kreator ukladow: zawsze dostepna z panelu, poza obiegiem galka i poza liczba stron
struct CEl { char t = 'r'; int16_t x = 0, y = 0, w = 0, h = 0, x2 = 0, y2 = 0; uint8_t r = 0, bw = 0, al = 0, d = 0, pg = 0; const AAFont *f = nullptr; uint16_t cf = 0, cb = 0, c = 0; bool hf = false, hb = false, alt = false, flip = false, vt = false; float rot = 0; uint16_t cg = 0; bool hg = false; uint8_t gm = 0, st = 0, lr = 34, ta = 0; int16_t zm = 100, ox = 0, oy = 0; uint16_t pids[CUST_PICS] = {0}; uint8_t pn = 0; uint16_t psec = 0, pfv = 0; uint8_t pi = 0; uint32_t pt = 0; int16_t kz[CUST_PICS] = {0}; int8_t kx[CUST_PICS] = {0}, ky[CUST_PICS] = {0}; int16_t tw = 0, mo = -3; String s, last, pre; int8_t fbi = -1; };   // fbi: numer wpisu w cFb (pole "Przypomnienie" z tekstem zastepczym)   // tw/mo: szerokosc przewijanego napisu i ostatnio narysowane przesuniecie
static bool cPgOk(int p);   // czy strona istnieje (strony 1..cPages oraz kreator)
static int cMqCur = -1;   // element, ktorego napis teraz sie przewija (-1 = zaden)
static uint8_t cPage = 1, cPages = 1, cTr = 0, cEnc[6] = {0, 0, 0, 0, 0, 0}; static bool cRedraw = false; static uint32_t cPgUntil = 0;   // do tej chwili gałka przypisana do stron zmienia strony (potem wraca do zwyklej funkcji)
static std::vector<std::pair<int, uint16_t *>> cUnd; static std::vector<Fb> cFb; static std::vector<CEl> cel; static bool cOn = false, cPhoto = false; static uint16_t cBg = 0, cBgP[10] = {0}; static uint8_t cPhP[10] = {0}; static uint8_t cTrP[10] = {0}; static bool cTest = false; static uint16_t *cBase = nullptr; static uint32_t cT0 = 0;
static const char *CFLD[] = {"time", "times", "date", "dates", "day", "station", "artist", "title", "nowplaying", "temp", "city", "minmax", "hum", "wind", "vol", "dbm", "codec", "buf", "ptime", "rem", "fav", "tmin", "tmax", "stn", "stc", "stnc", "colname", "colnum", "colcnt", "sunrise", "sunset", "daylen", "moon", "moonpct", "moonname", "uv", "press", "rain", "rainp", "aqi", "aqitxt", "pm25", "gbppln", "eurpln", "usdpln", "gbpeur", "cdown", "since", "wclock", "wxall", "daynum", "month", "year"};
static const char *CICO[] = {"wifi", "speaker", "pin", "note", "drop", "wind", "radio", "sliders", "gear", "antenna", "star"};
static const char *CBAR[] = {"vol", "buf", "wifi"};
static bool cStdRot = false; static void scrRot(bool on, int page);   // cStdRot: ekran standardowy jest czescia obiegu gałką
static bool cAny = false; static uint8_t cLoadPg = 1; static String cPrevJs;   // cAny: zapisany ekran ma elementy; cLoadPg: strona, ktorej elementy sa teraz w RAM (reszta zostaje w pliku); cPrevJs: tekst podgladu bez zapisu
#define CUST_MAX_PER_PAGE 150   // limit elementow na jedna strone (od 2.83 kazda strona jest ladowana osobno)
static bool cPgOk(int p) { return (p >= 1 && p <= cPages) || p == CUST_WORK; }
static bool custOn() { return cOn && cAny; }
static uint16_t cPal[C_COUNT]; static bool cPalOk[C_COUNT];   // wlasna paleta ekranu (nadpisuje kolory motywu tylko na wlasnym ekranie)
static uint16_t custCol(const char *h) {
  if (h && h[0] == '@') { for (int i = 0; i < C_COUNT; i++) if (!strcmp(h + 1, CKEY[i])) return cPalOk[i] ? cPal[i] : CC[i]; return 0xFFFF; }   // kolor z motywu (lub z palety ekranu)
  if (!h || h[0] != '#' || strlen(h) < 7) return 0;
  uint32_t v = strtoul(h + 1, nullptr, 16);
  return ((v >> 8) & 0xF800) | ((v >> 5) & 0x07E0) | ((v >> 3) & 0x001F);
}
static const AAFont *custFont(const String &k) {
  struct FK { const char *n; const AAFont *f; };
  static const FK fk[] = {{"10R", &F10R}, {"10B", &F10B}, {"11R", &F11R}, {"11B", &F11B}, {"12R", &F12R}, {"12B", &F12B}, {"14R", &F14R}, {"14B", &F14B},
                          {"16R", &F16R}, {"16B", &F16B}, {"18R", &F18R}, {"18B", &F18B}, {"22R", &F22R}, {"22B", &F22B}, {"34R", &F34R}, {"34B", &F34B},
                          {"P16", &FP16}, {"P22", &FP22}, {"P34", &FP34}, {"A16", &FA16}, {"A22", &FA22}, {"A34", &FA34}, {"M16", &FM16}, {"M22", &FM22}, {"M34", &FM34}};
  for (const FK &e : fk) if (k == e.n) return e.f;
  return &F14R;
}
static void palSel(JsonDocument &d, int pg) {   // paleta kolorow danej strony wlasnego ekranu ("pal":{"1":{..},"2":{..}}; stary plaski zapis dziala dla wszystkich stron)
  for (int i = 0; i < C_COUNT; i++) cPalOk[i] = false;
  JsonObject pl = d["pal"].as<JsonObject>(); if (pl.isNull()) return;
  char kb[4]; snprintf(kb, sizeof(kb), "%d", pg);
  JsonObject sub = pl[kb].as<JsonObject>(); JsonObject src = sub.isNull() ? pl : sub;
  for (int i = 0; i < C_COUNT; i++) { const char *pv = src[CKEY[i]] | ""; if (pv[0] == '#') { cPal[i] = custCol(pv); cPalOk[i] = true; } }
}
static void custGestParse(JsonDocument &d); static void fbParse(Fb &b, JsonObject o);
static void custParse(const String &js, bool force) {
  for (auto &q : cUnd) free(q.second); cUnd.clear();
  cel.clear(); cFb.clear(); cMqCur = -1; cOn = false; cPages = 1; coverWanted = false; cAny = false; if (cLoadPg < 1 || cLoadPg > 9) cLoadPg = 1;
  if (!js.length()) return;
  JsonDocument d; if (deserializeJson(d, js) != DeserializationError::Ok) return;
  { String sv = nvLoad("scron"); cOn = force || (sv.length() ? sv == "1" : (d["on"] | false)); }   // wlaczenie wlasnego ekranu pamieta mala wartosc w NVS (bez przepisywania calego pliku)
  cStdRot = true;   // ekran standardowy zawsze w obiegu gałką
  palSel(d, 1);
  { String tr = d["tr"] | "none"; cTr = tr == "down" ? 1 : (tr == "up" ? 2 : 0);
    JsonObject en = d["enc"].as<JsonObject>(); const char *ek[6] = {"e1t", "e1s", "e1l", "e2t", "e2s", "e2l"};
    for (int i = 0; i < 6; i++) { const char *v = en[ek[i]] | ""; cEnc[i] = (!strcmp(v, "page") || !strcmp(v, "next")) ? 1 : (!strcmp(v, "prev") ? 2 : (!strcmp(v, "home") ? 3 : (!strcmp(v, "none") ? 4 : (!strcmp(v, "station") ? 5 : 0)))); }
    int pgs = d["pages"] | 1; cPages = (uint8_t)constrain(pgs, 1, 9); } cPhoto = d["ph"] | false; cBg = custCol(d["bg"] | "#000000");
  for (int i = 0; i < 10; i++) cTrP[i] = (uint8_t)constrain((int)(d["ptr"][i] | 0), 0, 100);
  for (int i = 0; i < 10; i++) { cBgP[i] = cBg; cPhP[i] = cPhoto ? 1 : 0; if (i >= 1) { const char *pb = d["pbg"][i] | ""; if (pb[0]) cBgP[i] = custCol(pb); if (!d["pph"][i].isNull()) cPhP[i] = d["pph"][i].as<int>() ? 1 : 0; } }
  cTest = false; custGestParse(d);
  JsonArray a = d["el"].as<JsonArray>();
  cAny = a.size() > 0;
  for (JsonObject o : a) {
    { int pq = constrain((int)(o["pg"] | 0), 0, 9); if (pq > cPages && pq != CUST_WORK) cPages = pq; if (pq && pq != cLoadPg) continue; if (!pq && cLoadPg == CUST_WORK && cPages < 2) continue; }   // elementy innych stron zostaja w pliku (oszczednosc RAM)
    if (cel.size() >= CUST_MAX_PER_PAGE) break;
    CEl e; String t = o["t"] | "rect";
    { int pgx = o["pg"] | 0; palSel(d, pgx ? pgx : 1); }
    e.t = t == "line" ? 'l' : (t == "text" ? 't' : (t == "data" ? 'd' : (t == "icon" ? 'i' : (t == "bar" ? 'b' : (t == "wx" ? 'w' : (t == "img" ? 'm' : (t == "photo" ? 'p' : (t == "eq" ? 'e' : (t == "pic" ? 'u' : (t == "slogo" ? 'O' : (t == "cover" ? 'C' : (t == "seg" ? 'Z' : 'r'))))))))))));
    if (e.t == 'C') coverWanted = true;
    e.x = o["x"] | 0; e.y = o["y"] | 0; e.w = o["w"] | 0; e.h = o["h"] | 0; e.x2 = o["x2"] | 0; e.y2 = o["y2"] | 0;
    e.alt = o["alt"] | false; e.r = o["r"] | 0; e.bw = o["bw"] | 0; e.al = o["al"] | 0;
    const char *fs = o["f"] | ""; e.hf = fs[0] == '#' || fs[0] == '@'; e.cf = custCol(fs);
    const char *bs = o["b"] | ""; e.hb = bs[0] == '#' || bs[0] == '@'; e.cb = custCol(bs);
    e.c = custCol(o["c"] | "#ffffff");
    e.f = custFont(String((const char *)(o["fn"] | "14R")));
    e.s = String((const char *)(o["s"] | ""));
    if (e.t == 'd' && strcmp(o["d"] | "", "rem")) { e.pre = String((const char *)(o["pre"] | "")); e.pre.trim(); }
    String dn = o["d"] | "time"; e.d = 0; for (uint8_t i = 0; i < sizeof(CFLD) / sizeof(CFLD[0]); i++) if (dn == CFLD[i]) e.d = i;
    if (e.t == 'i') { const char *ic = o["ic"] | "star"; e.d = 0; for (uint8_t i = 0; i < sizeof(CICO) / sizeof(CICO[0]); i++) if (!strcmp(ic, CICO[i])) e.d = i; }
    e.pg = (uint8_t)constrain((int)(o["pg"] | 0), 0, 9); if (e.pg > cPages && e.pg != CUST_WORK) cPages = e.pg;
    if (e.t == 'm') {
      const char *ic = o["ic"] | "sun"; e.d = 0; int sz = o["s"] | 32; e.w = e.h = constrain(sz, 12, 200);
      for (uint8_t i = 0; i < ICOC_N; i++) if (!strcmp(ic, ICOC_NAMES[i])) e.d = i;
      for (uint8_t i = 0; i < ICOM_N; i++) if (!strcmp(ic, ICOM_NAMES[i])) e.d = ICOC_N + i;
    }
    if (e.t == 'w') { int sz = o["s"] | 48; e.w = e.h = (int16_t)constrain(sz, 16, 140); }
    if (e.t == 'u') {
      e.x2 = (int16_t)constrain((int)(o["id"] | 0), 0, 9999);
      for (JsonVariant iv : o["ids"].as<JsonArray>()) { int q = iv | 0; if (q > 0 && q <= 9999 && e.pn < CUST_PICS) e.pids[e.pn++] = (uint16_t)q; }   // osobny zestaw zdjec tego okna (pokaz slajdow)
      if (e.pn) e.x2 = (int16_t)e.pids[0];
      e.psec = (uint16_t)constrain((int)(o["ps"] | 0), 0, 3600); if (e.psec > 0 && e.psec < 10) e.psec = 10;   // najkrotszy czas zmiany zdjec: 10 s
      if (e.pn > 1 && e.psec > 0) e.pi = (uint8_t)(force ? constrain((int)(o["pv"] | 0), 0, e.pn - 1) : (millis() / 1000UL / e.psec) % e.pn);   // podglad z kreatora pokazuje edytowane zdjecie   // po powrocie na strone nie zaczyna zawsze od pierwszego
      e.pfv = (uint16_t)constrain((int)(o["fv"] | 0), 0, 9999);   // przypiete zdjecie (gwiazdka): wyswietla sie stale, bez zmiany
      e.st = (uint8_t)constrain((int)(o["dm"] | 0), 0, 100);   // przyciemnienie tapety (zdjecia w tle strony)
      e.al = o["pk"].isNull() ? 0 : (uint8_t)(constrain((int)(o["pk"] | 0), 0, 9) + 1);   // ksztalt wielokatny okna (0 = zwykla ramka z zaokragleniem)
    }
    if (t == "shape") { e.t = 's'; e.al = (uint8_t)constrain((int)(o["k"] | 0), 0, 9); }
    if (t == "frame" || t == "grad") { e.t = t == "frame" ? 'F' : 'G'; e.al = (uint8_t)constrain((int)(o["md"] | 0), 0, 5); e.d = (uint8_t)constrain((int)(o["gl"] | 0), 0, 10); }
    if (t == "arc") { e.t = 'A'; e.x2 = (int16_t)constrain((int)(o["a1"] | 0), 0, 360); e.y2 = (int16_t)constrain((int)(o["a2"] | 0), 0, 360); }
    if (t == "vinyl") e.t = 'V';
    e.rot = (float)(o["rot"] | 0.0f);
    { const char *g2 = o["g2"] | ""; e.hg = g2[0] == '#' || g2[0] == '@'; e.cg = custCol(g2); e.gm = (uint8_t)constrain((int)(o["gm"] | 0), 0, 6); e.ta = (uint8_t)constrain((int)(o["ta"] | 0), 0, 100); }
    if (e.t == 't' || e.t == 'd') e.st = (o["mq"] | 0) ? 1 : 0;
    if (e.t == 'd' && e.d == 49) e.st = 1;   // pelna pogoda zawsze przewija sie, gdy jest za dluga
    if (e.t == 'd' && (e.d == 19 || (e.d >= 6 && e.d <= 8)) && cFb.size() < 100) { Fb b; fbParse(b, o); if (b.n || b.md) { b.c0 = e.c; b.gm0 = e.gm; b.cg0 = e.cg; b.c0h = e.hg; if (e.d != 19) { b.sd = e.d; b.pre = e.pre; } if (b.md == 3) e.st = 1; e.fbi = (int8_t)cFb.size(); cFb.push_back(b); } }   // bez nowych ustawien pole dziala jak dotad
    if (e.t == 'b') { e.st = (uint8_t)constrain((int)(o["bs"] | 0), 0, 5); e.vt = (o["vt"] | 0) != 0; }
    if (e.t == 'u') { e.zm = (int16_t)constrain((int)(o["zm"] | 100), 100, 400); e.ox = (int16_t)constrain((int)(o["ox"] | 0), -100, 100); e.oy = (int16_t)constrain((int)(o["oy"] | 0), -100, 100); 
      JsonObject kd = o["kd"].as<JsonObject>();   // 2.114: osobny kadr kazdego zdjecia {"id":[powiekszenie, x, y]}; bez niego - wspolny kadr okna, jak dotad
      for (int i = 0; i < CUST_PICS; i++) { JsonArray q = (kd.isNull() || i >= e.pn) ? JsonArray() : kd[String(e.pids[i])].as<JsonArray>(); const bool own = !q.isNull() && q.size() >= 3, none = !kd.isNull();
        e.kz[i] = own ? (int16_t)constrain((int)(q[0] | 100), 100, 400) : (none ? 100 : e.zm); e.kx[i] = own ? (int8_t)constrain((int)(q[1] | 0), -100, 100) : (none ? 0 : (int8_t)e.ox); e.ky[i] = own ? (int8_t)constrain((int)(q[2] | 0), -100, 100) : (none ? 0 : (int8_t)e.oy); }
    }
    if (t == "vinyl") {
      e.st = (o["sp"] | 0) ? 1 : 0; e.lr = (uint8_t)constrain((int)(o["lr"] | 34), 15, 70); e.d = 255;
      const char *ic = o["ic"] | ""; if (ic[0]) { for (uint8_t i = 0; i < ICOC_N; i++) if (!strcmp(ic, ICOC_NAMES[i])) e.d = i; for (uint8_t i = 0; i < ICOM_N; i++) if (!strcmp(ic, ICOM_NAMES[i])) e.d = ICOC_N + i; }
    }
    if (t == "aclk") { e.t = 'K'; e.al = (o["sec"] | 1) ? 1 : 0; }
    if (e.t == 'e') { int nb = o["n"] | 12; e.d = (uint8_t)constrain(nb, 4, 24); e.al = (uint8_t)constrain((int)(o["st"] | 0), 0, 9); }
    if (e.t == 'b') { const char *sr = o["src"] | "vol"; e.d = 0; for (uint8_t i = 0; i < sizeof(CBAR) / sizeof(CBAR[0]); i++) if (!strcmp(sr, CBAR[i])) e.d = i; }
    cel.push_back(e);
  }
}
static void custLoad() { cPrevJs = ""; cLoadPg = (cPage >= 1 && cPage <= 9) ? cPage : 1; custParse(storeLoad("scr"), false); if (!cPgOk(cPage)) cPage = 1; }
static void custReset();
static void custReload() {   // wczytuje elementy biezacej strony (cPage) z zapisanego ekranu albo z podgladu
  bool t = cTest, on0 = cOn; cLoadPg = (cPage >= 1 && cPage <= 9) ? cPage : 1;
  if (cPrevJs.length()) custParse(cPrevJs, true); else custParse(storeLoad("scr"), false);
  cTest = t; cOn = on0; custReset();   // przeladowanie strony nie zmienia tego, czy wlasny ekran jest wlaczony
}
static void custLoadingScr() {   // krotki ekran na czas budowania nastepnej strony (rysowany kodem prosto na wyswietlaczu, bez plikow)
  Arduino_GFX *g = gfxReal ? gfxReal : gfx;
  g->fillScreen(0x0000);
  g->drawRoundRect(60, 110, 360, 100, 14, 0x04FF); g->drawRoundRect(61, 111, 358, 98, 13, 0xFD20);
  g->setTextColor(0xFFFF); g->setTextSize(2); g->setCursor(112, 128); g->print("Ladowanie strony "); g->print((int)cPage);
  g->setTextSize(1); g->setTextColor(0x04FF); g->setCursor(148, 170); g->print("DarkNeon V2 by Haczek");
}
static void custReset() { for (auto &e : cel) e.last = "\x01"; cT0 = 0; }
// zaokraglony prostokat z wygladzaniem (pole odleglosci), wypelnienie i/lub ramka wewnatrz obrysu
static void custRR(int x, int y, int w, int h, int r, int bw, bool hf, uint16_t cf, bool hb, uint16_t cb) {
  if (w <= 0 || h <= 0 || (!hf && !(hb && bw > 0))) return;
  float rr = fminf((float)r, fminf(w, h) * 0.5f), cx = x + w * 0.5f, cy = y + h * 0.5f, hx = w * 0.5f - rr, hy = h * 0.5f - rr;
  int x0 = max(0, x - 1), x1 = min(480, x + w + 1), y0 = max(0, y - 1), y1 = min(320, y + h + 1);
  y0 = max(y0, cvY0); y1 = min(y1, cvY1 + 1);
  bool bord = hb && bw > 0;
  for (int py = y0; py < y1; py++) for (int px = x0; px < x1; px++) {
    float qx = fabsf(px + 0.5f - cx) - hx, qy = fabsf(py + 0.5f - cy) - hy;
    float mx = fmaxf(qx, 0), my = fmaxf(qy, 0);
    float dd = sqrtf(mx * mx + my * my) + fminf(fmaxf(qx, qy), 0) - rr;
    float ao = clamp01(0.5f - dd); if (ao <= 0) continue;
    float ai = bord ? clamp01(0.5f - (dd + bw)) : ao;
    uint16_t *p = &cBase[py * 480 + px];
    if (bord) {
      if (hf) { *p = blend565(*p, cf, a8(ao * cFillA)); *p = blend565(*p, cb, a8(ao - ai)); }
      else *p = blend565(*p, cb, a8(ao - ai));
    } else *p = blend565(*p, cf, a8(ao * cFillA));
  }
}
// ---- 2.87: przezroczystosc tla elementu (ta = 0..100 %) i gradient napisow ----
static inline uint16_t mix565(uint16_t a, uint16_t b, int wb, int den) {   // mieszanie dwoch kolorow RGB565: wb/den = udzial koloru b
  int wa = den - wb;
  int r = (((a >> 11) & 31) * wa + ((b >> 11) & 31) * wb) / den, g = (((a >> 5) & 63) * wa + ((b >> 5) & 63) * wb) / den, bl = ((a & 31) * wa + (b & 31) * wb) / den;
  return (uint16_t)((r << 11) | (g << 5) | bl);
}
static uint16_t *taSnap(const CEl &e, int &x0, int &y0, int &rw, int &rh) {   // zapamietuje fragment ekranu pod elementem (przed rysowaniem)
  int x = e.x, y = e.y, w = e.w, h = e.h;
  if (fabsf(e.rot) > 0.01f) { int rr = (int)(hypotf((float)w, (float)h) / 2) + 2; int cx = e.x + w / 2, cy = e.y + h / 2; x = cx - rr; y = cy - rr; w = h = rr * 2; }
  x0 = max(0, x); y0 = max(0, y); int x1 = min(480, x + w), y1 = min(320, y + h); rw = x1 - x0; rh = y1 - y0;
  if (rw <= 0 || rh <= 0 || !cBase) return nullptr;
  uint16_t *sv = (uint16_t *)ps_malloc((size_t)rw * rh * 2); if (!sv) sv = (uint16_t *)malloc((size_t)rw * rh * 2);
  if (!sv) return nullptr;
  for (int y2 = 0; y2 < rh; y2++) memcpy(sv + y2 * rw, cBase + (y0 + y2) * 480 + x0, rw * 2);
  return sv;
}
static void taBlend(uint16_t *sv, int x0, int y0, int rw, int rh, uint8_t ta) {   // po narysowaniu: wynik = tlo * ta + element * (100 - ta)
  if (!sv) return;
  int wn = 100 - (int)ta;
  for (int y2 = 0; y2 < rh; y2++) { uint16_t *d = cBase + (y0 + y2) * 480 + x0; const uint16_t *o = sv + y2 * rw; for (int x2 = 0; x2 < rw; x2++) if (d[x2] != o[x2]) d[x2] = mix565(o[x2], d[x2], wn, 100); }
  free(sv);
}
static void aaDrawE(uint16_t *buf, int bw, int bh, int pen16, int base, const AAFont &f, const String &s, const CEl &e) {   // napis; z gradientem (e.gm i drugi kolor) plynnie od e.c do e.cg wzdluz napisu
  if (!(e.gm && e.hg)) { aaDraw(buf, bw, bh, pen16, base, f, s, e.c); return; }
  int tw = aaWidth(f, s), px0 = pen16 / 16, x0 = px0 - 2, x1 = px0 + tw + 2, y0 = base - f.asc - 1, y1 = base - f.asc + f.lh + 1;
  int cx0 = max(0, x0), cx1 = min(bw, x1), cy0 = max(0, y0), cy1 = min(bh, y1);
  if (cx1 <= cx0 || cy1 <= cy0) return;
  int rw = cx1 - cx0, rh = cy1 - cy0;
  uint16_t *sv = (uint16_t *)ps_malloc((size_t)rw * rh * 2); if (!sv) sv = (uint16_t *)malloc((size_t)rw * rh * 2);
  if (!sv) { aaDraw(buf, bw, bh, pen16, base, f, s, e.c); return; }
  for (int y2 = 0; y2 < rh; y2++) { memcpy(sv + y2 * rw, buf + (cy0 + y2) * bw + cx0, rw * 2); memset(buf + (cy0 + y2) * bw + cx0, 0, rw * 2); }
  aaDraw(buf, bw, bh, pen16, base, f, s, 0xFFFF);   // bialy napis na czarnym: jasnosc = pokrycie litery
  float inv = 1.0f / (float)max(1, tw);
  for (int y2 = 0; y2 < rh; y2++) for (int x2 = 0; x2 < rw; x2++) {
    uint16_t *d = buf + (cy0 + y2) * bw + cx0 + x2; uint16_t o = sv[y2 * rw + x2]; int c = (*d >> 5) & 63;
    if (c == 0) { *d = o; continue; }
    uint16_t col = ditherLerp(e.c, e.cg, (float)(cx0 + x2 - px0) * inv, cx0 + x2, cy0 + y2);
    *d = c >= 62 ? col : mix565(o, col, c, 63);
  }
  free(sv);
}
static void aaTxG(uint16_t *buf, int bw, int bh, int pen16, int base, const AAFont &f, const String &s, uint16_t fg) {
  if (!aaGr) { aaDraw(buf, bw, bh, pen16, base, f, s, fg); return; }
  CEl t; t.c = fg; t.cg = aaG2; t.hg = true; t.gm = 1; aaDrawE(buf, bw, bh, pen16, base, f, s, t);
}
static void custTextAt(uint16_t *dst, int dw, int dh, int ox, int oy, const CEl &e, const String &v) {   // dst = bufor o szerokosci dw; (ox,oy) = lewy gorny rog pola w tym buforze
  const AAFont &f = *e.f; String t = fitText(f, v, e.w); int tw = aaWidth(f, t);
  int st = e.al == 0 ? 0 : (e.al == 1 ? (e.w - tw) / 2 : e.w - tw);
  aaDrawE(dst, dw, dh, (ox + st) * 16, oy + f.asc, f, t, e);
}
// ---- dodatkowe dane do pol "Dane": slonce, ksiezyc, odliczanie, zegary swiatowe ----
static int64_t dfc(int y, int m, int d) { y -= m <= 2; int64_t era = (y >= 0 ? y : y - 399) / 400; int64_t yoe = y - era * 400; int64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1; int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy; return era * 146097 + doe - 719468; }   // dni od 1970-01-01
static int sunOn(int y, int m, int n) {   // n>0: n-ta niedziela miesiaca, n<0: ostatnia; zwraca dzien miesiaca
  static const uint8_t DM[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int dim = DM[m - 1] + ((m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) ? 1 : 0);
  int dow1 = (int)((dfc(y, m, 1) + 4) % 7), first = 1 + (7 - dow1) % 7;
  return n > 0 ? first + 7 * (n - 1) : first + 7 * ((dim - first) / 7);
}
struct WCity { const char *k; int16_t o; uint8_t r; };
static const WCity WC[] = {{"lon", 0, 1}, {"war", 60, 1}, {"nyc", -300, 2}, {"chi", -360, 2}, {"lax", -480, 2}, {"tok", 540, 0}, {"syd", 600, 3}, {"dxb", 240, 0}, {"pek", 480, 0}, {"mos", 180, 0}, {"del", 330, 0}, {"sao", -180, 0}, {"utc", 0, 0}};
static bool wcDst(uint8_t r, int16_t o, int64_t u) {   // czy w danym miescie jest czas letni (UE, USA, poludniowa Australia)
  if (!r) return false;
  time_t t = (time_t)u; struct tm g; gmtime_r(&t, &g); int y = g.tm_year + 1900;
  if (r == 1) return u >= dfc(y, 3, sunOn(y, 3, -1)) * 86400 + 3600 && u < dfc(y, 10, sunOn(y, 10, -1)) * 86400 + 3600;
  if (r == 2) return u >= dfc(y, 3, sunOn(y, 3, 2)) * 86400 + 7200 - o * 60 && u < dfc(y, 11, sunOn(y, 11, 1)) * 86400 + 7200 - (o + 60) * 60;
  return u < dfc(y, 4, sunOn(y, 4, 1)) * 86400 + 7200 - o * 60 || u >= dfc(y, 10, sunOn(y, 10, 1)) * 86400 + 7200 - o * 60;
}
static String wcTime(const String &key) {   // godzina w wybranym miescie (24 h)
  time_t u = time(nullptr); if (u < 100000) return "--:--";
  for (uint8_t i = 0; i < sizeof(WC) / sizeof(WC[0]); i++) if (key == WC[i].k) {
    int off = WC[i].o + (wcDst(WC[i].r, WC[i].o, (int64_t)u) ? 60 : 0); time_t l = u + (time_t)off * 60; struct tm g; gmtime_r(&l, &g);
    char b[8]; snprintf(b, 8, "%02d:%02d", g.tm_hour, g.tm_min); return b;
  }
  return "--:--";
}
static void moonCalc(float &pct, String &name) {   // faza ksiezyca z daty (przyblizenie: 29,53 doby od nowiu 6.01.2000)
  time_t u = time(nullptr); const double SY = 29.530588853; double age = fmod((double)(u - 947182440) / 86400.0, SY); if (age < 0) age += SY;
  pct = (float)((1.0 - cos(2.0 * M_PI * age / SY)) * 50.0);
  static const char *MN[] = {"Nów", "Sierp przybywa", "Pierwsza kwadra", "Garb przybywa", "Pełnia", "Garb ubywa", "Ostatnia kwadra", "Sierp ubywa"};
  name = MN[((int)((age + 1.845) / 3.691)) % 8];
}
static bool dateArg(const String &a, int64_t &days, String &label) {   // "RRRR-MM-DD|Etykieta" -> dni od 1970 i etykieta
  int y = 0, m = 0, d = 0; if (sscanf(a.c_str(), "%d-%d-%d", &y, &m, &d) != 3 || m < 1 || m > 12 || d < 1 || d > 31 || y < 1970) return false;
  int p = a.indexOf('|'); label = p >= 0 ? a.substring(p + 1) : String(""); label.trim(); days = dfc(y, m, d); return true;
}
static String dniTxt(int64_t n) { return String((long)n) + (n == 1 ? " dzień" : " dni"); }
static String custVal(uint8_t d, const String &arg) {
  if (cTest) { static const char *TV[] = {"88:88", "88:88:88", "Poniedziałek, 28 października 2026", "28.10.2026", "Poniedziałek", "Radio Zachód Szczecin – Muzyka Dla Każdego", "Wolfgang Amadeus Mozart & Orchestra", "Bohemian Rhapsody (Remastered 2011) – Extended", "Wolfgang Amadeus Mozart & Orchestra - Bohemian Rhapsody (Remastered 2011)", "-38°C", "Szczebrzeszyn Górny", "-38° / -38°", "100%", "188 km/h", "100%", "-100 dBm", "AAC+ 320 kb/s", "100%", "99:59:59", "Dzisiaj: urodziny Krzysztofa / Jutro: wizyta u lekarza", "99/99", "-38°", "-38°", "999", "999", "999/999", "Najlepsze stacje rockowe świata", "99", "99", "88:88", "88:88", "88 h 88 min", "Garb przybywa - 100%", "100%", "Ostatnia kwadra", "UV 88", "1088 hPa", "88.8 mm", "100%", "AQI 188", "bardzo zła", "888 ug/m3", "8.88 zł", "8.88 zł", "8.88 zł", "8.88 EUR", "Urlop w Zakopanem: 888 dni", "Bez papierosów: 8888 dni", "88:88", "Pogodnie · 88°C (min 88° / maks 88°)", "28", "października", "2026"}; if (d < sizeof(TV) / sizeof(TV[0])) return TV[d]; }
  struct tm ti; bool ok = getLocalTime(&ti, 0); char b[28]; static String ckT[4];   // ostatnia dobra godzina: bez migniecia kresek
  switch (d) {
    case 0: if (!ok) return ckT[0].length() ? ckT[0] : String("--:--"); snprintf(b, 28, "%02d:%02d", ti.tm_hour, ti.tm_min); ckT[0] = b; return ckT[0];
    case 1: if (!ok) return ckT[1].length() ? ckT[1] : String("--:--:--"); snprintf(b, 28, "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec); ckT[1] = b; return ckT[1];
    case 2: if (!ok || ti.tm_year <= 100) return "Synchronizacja czasu…"; return String(DAYS_PL[ti.tm_wday]) + ", " + ti.tm_mday + " " + MONTHS_PL[ti.tm_mon] + " " + (ti.tm_year + 1900);
    case 3: if (!ok || ti.tm_year <= 100) return "--.--.----"; snprintf(b, 28, "%02d.%02d.%04d", ti.tm_mday, ti.tm_mon + 1, ti.tm_year + 1900); return b;
    case 4: if (!ok || ti.tm_year <= 100) return ""; return DAYS_PL[ti.tm_wday];
    case 5: return playingSt >= 0 ? stations[playingSt].name : String("");
    case 6: return artist;
    case 7: return titleTxt.length() ? titleTxt : (playingSt >= 0 ? stations[playingSt].name : String(""));   // brak tytulu: nazwa stacji
    case 8: return artist.length() ? (titleTxt.length() ? artist + " - " + titleTxt : artist) : (titleTxt.length() ? titleTxt : (playingSt >= 0 ? stations[playingSt].name : String("")));
    case 9: return wx.ok ? String((int)lroundf(wx.t)) + "°C" : String("--");
    case 10: return S.wxLabel.length() ? S.wxLabel : S.city;
    case 11: return wx.ok ? String((int)lroundf(wx.tmin)) + "° / " + (int)lroundf(wx.tmax) + "°" : String("--");
    case 12: return wx.ok ? String(wx.hum) + "%" : String("--");
    case 13: return wx.ok ? String((int)lroundf(wx.wind)) + " km/h" : String("--");
    case 14: return muted ? String("MUTE") : String(S.vol) + "%";
    case 15: return String(WiFi.RSSI()) + " dBm";
    case 16: return audio.isRunning() ? String(audio.getCodecname()) + " " + (int)(audio.getBitRate() / 1000) + " kb/s" : String("");
    case 17: { uint32_t fi = audio.inBufferFilled(), fr = audio.inBufferFree(); int pc = (fi + fr) ? fi * 100 / (fi + fr) : 0; return String(pc) + "%"; }
    case 18: { int sc = audio.isRunning() ? (millis() - startedAt) / 1000 : 0; if (sc >= 3600) snprintf(b, 28, "%d:%02d:%02d", sc / 3600, (sc / 60) % 60, sc % 60); else snprintf(b, 28, "%02d:%02d", sc / 60, sc % 60); return b; }
    case 19: return remText();
    case 20: return String(curIdx + 1) + "/" + String(colCount());
    case 21: return wx.ok ? String((int)lroundf(wx.tmin)) + "°" : String("--");
    case 22: return wx.ok ? String((int)lroundf(wx.tmax)) + "°" : String("--");
    case 23: return playingSt >= 0 ? String(playingSt + 1) : String("-");
    case 24: return String((int)stations.size());
    case 25: return (playingSt >= 0 ? String(playingSt + 1) : String("-")) + "/" + String((int)stations.size());
    case 26: return (curCol >= 0 && curCol < (int)cols.size()) ? String(cols[curCol]) : String("");
    case 27: return String(curCol + 1);
    case 28: return String((int)cols.size());
    case 29: return fcOk ? String(fc[0].sr) : String("--:--");
    case 30: return fcOk ? String(fc[0].ss) : String("--:--");
    case 31: { if (!fcOk) return "--"; int a = 0, c2 = 0, b2 = 0, d2 = 0; if (sscanf(fc[0].sr, "%d:%d", &a, &c2) != 2 || sscanf(fc[0].ss, "%d:%d", &b2, &d2) != 2) return "--"; int mn = (b2 * 60 + d2) - (a * 60 + c2); if (mn < 0) mn += 1440; return String(mn / 60) + " h " + (mn % 60) + " min"; }
    case 32: { float pc; String nm; moonCalc(pc, nm); return nm + " - " + (int)lroundf(pc) + "%"; }
    case 33: { float pc; String nm; moonCalc(pc, nm); return String((int)lroundf(pc)) + "%"; }
    case 34: { float pc; String nm; moonCalc(pc, nm); return nm; }
    case 35: return fcOk ? String("UV ") + (int)lroundf(fc[0].uv) : String("--");
    case 36: return (wx.ok && wx.pres > 0) ? String((int)lroundf(wx.pres)) + " hPa" : String("--");
    case 37: return fcOk ? String(fc[0].rain, 1) + " mm" : String("--");
    case 38: return fcOk ? String(fc[0].pop) + "%" : String("--");
    case 39: return aqiV >= 0 ? String("AQI ") + aqiV : String("--");
    case 40: { if (aqiV < 0) return "--"; return aqiV <= 20 ? "bardzo dobra" : aqiV <= 40 ? "dobra" : aqiV <= 60 ? "umiarkowana" : aqiV <= 80 ? "zła" : aqiV <= 100 ? "bardzo zła" : "skrajnie zła"; }
    case 41: return pmV >= 0 ? String((int)lroundf(pmV)) + " ug/m3" : String("--");
    case 42: return fxP > 0 ? String(fxP, 2) + " zł" : String("--");
    case 43: return (fxP > 0 && fxE > 0) ? String(fxP / fxE, 2) + " zł" : String("--");
    case 44: return (fxP > 0 && fxU > 0) ? String(fxP / fxU, 2) + " zł" : String("--");
    case 45: return fxE > 0 ? String(fxE, 2) + " EUR" : String("--");
    case 46: case 47: {   // odliczanie do daty / dni od daty (data i etykieta z pola tekstowego elementu)
      int64_t dd; String lb; if (!ok || !dateArg(arg, dd, lb)) return "ustaw datę";
      int64_t td = dfc(ti.tm_year + 1900, ti.tm_mon + 1, ti.tm_mday), n = d == 46 ? dd - td : td - dd; String pre = lb.length() ? lb + ": " : String("");
      if (n == 0) return pre + (d == 46 ? "dziś!" : "dziś"); if (n < 0) return pre + (d == 46 ? "minęło" : "jeszcze nie");
      return pre + dniTxt(n);
    }
    case 48: return wcTime(arg);
    case 49: {   // cala pogoda w jednej linii (do przewijania)
      if (!wx.ok) return "--";
      String s = String(wxDesc(wx.code)) + " · " + String((int)lroundf(wx.t)) + "°C (min " + String((int)lroundf(wx.tmin)) + "° / maks " + String((int)lroundf(wx.tmax)) + "°) · wiatr " + String((int)lroundf(wx.wind)) + " km/h · wilgotność " + String(wx.hum) + "% · zachmurzenie " + String(wx.cloud) + "%";
      if (wx.pres > 0) s += " · ciśnienie " + String((int)lroundf(wx.pres)) + " hPa";
      return s;
    }
    case 50: if (!ok || ti.tm_year <= 100) return ""; return String(ti.tm_mday);
    case 51: if (!ok || ti.tm_year <= 100) return ""; return MONTHS_PL[ti.tm_mon];
    case 52: if (!ok || ti.tm_year <= 100) return ""; return String(ti.tm_year + 1900);
  }
  return "";
}
// ---- 2.111: pole "Przypomnienie": tekst zastepczy (1-3 pozycje na zmiane) oraz pokazywanie bez przewijania (zapala sie / plynnie) ----
#define FB_TXT 250   // wlasny napis
#define FB_HOL 251   // najblizsze swieto
#define FB_OLD 252   // dolne pole: dawny wybor "gdy brak przypomnienia"
static void fbParse(Fb &b, JsonObject o) {
  b.n = (uint8_t)constrain((int)(o["fbn"] | 0), 0, 4); b.md = (uint8_t)constrain((int)(o["fbm"] | 0), 0, 3); b.sec = (uint16_t)constrain((int)(o["fbs"] | 10), 3, 600);
  const char *cs = o["fbc"] | ""; b.hc = cs[0] == '#' || cs[0] == '@'; b.c = custCol(cs);
  const char *cg = o["fbg"] | ""; b.hg = b.hc && (cg[0] == '#' || cg[0] == '@'); b.cg = custCol(cg);   // drugi kolor: przejscie wzdluz napisu
  static const char *KD[4] = {"fb1", "fb2", "fb3", "fb4"}, *KA[4] = {"fa1", "fa2", "fa3", "fa4"}, *KP[4] = {"fp1", "fp2", "fp3", "fp4"};
  for (int k = 0; k < 4; k++) {
    const char *dn = o[KD[k]] | "time"; b.d[k] = 0; b.a[k] = String((const char *)(o[KA[k]] | "")); b.p[k] = String((const char *)(o[KP[k]] | "")); b.p[k].trim();
    if (!strcmp(dn, "txt")) b.d[k] = FB_TXT; else if (!strcmp(dn, "hol")) b.d[k] = FB_HOL;
    else for (uint8_t i = 0; i < sizeof(CFLD) / sizeof(CFLD[0]); i++) if (i != 19 && !strcmp(dn, CFLD[i])) b.d[k] = i;
  }
}
static String withPre(const String &p, const String &v) { return p.length() && v.length() ? p + " " + v : v; }   // 2.112: "Napis przed", np. "Wschód: 07:46" (bez wartosci nie ma tez napisu)
static String fbVal(const Fb &b, int k) {
  if (b.d[k] == FB_TXT) return b.a[k];
  if (b.d[k] == FB_HOL) { static String h; static uint32_t at = 0; if (!at || millis() - at > 5000) { h = holidayText(); at = millis() | 1; } return h; }
  if (b.d[k] == FB_OLD) return fieldFb(b.a[k] == "0" ? 2 : 1);
  return withPre(b.p[k], custVal(b.d[k], b.a[k]));
}
// 2.115: pola Wykonawca (6) / Tytul (7) / oba (8): czy stacja podaje utwor. Nazwa radia wyslana zamiast tytulu = brak utworu; po zniknieciu utworu 5 s czekania, zeby nic nie migalo miedzy piosenkami.
struct SongF { String v, hold; uint32_t miss = 0; int st = -9; bool gone = false; }; static SongF sgF[3];
static bool songEmpty(const String &s) { for (size_t i = 0; i < s.length(); i++) if (isalnum((unsigned char)s[i]) || (uint8_t)s[i] >= 128) return false; return true; }
static bool songSame(String a, String b) {   // ta sama nazwa bez wzgledu na wielkosc liter, spacje i koncowki typu "Radio Zet Polska"
  a.trim(); b.trim(); a.toLowerCase(); b.toLowerCase(); if (a.length() < 3 || b.length() < 3) return a == b;
  return a == b || a.startsWith(b + " ") || b.startsWith(a + " ");
}
static void songTick(uint32_t nm) {
  static uint32_t at = 0; if (at && nm - at < 200) return; at = nm | 1;
  String a = artist, t = titleTxt, nz = playingSt >= 0 && playingSt < (int)stations.size() ? stations[playingSt].name : String("");
  a.trim(); t.trim(); if (songEmpty(a) || (nz.length() && songSame(a, nz))) a = ""; if (songEmpty(t) || (!a.length() && nz.length() && songSame(t, nz))) t = "";
  for (int k = 0; k < 3; k++) {
    SongF &g = sgF[k]; if (g.st != playingSt) { g.st = playingSt; g.hold = ""; g.miss = 0; g.gone = false; }   // inna stacja: stary utwor od razu znika
    String v = k == 0 ? a : k == 1 ? t : (a.length() && t.length() ? a + " - " + t : (a.length() ? a : t));
    if (v.length()) { g.v = g.hold = v; g.miss = 0; g.gone = false; continue; }
    if (!g.miss) g.miss = nm | 1;
    if (!g.gone && (int32_t)(nm - g.miss) >= 5000) g.gone = true;
    g.v = g.gone ? String("") : g.hold;
  }
}
static String fbPrim(Fb &b) {   // glowna tresc pola: przypomnienie albo utwor
  if (!b.sd) return remText();
  if (!b.n) { b.wait = false; return withPre(b.pre, custVal(b.sd, "")); }   // bez tekstu zastepczego: jak dotad
  const SongF &g = sgF[b.sd - 6]; b.wait = !g.gone; return withPre(b.pre, g.v);
}
static int fbCnt(const Fb &b, const String &rem) {   // ile pozycji do pokazania: aktywne przypomnienia albo teksty zastepcze
  if (!rem.length()) return b.wait ? 0 : b.n;
  if (b.sd) return 1;   // tytul moze zawierac " / "
  int c = 1, p = 0; while ((p = rem.indexOf(" / ", p)) >= 0) { c++; p += 3; } return c;
}
static String fbItem(const Fb &b, const String &rem, int k) {
  if (!rem.length()) return k < b.n && !b.wait ? fbVal(b, k) : String("");
  if (b.sd) return rem;
  int p = 0; while (k-- > 0) { p = rem.indexOf(" / ", p); if (p < 0) return String(""); p += 3; }
  int q = rem.indexOf(" / ", p); return q < 0 ? rem.substring(p) : rem.substring(p, q);
}
static bool fbMove(Fb &b, const String &rem, uint32_t nm, uint32_t dur, bool hold, String &v) {   // wybiera biezaca pozycje (pomija puste); true = zmienila sie pozycja
  uint8_t src = rem.length() ? 1 : (b.n && !b.wait ? 2 : 0); int cnt = fbCnt(b, rem); bool ch = false;
  if (src != b.src) { b.src = src; b.i = 0; b.t0 = nm; b.done = false; ch = true; }
  if (b.i >= cnt) { b.i = 0; b.t0 = nm; ch = true; }
  v = cnt ? fbItem(b, rem, b.i) : String("");
  if (cnt > 1 && (!v.length() || (nm - b.t0 >= dur && !hold))) {
    for (int k = 1; k < cnt; k++) { int j = (b.i + k) % cnt; String w = fbItem(b, rem, j); if (w.length()) { b.i = j; v = w; ch = true; break; } }
    b.t0 = nm; b.done = false;
  }
  return ch;
}
static uint32_t fbDur(const Fb &b) { return b.src == 1 ? 6000 : (uint32_t)b.sec * 1000; }
static String fbScroll(Fb &b, const String &rem, bool isLong, uint32_t nm) {   // tryby "jak dotad" i "przewija sie": przypomnienia w jednym pasku, teksty zastepcze po kolei (dlugi zmienia sie dopiero po przejechaniu calosci)
  if (rem.length()) { b.src = 1; return rem; }
  String v; fbMove(b, rem, nm, fbDur(b), isLong && !b.done, v); return v;
}
static const AAFont *fbShrink(const AAFont *f, const String &v, int w) {   // mniejsza czcionka z tej samej rodziny, zeby tekst zmiescil sie w calosci (nie mniej niz ok. 55% i 12 px)
  static const uint8_t SZ[8] = {34, 22, 18, 16, 14, 12, 11, 10};
  static const AAFont *const FR[2][8] = {{&F34R, &F22R, &F18R, &F16R, &F14R, &F12R, &F11R, &F10R}, {&F34B, &F22B, &F18B, &F16B, &F14B, &F12B, &F11B, &F10B}};
  static const AAFont *const FX[3][3] = {{&FP34, &FP22, &FP16}, {&FA34, &FA22, &FA16}, {&FM34, &FM22, &FM16}}; static const uint8_t SX[3] = {34, 22, 16};
  for (int r = 0; r < 2; r++) for (int i = 0; i < 8; i++) if (FR[r][i] == f) {
    const int b0 = SZ[i]; while (aaWidth(*FR[r][i], v) > w && i < 7 && SZ[i + 1] >= 12 && SZ[i + 1] * 100 >= 55 * b0) i++;
    return FR[r][i];
  }
  for (int r = 0; r < 3; r++) for (int i = 0; i < 3; i++) if (FX[r][i] == f) { int b0 = SX[i]; while (aaWidth(*FX[r][i], v) > w && i < 2 && SX[i + 1] * 100 >= 55 * b0) i++; return FX[r][i]; }
  return f;
}
static void fbSplit(Fb &b, const AAFont *f0, const String &v, int w) {   // dzieli tekst na czesci mieszczace sie w polu (po slowach)
  b.ps.clear(); b.full = v; b.pf = fbShrink(f0, v, w);
  if (aaWidth(*b.pf, v) <= w) { b.ps.push_back(v); return; }
  auto put = [&](String &t) { t.trim(); if (t.length() && b.ps.size() < 12) b.ps.push_back(fitText(*b.pf, t, w)); t = ""; };
  String cur; int p = 0, n = v.length();
  while (p < n) {   // najpierw po fragmentach oddzielonych kropka (opis pogody), za dlugi fragment po slowach
    int q = v.indexOf(" · ", p); String sg = q < 0 ? v.substring(p) : v.substring(p, q); p = q < 0 ? n : q + 4;
    String t = cur.length() ? cur + " · " + sg : sg;
    if (aaWidth(*b.pf, t) <= w) { cur = t; continue; }
    put(cur);
    for (int a = 0, m = sg.length(); a < m;) {
      int e = sg.indexOf(' ', a); if (e < 0) e = m; String wd = sg.substring(a, e); a = e + 1; if (!wd.length()) continue;
      String x = cur.length() ? cur + " " + wd : wd; if (cur.length() && aaWidth(*b.pf, x) > w) { put(cur); cur = wd; } else cur = x;
    }
    if (p < n && b.ps.size() && aaWidth(*b.pf, sg) > w) put(cur);
  }
  put(cur); if (b.ps.empty()) b.ps.push_back(String(""));
}
static bool fbLitStep(Fb &b, const AAFont *f0, int w, bool test, uint32_t nm) {   // jedna klatka pola bez przewijania; true = trzeba narysowac b.cur (jasnosc b.al)
  bool draw = false;
  if (b.fresh || nm - b.tv >= 200) {
    b.tv = nm; String rem = test ? (b.sd ? withPre(b.pre, custVal(b.sd, "")) : custVal(19, "")) : fbPrim(b), v;
    int np = max(1, (int)b.ps.size()); uint32_t dur = std::max<uint32_t>(fbDur(b), (uint32_t)np * 3000);
    if (fbMove(b, rem, nm, dur, false, v)) { b.part = 0; b.tp = nm; fbSplit(b, f0, v, w); }
    else if (v != b.full || b.ps.empty()) { size_t k = b.ps.size(); fbSplit(b, f0, v, w); if (b.ps.size() != k) { b.part = 0; b.tp = nm; } }
    np = b.ps.size(); if (b.part >= np) { b.part = 0; b.tp = nm; }
    if (np > 1 && nm - b.tp >= std::max<uint32_t>(3000, fbDur(b) / np)) { b.part = (b.part + 1) % np; b.tp = nm; }
    uint32_t id = ((uint32_t)b.src << 16) | ((uint32_t)b.i << 8) | (uint32_t)b.part;
    if (id != b.id) { b.id = id; if (!b.fresh && b.cur.length()) { b.ph = 1; b.phT = nm; } else { b.cur = b.ps[b.part]; b.cf = b.pf; b.csrc = b.src; b.ph = 2; b.phT = nm; if (b.md == 1) { b.ph = 0; b.al = 255; } draw = true; } }
    else if (b.ph != 1 && b.ps[b.part] != b.cur) { b.cur = b.ps[b.part]; b.cf = b.pf; b.csrc = b.src; draw = true; }   // ta sama pozycja, nowa wartosc (np. minuta): bez mrugania
  }
  if (b.ph) {
    uint32_t t = nm - b.phT, T = b.md == 2 ? 250 : 120; static const uint8_t ST = 51; int a;
    if (b.ph == 1) {
      if (t >= T) { b.cur = b.ps[b.part]; b.cf = b.pf; b.csrc = b.src; b.ph = b.md == 2 ? 2 : 0; b.phT = nm; a = b.md == 2 ? 0 : 255; b.al = a ? 0 : 1; }
      else a = b.md == 2 ? 255 - (int)(t * 255 / T) : 0;
    } else { if (t >= T) { b.ph = 0; a = 255; } else a = (int)(t * 255 / T); }
    a = (a + ST / 2) / ST * ST; if (a != b.al) { b.al = (uint8_t)a; draw = true; }   // najwyzej 5 stopni jasnosci w kazda strone
  }
  if (b.fresh) { b.fresh = false; draw = true; }
  return draw;
}
static void fbPaint(const Fb &b, const CEl &e, int x, int y, int w, const AAFont &f0, bool cust, uint16_t bg) {   // e: kolory i wyrownanie; y = gorna krawedz pola
  int h = f0.lh; if (w <= 0 || w * h > TB_PX || !b.cf) return;
  auto bgp = [&](int px, int py) -> uint16_t { return cust ? cBase[(y + py) * 480 + x + px] : (underOn ? underAt(x + px, y + py) : bg); };
  for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) tb[py * w + px] = bgp(px, py);
  if (b.al && b.cur.length()) {
    const AAFont &f = *b.cf; String t = fitText(f, b.cur, w); int tw = aaWidth(f, t), st = e.al == 0 ? 0 : (e.al == 1 ? (w - tw) / 2 : w - tw);
    aaDrawE(tb, w, h, st * 16, (h - f.lh) / 2 + f.asc, f, t, e);
    if (b.al < 255) for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) { uint16_t o = bgp(px, py), &d = tb[py * w + px]; if (d != o) d = mix565(o, d, b.al, 255); }
  }
  GF(draw16bitRGBBitmap, x, y, tb, w, h);
}
static inline bool custFbLit(const CEl &e) { return e.fbi >= 0 && e.t == 'd' && fbLit(cFb[e.fbi]) && e.f && e.w > 0 && min((int)e.w, 480) * (int)e.f->lh <= TB_PX; }
static String custElVal(CEl &e, uint32_t nm) {   // wartosc pola z danymi; "Przypomnienie" z tekstem zastepczym ma osobna droge
  if (e.fbi < 0 || cTest) return withPre(e.pre, custVal(e.d, e.s));
  Fb &b = cFb[e.fbi]; String v = fbScroll(b, fbPrim(b), e.st && e.tw > min((int)e.w, 480), nm);
  bool alt = b.src == 2 && b.hc; e.c = alt ? b.c : b.c0; e.gm = alt ? (b.hg ? 1 : 0) : b.gm0; e.cg = alt && b.hg ? b.cg : b.cg0; e.hg = alt ? b.hg : b.c0h; return v;
}
static void custFbStep(uint32_t nm) {   // pola "zapala sie" / "plynnie" na wlasnej stronie
  for (CEl &e : cel) {
    if ((e.pg && e.pg != cPage) || !custFbLit(e)) continue;
    Fb &b = cFb[e.fbi]; if (e.last.length() == 1 && e.last[0] == 1) { b.fresh = true; e.last = "\x02"; }   // ekran narysowany od nowa
    int w = min((int)e.w, 480), x = constrain((int)e.x, 0, 480 - w), y = constrain((int)e.y, 0, 320 - (int)e.f->lh);
    if (!fbLitStep(b, e.f, w, cTest, nm)) continue;
    CEl t; t.al = e.al; t.c = b.c0; t.cg = e.cg; t.hg = e.hg; t.gm = b.gm0; if (b.csrc == 2 && b.hc) { t.c = b.c; t.gm = b.hg ? 1 : 0; if (b.hg) { t.cg = b.cg; t.hg = true; } }
    fbPaint(b, t, x, y, w, *e.f, true, 0);
  }
}
static void fbSync(int side) {   // ustawienia dolnego pola -> fbB[side] (tylko po zmianie)
  const String &x = side ? S.brX : S.blX; int fb = side ? S.brFb : S.blFb; String k = String(fb) + x; if (k == fbBk[side]) return; fbBk[side] = k;
  Fb b; JsonDocument d; if (x.length() && deserializeJson(d, x) == DeserializationError::Ok && d.is<JsonObject>()) fbParse(b, d.as<JsonObject>());
  if (fb != 10) { b.n = 1; b.d[0] = FB_OLD; b.a[0] = String(side); b.hc = b.hg = false; }
  fbB[side] = b;
}
static void fbMainStep(uint32_t nm) {   // dolne pola ekranu glownego w trybach "zapala sie" / "plynnie"
  for (int s = 0; s < 2; s++) {
    if (!fbMainLit(s) || (s ? cName : cCnt) != "\x02") continue;
    const AAFont *f = s ? mSt.f : &F16B; int w = s ? mSt.w : 172; if (w <= 0 || !f) continue;
    Fb &b = fbB[s]; if (!fbLitStep(b, f, w, false, nm)) continue;
    CEl t; t.al = s ? mSt.al : 0; t.c = b.csrc == 2 && b.hc ? b.c : K(C_STATION); if (b.csrc == 2 && b.hg) { t.gm = 1; t.hg = true; t.cg = b.cg; }
    fbPaint(b, t, s ? mSt.x : 16, (s ? mSt.base : 295) - f->asc, w, *f, false, thMain.panel);
  }
}
static void custIcon(uint8_t k, float x, float y, uint16_t c) {   // ikony wbudowane (rozmiar staly), rysowane w buforze ekranu
  switch (k) {
    case 0: icoWifi(x, y, c); break; case 1: icoSpeaker(x, y, c); break; case 2: icoPin(x, y, c, cBg); break; case 3: icoNote(x, y, c); break;
    case 4: icoDrop(x, y, c); break; case 5: icoWind(x, y, c); break; case 6: icoRadio(x, y, c, cBg); break; case 7: icoSliders(x, y, c); break;
    case 8: icoGear(x, y, c, cBg); break; case 9: icoAntenna(x, y, c); break; case 10: icoStar(x, y, c); break;
  }
}
static int custNum(uint8_t d) {   // wartosc 0..100 dla paska
  if (d == 0) return muted ? 0 : constrain((int)S.vol, 0, 100);
  if (d == 1) { uint32_t fi = audio.inBufferFilled(), fr = audio.inBufferFree(); return (fi + fr) ? (int)(fi * 100 / (fi + fr)) : 0; }
  return constrain(((int)WiFi.RSSI() + 90) * 100 / 50, 0, 100);
}
static void custImg(uint16_t *dst, int dw, int dh, int ox, int oy, uint8_t idx, int sz, uint16_t tint) {   // ikona z biblioteki (64x64) skalowana do sz, wygladzona
  bool mono = idx >= ICOC_N; int k = mono ? idx - ICOC_N : idx; const float sc = 64.0f / sz;
  for (int py = 0; py < sz; py++) {
    int yy = oy + py; if (yy < 0 || yy >= dh || yy < cvY0 || yy > cvY1) continue;
    for (int px = 0; px < sz; px++) {
      int xx = ox + px; if (xx < 0 || xx >= dw) continue;
      float a = 0, r = 0, g = 0, b = 0;
      for (int sy = 0; sy < 2; sy++) for (int sx = 0; sx < 2; sx++) {
        float fx = (px + (sx + 0.5f) * 0.5f) * sc - 0.5f, fy = (py + (sy + 0.5f) * 0.5f) * sc - 0.5f;
        int x0 = (int)floorf(fx), y0 = (int)floorf(fy); float tx = fx - x0, ty = fy - y0;
        for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) {
          int sxp = constrain(x0 + i, 0, 63), syp = constrain(y0 + j, 0, 63), id = syp * 64 + sxp;
          float wgt = (i ? tx : 1 - tx) * (j ? ty : 1 - ty);
          float av = (mono ? pgm_read_byte(&ICOM_A[k][id]) : pgm_read_byte(&ICOC_A[k][id])) * wgt / 255.0f;
          a += av;
          if (!mono) { uint16_t c = pgm_read_word(&ICOC_RGB[k][id]); r += av * ((c >> 11) & 31); g += av * ((c >> 5) & 63); b += av * (c & 31); }
        }
      }
      if (a < 0.04f) continue;
      uint16_t col = tint;
      if (!mono) { float inv = 1.0f / a; col = ((uint16_t)constrain((int)(r * inv + 0.5f), 0, 31) << 11) | ((uint16_t)constrain((int)(g * inv + 0.5f), 0, 63) << 5) | (uint16_t)constrain((int)(b * inv + 0.5f), 0, 31); }
      float al = a * 0.25f; if (al > 1) al = 1;
      uint16_t *p = &dst[yy * dw + xx]; *p = al >= 0.98f ? col : blend565(*p, col, a8(al));
    }
  }
}
static void custPhotoDraw(const CEl &e) {   // zdjecie z galerii radia w ramce (prostokat / zaokraglone / kolo / na przemian), dowolnej wielkosci, przyciete do proporcji ramki
  int w = constrain((int)e.w, 4, 480), h = constrain((int)e.h, 4, 320);
  int x = constrain((int)e.x, 0, 480 - w), y = constrain((int)e.y, 0, 320 - h);
  int rad = (e.alt && e.flip) ? min(w, h) / 2 : e.r;
  float rr = fminf((float)rad, fminf((float)w, (float)h) * 0.5f), cx = w * 0.5f, hx = w * 0.5f - rr, hy = h * 0.5f - rr;
  float sx0 = 0, sy0 = 0, sw = PH_SZ, sh = PH_SZ;
  if (w > h) { sh = PH_SZ * (float)h / w; sy0 = (PH_SZ - sh) * 0.5f; } else if (h > w) { sw = PH_SZ * (float)w / h; sx0 = (PH_SZ - sw) * 0.5f; }
  int band = max(1, TB_PX / w);
  for (int y0 = 0; y0 < h; y0 += band) {
    int bh = min(band, h - y0);
    for (int py = 0; py < bh; py++) memcpy(tb + py * w, cBase + (y + y0 + py) * 480 + x, w * 2);
    if (phOk && phBuf) {
      for (int py = 0; py < bh; py++) {
        int gy = y0 + py; float cy = h * 0.5f;
        int syp = constrain((int)(sy0 + (gy + 0.5f) * sh / h), 0, PH_SZ - 1);
        for (int px = 0; px < w; px++) {
          float qx = fabsf(px + 0.5f - cx) - hx, qy = fabsf(gy + 0.5f - cy) - hy, mx = fmaxf(qx, 0), my = fmaxf(qy, 0);
          float dd = sqrtf(mx * mx + my * my) + fminf(fmaxf(qx, qy), 0) - rr, ao = clamp01(0.5f - dd); if (ao <= 0) continue;
          uint16_t src = phBuf[syp * PH_SZ + constrain((int)(sx0 + (px + 0.5f) * sw / w), 0, PH_SZ - 1)];
          uint16_t *p = &tb[py * w + px]; *p = ao >= 0.98f ? src : blend565(*p, src, a8(ao));
        }
      }
    }
    GF(draw16bitRGBBitmap, x, y + y0, tb, w, bh);
  }
}
static int shapeUnit(int k, float *ux, float *uy);
static int custPicId(const CEl &e) {   // ktore zdjecie z zestawu okna jest teraz widoczne (zmiana co psec sekund)
  if (e.pfv && e.pn > 0) return e.pfv;
  if (e.pn > 1 && e.psec > 0) return e.pids[e.pi % e.pn];   // 2.113: czas liczony od pokazania zdjecia
  return e.pn ? e.pids[0] : e.x2;
}
// ---- zdjecia w JPEG (biblioteka JPEGDEC): plik cu_<id>.bin moze byc surowy (naglowek w,h + RGB565) albo JPEG (zaczyna sie od FF D8) ----
static uint16_t *jpgDst = nullptr; static int jpgW = 0, jpgH = 0;
static bool jpgServe = false; static void custServe();   // jpgServe: rozpakowanie z wyprzedzeniem - w trakcie dekodera przewijane napisy ida dalej
static int jpgDrawCb(JPEGDRAW *p) {
  if (xTaskGetCurrentTaskHandle() == uiTask) { if (jpgServe) custServe(); else pumpAudio(); }   // rozpakowywanie JPEG nie moze zaglodzic dzwieku
  if (!jpgDst) return 0;
  for (int iy = 0; iy < p->iHeight; iy++) {
    int yy = p->y + iy; if (yy < 0 || yy >= jpgH) continue;
    int cw = min((int)p->iWidth, jpgW - p->x); if (cw <= 0 || p->x < 0) continue;
    memcpy(jpgDst + (size_t)yy * jpgW + p->x, p->pPixels + (size_t)iy * p->iWidth, (size_t)cw * 2);
  }
  return 1;
}
static SemaphoreHandle_t jpgMx = xSemaphoreCreateMutex();
static uint16_t *custJpgMem(uint8_t *buf, size_t n, int &w, int &h) {   // rozpakowuje JPEG z pamieci do bufora RGB565 w PSRAM (zwolnic free()); nullptr przy bledzie
  const bool ui = xTaskGetCurrentTaskHandle() == uiTask;   // dekoder i bufor docelowy sa wspolne: jeden JPEG naraz, a czekajaca glowna petla dalej karmi dzwiek
  while (xSemaphoreTake(jpgMx, pdMS_TO_TICKS(5)) != pdTRUE) if (ui) pumpAudio();
  void *mem = heap_caps_aligned_alloc(16, sizeof(JPEGDEC), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!mem) mem = heap_caps_aligned_alloc(16, sizeof(JPEGDEC), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  uint16_t *out = nullptr;
  if (mem) {
    JPEGDEC *jd = new (mem) JPEGDEC();
    if (jd->openRAM(buf, (int)n, jpgDrawCb)) {
      w = jd->getWidth(); h = jd->getHeight();
      if (w >= 2 && h >= 2 && w <= 480 && h <= 320) {
        out = (uint16_t *)allocBuf((size_t)w * h * 2);
        if (out) { jpgDst = out; jpgW = w; jpgH = h; jd->setPixelType(RGB565_LITTLE_ENDIAN); if (!jd->decode(0, 0, 0)) { free(out); out = nullptr; } jpgDst = nullptr; }
      }
      jd->close();
    }
    jd->~JPEGDEC(); heap_caps_free(mem);
  }
  xSemaphoreGive(jpgMx); return out;
}
static uint16_t *custJpgLoad(File &f, int &w, int &h) {   // JPEG z pliku -> RGB565 w PSRAM (zwolnic free()); nullptr przy bledzie
  size_t n = f.size(); if (n < 100 || n > 300000) return nullptr;
  uint8_t *buf = (uint8_t *)allocBuf(n); if (!buf) return nullptr;
  f.seek(0);
  { const bool ui = xTaskGetCurrentTaskHandle() == uiTask; size_t g = 0; while (g < n) { if (ui) pumpAudio(); size_t r = f.read(buf + g, min((size_t)4096, n - g)); if (!r) break; g += r; } if (g != n) { free(buf); return nullptr; } }   // po 4 KB: dzwiek nie czeka na caly plik
  uint16_t *out = custJpgMem(buf, n, w, h);
  free(buf); return out;
}
static void custPicDraw(uint16_t *dst, const CEl &e, int pidOv = -1, uint16_t *jbPre = nullptr, int w0Pre = 0, int h0Pre = 0, int pyA = 0, int pyB = -1) {   // pidOv/jbPre/pyA/pyB: wersja do rysowania z wyprzedzeniem (inne zdjecie, juz rozpakowany JPEG, tylko pasek wierszy)   // wlasne zdjecie wgrane z kreatora (/dane/zdjecia/cu_<id>.bin: naglowek w,h + RGB565), w ramce o ksztalcie jak zdjecia
  if (!fsOk || e.x2 <= 0) return;
  int pid = pidOv >= 0 ? pidOv : custPicId(e);
  int zm = e.zm, kox = e.ox, koy = e.oy; for (int q = 0; q < e.pn; q++) if (e.pids[q] == pid) { zm = e.kz[q]; kox = e.kx[q]; koy = e.ky[q]; break; }   // kadr tego zdjecia
  File f; uint16_t *jb = nullptr; int w0 = 0, h0 = 0;
  if (jbPre) { jb = jbPre; w0 = w0Pre; h0 = h0Pre; }
  else {
    f = LittleFS.open("/dane/zdjecia/cu_" + String(pid) + ".bin", "r"); if (!f) return;
    uint16_t hd[2]; if (f.read((uint8_t *)hd, 4) != 4) { f.close(); return; }
    if (hd[0] == 0xD8FF) { jb = custJpgLoad(f, w0, h0); f.close(); if (!jb) return; }   // plik JPEG
    else { if (hd[0] < 2 || hd[1] < 2 || hd[0] > 480 || hd[1] > 320) { f.close(); return; } w0 = hd[0]; h0 = hd[1]; }
  }
  int w = constrain((int)e.w, 4, 480), h = constrain((int)e.h, 4, 320);
  int xA = max(0, (int)-e.x), xB = min(w, 480 - (int)e.x);
  if (xB <= xA) { if (jb && !jbPre) free(jb); if (f) f.close(); return; }
  uint16_t *rowA = jb ? nullptr : (uint16_t *)malloc(w0 * 4);
  if (!jb && !rowA) { if (f) f.close(); return; }
  uint16_t *rowB = rowA ? rowA + w0 : nullptr; int idA = -1, idB = -1; const uint16_t *rA = nullptr, *rB = nullptr;
  float rr = fminf((float)e.r, fminf((float)w, (float)h) * 0.5f), rrCeil = rr + 0.5f;
  float cx = w * 0.5f, cy = h * 0.5f, hx = w * 0.5f - rr, hy = h * 0.5f - rr;
  float k = fmaxf((float)w / w0, (float)h / h0) * fmaxf(100, zm) / 100.0f, invK = 1.0f / k;
  float dw = w0 * k, dh = h0 * k;
  float left = (w - dw) / 2 - kox / 100.0f * (dw - w) / 2, top = (h - dh) / 2 - koy / 100.0f * (dh - h) / 2;
  uint8_t dimA = e.st ? a8(e.st / 100.0f) : 0;
  float ux[64], uy[64], xs[64]; int pn = e.al ? shapeUnit(e.al - 1, ux, uy) : 0, xm = 0;
  bool fast1to1 = (jb && w0 == w && h0 == h && zm == 100 && !kox && !koy);
  int32_t fxStart = (int32_t)lroundf(((xA + 0.5f - left) * invK - 0.5f) * 65536.0f);
  int32_t fxStep = (int32_t)lroundf(invK * 65536.0f);
  static const uint8_t bay[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
  int pyEnd = (pyB < 0) ? h : min(pyB, h);
  for (int py = pyA; py < pyEnd; py++) {
    if ((py & 1) == 0) pumpAudio();
    int yy = e.y + py; if (yy < 0 || yy >= 320) continue;
    if (fast1to1 && !pn && rr < 0.5f && !dimA) {
      memcpy(dst + (size_t)yy * 480 + (e.x + xA), jb + (size_t)py * w0 + xA, (size_t)(xB - xA) * 2);
      continue;
    }
    if (pn) {
      xm = 0; float sy2 = py + 0.5f;
      for (int i = 0; i < pn; i++) {
        int j2 = (i + 1) % pn; float y1 = uy[i] * (h - 1), y2 = uy[j2] * (h - 1);
        if ((y1 <= sy2 && y2 > sy2) || (y2 <= sy2 && y1 > sy2)) {
          if (xm < 64) xs[xm++] = ux[i] * (w - 1) + (sy2 - y1) * (ux[j2] - ux[i]) * (w - 1) / (y2 - y1);
        }
      }
      for (int a = 1; a < xm; a++) { float v = xs[a]; int b = a - 1; while (b >= 0 && xs[b] > v) { xs[b + 1] = xs[b]; b--; } xs[b + 1] = v; }
    }
    uint32_t wy = 0;
    if (!fast1to1) {
      float fy = (py + 0.5f - top) * invK - 0.5f;
      int y0 = (int)floorf(fy); wy = (uint32_t)constrain((int)((fy - y0) * 256.0f + 0.5f), 0, 256);
      int ya = constrain(y0, 0, h0 - 1), yb = constrain(y0 + 1, 0, h0 - 1);
      if (jb) { rA = jb + (size_t)ya * w0; rB = jb + (size_t)yb * w0; }
      else {
        if (ya != idA) {
          if (ya == idB) { uint16_t *t = rowA; rowA = rowB; rowB = t; idB = idA; idA = ya; }
          else { f.seek(4 + (size_t)ya * w0 * 2); if (f.read((uint8_t *)rowA, (size_t)w0 * 2) != (size_t)w0 * 2) break; idA = ya; }
        }
        if (yb != idB) { f.seek(4 + (size_t)yb * w0 * 2); if (f.read((uint8_t *)rowB, (size_t)w0 * 2) != (size_t)w0 * 2) break; idB = yb; }
        rA = rowA; rB = rowB;
      }
    }
    uint32_t vy = 256u - wy;
    bool midY = (!pn && py >= rrCeil && (py + 1.0f) <= h - rrCeil);
    const uint8_t *byRow = &bay[(py & 3) << 2];
    int32_t fx16 = fxStart;
    uint16_t *dstRow = dst + (size_t)yy * 480;
    for (int px = xA; px < xB; px++, fx16 += fxStep) {
      float ao;
      if (pn) {
        ao = 0; for (int a = 0; a + 1 < xm; a += 2) if (px + 0.5f >= xs[a] && px + 0.5f < xs[a + 1]) { ao = 1; break; }
      } else if ((midY && px >= 1 && px < w - 1) || (py >= 1 && py < h - 1 && px >= rrCeil && (px + 1.0f) <= w - rrCeil)) {
        ao = 1.0f;
      } else {
        float qx = fabsf(px + 0.5f - cx) - hx, qy = fabsf(py + 0.5f - cy) - hy;
        float mx = fmaxf(qx, 0), my = fmaxf(qy, 0);
        float dd = sqrtf(mx * mx + my * my) + fminf(fmaxf(qx, qy), 0) - rr;
        ao = clamp01(0.5f - dd);
      }
      if (ao <= 0) continue;
      uint16_t src;
      if (fast1to1) {
        src = jb[(size_t)py * w0 + px];
      } else {
        int x0 = (fx16 >= 0) ? (fx16 >> 16) : -(((-fx16) + 65535) >> 16);
        uint32_t wx = (uint32_t)((fx16 - (x0 << 16) + 128) >> 8), vx = 256u - wx;
        int xa = constrain(x0, 0, w0 - 1), xb = constrain(x0 + 1, 0, w0 - 1);
        uint16_t c00 = rA[xa], c10 = rA[xb], c01 = rB[xa], c11 = rB[xb];
        uint32_t w00 = vx * vy, w10 = wx * vy, w01 = vx * wy, w11 = wx * wy;
        uint32_t dth = ((uint32_t)byRow[px & 3] * 2u + 1u) << 11;   // ordered Bayer 4x4 dithering (bez znieksztalcenia skali 5/6-bit)
        int ir = (int)(((c00 >> 11) * w00 + (c10 >> 11) * w10 + (c01 >> 11) * w01 + (c11 >> 11) * w11 + dth) >> 16);
        int ig = (int)((((c00 >> 5) & 63) * w00 + ((c10 >> 5) & 63) * w10 + ((c01 >> 5) & 63) * w01 + ((c11 >> 5) & 63) * w11 + dth) >> 16);
        int ib = (int)(((c00 & 31) * w00 + (c10 & 31) * w10 + (c01 & 31) * w01 + (c11 & 31) * w11 + dth) >> 16);
        if (ir > 31) ir = 31;
        if (ig > 63) ig = 63;
        if (ib > 31) ib = 31;
        src = (uint16_t)((ir << 11) | (ig << 5) | ib);
      }
      if (dimA) src = blend565(src, 0x0000, dimA);
      uint16_t *p = &dstRow[e.x + px];
      *p = ao >= 0.98f ? src : blend565(*p, src, a8(ao));
    }
  }
  if (jb) { if (!jbPre) free(jb); } else { free(rowA < rowB ? rowA : rowB); f.close(); }
}
static void custSqDraw(uint16_t *dst, const CEl &e, const uint16_t *sb, int SZ) {   // obraz kwadratowy (logo stacji / okladka) w ramce: kwadrat, zaokraglony albo kolo, przezroczyste tlo
  int d = constrain((int)min((int)e.w, (int)e.h), 8, 240);
  float rr = fminf((float)e.r, d * 0.5f), c0 = d * 0.5f, hx = d * 0.5f - rr, k = (float)SZ / d;
  for (int py = 0; py < d; py++) {
    int yy = e.y + py; if (yy < 0 || yy >= 320) continue;
    for (int px = 0; px < d; px++) {
      int xx = e.x + px; if (xx < 0 || xx >= 480) continue;
      float qx = fabsf(px + 0.5f - c0) - hx, qy = fabsf(py + 0.5f - c0) - hx, mx = fmaxf(qx, 0), my = fmaxf(qy, 0);
      float ao = clamp01(0.5f - (sqrtf(mx * mx + my * my) + fminf(fmaxf(qx, qy), 0) - rr)); if (ao <= 0) continue;
      float fx = (px + 0.5f) * k - 0.5f, fy = (py + 0.5f) * k - 0.5f; int x0 = (int)floorf(fx), y0 = (int)floorf(fy); float wx = fx - x0, wy = fy - y0;
      int xa = constrain(x0, 0, SZ - 1), xb = constrain(x0 + 1, 0, SZ - 1), ya = constrain(y0, 0, SZ - 1), yb = constrain(y0 + 1, 0, SZ - 1);
      uint16_t top = blend565(sb[ya * SZ + xa], sb[ya * SZ + xb], a8(wx)), bot = blend565(sb[yb * SZ + xa], sb[yb * SZ + xb], a8(wx));
      uint16_t src = blend565(top, bot, a8(wy));
      uint16_t *p = &dst[yy * 480 + xx]; *p = ao >= 0.98f ? src : blend565(*p, src, a8(ao));
    }
  }
}
static void custLogoDraw(uint16_t *dst, const CEl &e) { if (logoOk && logoBuf) custSqDraw(dst, e, logoBuf, LOGO_SZ); }   // logo aktualnej stacji
static void custCoverDraw(uint16_t *dst, const CEl &e) {   // okladka granego utworu; gdy jej nie ma - logo stacji
  if (coverOk && coverBuf && coverW >= 8) custSqDraw(dst, e, coverBuf, coverW); else custLogoDraw(dst, e);
}
static void custSegDraw(const CEl &e, const struct tm &ti) {   // zegar cyfrowy 7-segmentowy (HH:MM albo HH:MM:SS), 24 h, przezroczyste tlo
  int H = constrain((int)e.h, 16, 160); float th = fmaxf(2.0f, H / 9.0f), dw = H * 0.52f, g = th * 0.9f, cw = th * 1.9f;
  int nd = e.al ? 6 : 4, nc = e.al ? 2 : 1, W = (int)ceilf(nd * dw + nc * cw + (nd + nc - 1) * g);
  if (W > 480 || W * H > TB_PX) return;
  int x = constrain((int)e.x, 0, 480 - W), y = constrain((int)e.y, 0, 320 - H);
  for (int py = 0; py < H; py++) memcpy(tb + py * W, cBase + (y + py) * 480 + x, W * 2);
  cvUse(tb, W, H);
  static const uint8_t SG[10] = {63, 6, 91, 79, 102, 109, 125, 7, 127, 111};
  int dg[6] = {ti.tm_hour / 10, ti.tm_hour % 10, ti.tm_min / 10, ti.tm_min % 10, ti.tm_sec / 10, ti.tm_sec % 10};
  float ox = 0, hh = H / 2.0f, vh = hh - th * 0.9f, vy = th * 0.6f, vy2 = hh + th * 0.3f, rr = th * 0.3f;
  for (int p = 0; p < (e.al ? 3 : 2); p++) {
    if (p) { float cx = ox + (cw - th) / 2; cvRRect(cx, H * 0.3f - th / 2, th, th, rr, e.c); cvRRect(cx, H * 0.7f - th / 2, th, th, rr, e.c); ox += cw + g; }
    for (int k = 0; k < 2; k++) {
      uint8_t m = SG[dg[p * 2 + k]];
      const float S[7][4] = {{th * 0.5f, 0, dw - th, th}, {dw - th, vy, th, vh}, {dw - th, vy2, th, vh}, {th * 0.5f, H - th, dw - th, th}, {0, vy2, th, vh}, {0, vy, th, vh}, {th * 0.5f, hh - th / 2, dw - th, th}};
      for (int i = 0; i < 7; i++) { if ((m >> i) & 1) cvRRect(ox + S[i][0], S[i][1], S[i][2], S[i][3], rr, e.c); else if (e.hb) cvRRect(ox + S[i][0], S[i][1], S[i][2], S[i][3], rr, e.cb); }
      ox += dw + g;
    }
  }
  GF(draw16bitRGBBitmap, x, y, tb, W, H);
}
static void custEqStep() {   // plynne poziomy slupkow (jak na zwyklym ekranie), bez rysowania
  static uint32_t t = 0; if (millis() - t < 45) return; t = millis();
  bool live = eqUpdate();
  for (int i = 0; i < 12; i++) { int n = barLv[i]; if (barTg[i] > n) n = live ? min(barTg[i], n + 5) : n + 1; else if (barTg[i] < n) n = max(barTg[i], n - 2); barLv[i] = n; }
}
static uint16_t eqCol(const CEl &e, float t) {
  uint16_t c2 = e.hb ? e.cb : e.c;
  if (e.hf) return t < 0.5f ? blend565(e.c, e.cf, a8(t * 2)) : blend565(e.cf, c2, a8((t - 0.5f) * 2));   // 3 kolory: dol -> srodek -> gora
  return blend565(e.c, c2, a8(t));
}
static void custEqDraw(const CEl &e) {
  int w = min((int)e.w, 480), h = min((int)e.h, 320);
  if (w <= 0 || h <= 0 || w * h > TB_PX) return;
  int x = constrain((int)e.x, 0, 480 - w), y = constrain((int)e.y, 0, 320 - h);
  for (int py = 0; py < h; py++) memcpy(tb + py * w, cBase + (y + py) * 480 + x, w * 2);
  cvUse(tb, w, h);
  int nb = e.d, st = e.al, gap = 2, bw = max(2, (w - (nb - 1) * gap) / nb), segs = max(2, h / 5);
  static uint8_t pk[24];
  if (st == 0 || st == 1) {   // slupki segmentowe (1 = z opadajacymi szczytami)
    for (int i = 0; i < nb; i++) {
      int lv = barLv[i * 12 / nb], hh = lv * segs / 9, bx = i * (bw + gap);
      for (int j = 0; j < hh; j++) cvRRect(bx, h - (j + 1) * 5 + 1, bw, 4, 1, eqCol(e, j / (float)max(1, segs - 1)));
      if (st == 1) { if (hh > pk[i]) pk[i] = hh; else if (pk[i] > hh) pk[i]--; if (pk[i] > 0) cvRRect(bx, h - pk[i] * 5 - 4, bw, 3, 1, eqCol(e, 1.0f)); }
    }
  } else if (st == 2) {   // lustrzane: od srodka w gore i w dol
    int half = max(1, segs / 2), mid = h / 2;
    for (int i = 0; i < nb; i++) {
      int lv = barLv[i * 12 / nb], hh = lv * half / 9, bx = i * (bw + gap);
      for (int j = 0; j < hh; j++) { uint16_t c = eqCol(e, j / (float)max(1, half - 1)); cvRRect(bx, mid - (j + 1) * 5, bw, 4, 1, c); cvRRect(bx, mid + j * 5 + 1, bw, 4, 1, c); }
    }
  } else if (st == 3) {   // kropki
    int d = max(3, min(bw, 6));
    for (int i = 0; i < nb; i++) {
      int lv = barLv[i * 12 / nb], hh = lv * segs / 9, bx = i * (bw + gap) + (bw - d) / 2;
      for (int j = 0; j < hh; j++) cvRRect(bx, h - (j + 1) * 5 + 1, d, d, d / 2.0f, eqCol(e, j / (float)max(1, segs - 1)));
    }
  } else if (st == 4) {   // cienkie kreski
    for (int i = 0; i < nb; i++) {
      int lv = barLv[i * 12 / nb], hp = lv * h / 9, bx = nb > 1 ? i * (w - 2) / (nb - 1) : 0;
      for (int j = 0; j < hp; j++) cvRRect(bx, h - 1 - j, 2, 1, 0, eqCol(e, j / (float)max(1, h - 1)));
    }
  } else if (st == 5) {   // fala (wypelniona)
    for (int px = 0; px < w; px++) {
      float f = nb > 1 ? px * (nb - 1) / (float)max(1, w - 1) : 0; int i0 = (int)f, i1 = min(nb - 1, i0 + 1); float fr = f - i0;
      float l = barLv[i0 * 12 / nb] * (1 - fr) + barLv[i1 * 12 / nb] * fr; int hp = (int)(l * h / 9);
      for (int j = 0; j < hp; j += 2) cvRRect(px, h - 1 - j, 1, 2, 0, eqCol(e, j / (float)max(1, h - 1)));
    }
  } else if (st == 6) {   // 6: okragle widmo - promienie wokol srodka
    float cx = w / 2.0f, cy = h / 2.0f, rm = min(w, h) / 2.0f - 1, r0 = rm * 0.33f;
    for (int i = 0; i < nb; i++) {
      float lv = barLv[i * 12 / nb], a = 6.2831853f * i / nb - 1.5707963f, len = r0 + (rm - r0) * lv / 9.0f;
      cvLine(cx + cosf(a) * r0, cy + sinf(a) * r0, cx + cosf(a) * len, cy + sinf(a) * len, 3, eqCol(e, lv / 9.0f));
    }
  } else if (st == 7) {   // 7: matryca LED (wygaszone punkty + zapalone)
    int cell = 6, rows = max(2, h / cell), cw = max(cell, w / nb);
    for (int i = 0; i < nb; i++) {
      int lit = barLv[i * 12 / nb] * rows / 9, bx = i * cw + (cw - cell + 2) / 2;
      for (int j = 0; j < rows; j++) { uint16_t c = eqCol(e, j / (float)max(1, rows - 1)); if (j >= lit) c = blend565(cBg, c, 36); cvRRect(bx, h - (j + 1) * cell + 1, cell - 2, cell - 2, 1.5f, c); }
    }
  } else if (st == 8) {   // 8: pelne zaokraglone slupki
    for (int i = 0; i < nb; i++) {
      int lv = barLv[i * 12 / nb], hp = lv * h / 9, bx = i * (bw + gap), body = hp - bw / 2;
      if (hp < 2) continue;
      for (int j = 0; j < body; j++) cvRRect(bx, h - 1 - j, bw, 1, 0, eqCol(e, j / (float)max(1, h - 1)));
      cvCircle(bx + bw / 2.0f, h - hp + bw / 2.0f, bw / 2.0f, eqCol(e, lv / 9.0f));
    }
  } else {   // 9: pulsujace pierscienie
    float cx = w / 2.0f, cy = h / 2.0f, rm = min(w, h) / 2.0f - 2;
    for (int i = 0; i < nb; i++) { float lv = barLv[i * 12 / nb]; cvRing(cx, cy, max(2.0f, rm * (i + 1) / nb * (0.65f + 0.35f * lv / 9.0f)), 2.0f, eqCol(e, lv / 9.0f)); }
  }
  GF(draw16bitRGBBitmap, x, y, tb, w, h);
}
// ---- ksztalty (wielokaty): wspolrzedne znormalizowane 0..1, ten sam algorytm co w panelu ----
static int shapeUnit(int k, float *ux, float *uy) {
  int n = 0; const float PI2 = 6.2831853f;
  auto P = [&](float x, float y) { ux[n] = x; uy[n] = y; n++; };
  if (k == 0) { P(.5f, 0); P(1, 1); P(0, 1); }
  else if (k == 1) { P(.5f, 0); P(1, .5f); P(.5f, 1); P(0, .5f); }
  else if (k == 2) { for (int i = 0; i < 6; i++) { float a = PI2 * i / 6; P(cosf(a), sinf(a)); } }
  else if (k == 3) { for (int i = 0; i < 10; i++) { float a = PI2 * i / 10 - 1.5707963f, r = (i & 1) ? 0.42f : 1.0f; P(cosf(a) * r, sinf(a) * r); } }
  else if (k == 4) { for (int i = 0; i < 40; i++) { float t = PI2 * i / 40, s = sinf(t); P(16 * s * s * s, -(13 * cosf(t) - 5 * cosf(2 * t) - 2 * cosf(3 * t) - cosf(4 * t))); } }
  else if (k == 5) { P(0, .3f); P(.6f, .3f); P(.6f, 0); P(1, .5f); P(.6f, 1); P(.6f, .7f); P(0, .7f); }
  else if (k == 6) { for (int i = 0; i < 48; i++) { float a = PI2 * i / 48; P(cosf(a), sinf(a)); } }
  else if (k == 7) { for (int i = 0; i <= 24; i++) { float a = 3.14159265f + 3.14159265f * i / 24; P(cosf(a), sinf(a)); } }
  else if (k == 8) { P(.15f, 0); P(.85f, 0); P(1, .15f); P(1, .85f); P(.85f, 1); P(.15f, 1); P(0, .85f); P(0, .15f); }
  else { for (int i = 0; i < 5; i++) { float a = PI2 * i / 5 - 1.5707963f; P(cosf(a), sinf(a)); } }
  float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
  for (int i = 0; i < n; i++) { x0 = min(x0, ux[i]); x1 = max(x1, ux[i]); y0 = min(y0, uy[i]); y1 = max(y1, uy[i]); }
  float dx = max(1e-6f, x1 - x0), dy = max(1e-6f, y1 - y0);
  for (int i = 0; i < n; i++) { ux[i] = (ux[i] - x0) / dx; uy[i] = (uy[i] - y0) / dy; }
  return n;
}
static float sdRR(float px, float py, float cx, float cy, float hw, float hh, float r) {
  float qx = fabsf(px - cx) - (hw - r), qy = fabsf(py - cy) - (hh - r);
  float ox = max(qx, 0.0f), oy = max(qy, 0.0f);
  return sqrtf(ox * ox + oy * oy) + min(max(qx, qy), 0.0f) - r;
}
static float gradT(int md, float u, float v) {   // przejscie kolorow: 0 poziomo, 1 pionowo, 2 pol/pol lewo-prawo, 3 pol/pol gora-dol, 4 ukosnie, 5 od srodka
  if (md == 0) return u; if (md == 1) return v; if (md == 2) return u < 0.5f ? 0 : 1; if (md == 3) return v < 0.5f ? 0 : 1; if (md == 4) return (u + v) * 0.5f;
  float dx = 2 * u - 1, dy = 2 * v - 1; return clamp01(sqrtf(dx * dx + dy * dy));
}
static void custShapeDraw(const CEl &e) {
  float ux[64], uy[64]; int n = shapeUnit(e.al, ux, uy); int w = max(2, (int)e.w), h = max(2, (int)e.h);
  float px[64], py[64], cx0 = e.x + (w - 1) * 0.5f, cy0 = e.y + (h - 1) * 0.5f, cr = cosf(e.rot * 0.0174533f), sr = sinf(e.rot * 0.0174533f);
  float ymn = 1e9f, ymx = -1e9f;
  for (int i = 0; i < n; i++) {
    px[i] = e.x + ux[i] * (w - 1); py[i] = e.y + uy[i] * (h - 1);
    if (fabsf(e.rot) > 0.01f) { float dx = px[i] - cx0, dy = py[i] - cy0; px[i] = cx0 + dx * cr - dy * sr; py[i] = cy0 + dx * sr + dy * cr; }
    ymn = min(ymn, py[i]); ymx = max(ymx, py[i]);
  }
  bool gr = e.gm && e.hg; int md = (int)e.gm - 1;
  if (e.hf) {
    int ya = max(0, (int)floorf(ymn)), yb = min(319, (int)ceilf(ymx));
    float bx0 = 1e9f, bx1 = -1e9f; for (int i = 0; i < n; i++) { bx0 = min(bx0, px[i]); bx1 = max(bx1, px[i]); }
    float bw = max(1.0f, bx1 - bx0), bh = max(1.0f, ymx - ymn);
    for (int yy = ya; yy <= yb; yy++) {
      float xs[64]; int m = 0; float sy = yy + 0.5f;
      for (int i = 0; i < n; i++) { int j = (i + 1) % n; float y1 = py[i], y2 = py[j]; if ((y1 <= sy && y2 > sy) || (y2 <= sy && y1 > sy)) { if (m < 64) xs[m++] = px[i] + (sy - y1) * (px[j] - px[i]) / (y2 - y1); } }
      for (int a = 1; a < m; a++) { float v = xs[a]; int b = a - 1; while (b >= 0 && xs[b] > v) { xs[b + 1] = xs[b]; b--; } xs[b + 1] = v; }
      for (int a = 0; a + 1 < m; a += 2) { int xa = max(0, (int)ceilf(xs[a])), xb = min(479, (int)floorf(xs[a + 1])); for (int xx = xa; xx <= xb; xx++) cBase[yy * 480 + xx] = gr ? ditherLerp(e.cf, e.cg, gradT(md, (xx - bx0) / bw, (yy - ymn) / bh), xx, yy) : e.cf; }
    }
  }
  if (e.hb && e.bw > 0) { cvUse(cBase, 480, 320); for (int i = 0; i < n; i++) { int j = (i + 1) % n; cvLine(px[i], py[i], px[j], py[j], e.bw, e.cb); } }
}
// ---- nowe elementy kreatora: ramka z przejsciem (F), gradient (G), luk (A), winyl (V), zegar analogowy (K) ----
static void custFrame(const CEl &e, bool ring) {   // ring: ramka (obwodka), inaczej wypelnienie gradientem; tryby e.al: 0 poziomo, 1 pionowo, 2 pol/pol lewo-prawo, 3 pol/pol gora-dol, 4 ukosnie, 5 kolowo; e.rot = obrot w stopniach
  float w = e.w, h = e.h; if (w < 2 || h < 2) return;
  cvUse(cBase, 480, 320);
  float hw = w / 2, hh = h / 2, cx = e.x + hw, cy = e.y + hh, r = min((float)e.r, min(hw, hh)), bw = max(1, (int)e.bw);
  float ihw = max(0.5f, hw - bw), ihh = max(0.5f, hh - bw), ir = max(0.0f, min(r - bw, min(ihw, ihh)));
  int gl = ring ? e.d : 0, md = e.al; uint16_t c1 = e.c, c2 = e.hf ? e.cf : e.c;
  bool rt = fabsf(e.rot) > 0.01f; float cr = cosf(e.rot * 0.0174533f), sr = sinf(e.rot * 0.0174533f), ext = rt ? sqrtf(hw * hw + hh * hh) : 0;
  float bx = rt ? cx - ext : e.x, by = rt ? cy - ext : e.y, bw2 = rt ? 2 * ext : w, bh2 = rt ? 2 * ext : h;
  int x0 = max(0, (int)floorf(bx - gl - 1)), x1 = min(479, (int)ceilf(bx + bw2 + gl + 1)), y0 = max(0, (int)floorf(by - gl - 1)), y1 = min(319, (int)ceilf(by + bh2 + gl + 1));
  y0 = max(y0, cvY0); y1 = min(y1, cvY1);
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
    float dxp = x + 0.5f - cx, dyp = y + 0.5f - cy, lx = dxp, ly = dyp;
    if (rt) { lx = dxp * cr + dyp * sr; ly = -dxp * sr + dyp * cr; }
    float px = cx + lx, py = cy + ly, d = sdRR(px, py, cx, cy, hw, hh, r);
    if (d > gl + 1) continue;
    float u = clamp01((px - e.x) / w), v = clamp01((py - e.y) / h), t;
    if (md < 5) t = gradT(md, u, v); else if (ring) t = 0.5f - 0.5f * cosf(atan2f(ly, lx)); else t = gradT(5, u, v);
    uint16_t col = ditherLerp(c1, c2, t, x, y);
    if (d <= 0.5f) {
      float cov = clamp01(0.5f - d);
      if (ring) cov *= 1.0f - clamp01(0.5f - sdRR(px, py, cx, cy, ihw, ihh, ir));
      cvPx(x, y, col, cov);
    } else if (d < gl) { float a = 1.0f - d / gl; cvPx(x, y, col, a * a * 0.55f); }
  }
}
static void custArc(const CEl &e) {   // luk/pierscien z plynnym przejsciem kolorow wzdluz luku; katy w stopniach od gory, zgodnie z ruchem wskazowek; e.rot obraca caly luk
  float R = min((int)e.w, (int)e.h) / 2.0f; if (R < 3) return;
  cvUse(cBase, 480, 320);
  float cx = e.x + e.w / 2.0f, cy = e.y + e.h / 2.0f, th = max(1, (int)e.bw), rc = R - th / 2, a1 = fmodf(e.x2 + e.rot + 720.0f, 360.0f), span = e.y2 - e.x2;
  if (span <= 0) span += 360; if (span <= 0) span = 360;
  uint16_t c1 = e.c, c2 = e.hf ? e.cf : e.c;
  for (int y = max(cvY0, (int)floorf(cy - R - 1)); y <= min(cvY1, (int)ceilf(cy + R + 1)); y++) for (int x = max(0, (int)floorf(cx - R - 1)); x <= min(479, (int)ceilf(cx + R + 1)); x++) {
    float dx = x + 0.5f - cx, dy = y + 0.5f - cy, d = sqrtf(dx * dx + dy * dy);
    float cov = 0.5f - (fabsf(d - rc) - th / 2); if (cov <= 0) continue;
    float ang = atan2f(dx, -dy) * 57.29578f; if (ang < 0) ang += 360;
    float rel = ang - a1; if (rel < 0) rel += 360;
    float da = rel <= span ? min(rel, span - rel) : -min(rel - span, 360 - rel);
    float ed = da * 0.0174533f * d; if (ed < -0.5f) continue;
    cvPx(x, y, ditherLerp(c1, c2, clamp01(rel / span), x, y), cov * clamp01(ed + 0.5f));
  }
}
static void vinylPaint(uint16_t *dst, int dw, int dh, float cx, float cy, float R, const CEl &e, float ang) {   // plyta winylowa: rowki, polysk (obraca sie o ang), etykieta (rozmiar e.lr %), opcjonalna ikona na etykiecie
  cvUse(dst, dw, dh);
  uint16_t disc = e.c, label = e.hf ? e.cf : rgb(0xff9f1a), shine = e.hb ? e.cb : rgb(0x5a6f90);
  float lr = e.lr / 100.0f;
  cvCircle(cx, cy, R, disc);
  uint16_t gr = blend565(disc, 0xFFFF, 26), sh = blend565(disc, shine, 90);
  for (float r = R * (lr + 0.06f); r < R * 0.96f; r += e.st ? 5.0f : 3.0f) cvRing(cx, cy, r, 1.0f, gr);
  float a0 = fmodf(ang + 300, 360), a1 = fmodf(ang + 340, 360), b0 = fmodf(ang + 120, 360), b1 = fmodf(ang + 160, 360);
  cvRing(cx, cy, R * 0.68f, R * 0.52f, sh, a0, a1); cvRing(cx, cy, R * 0.68f, R * 0.52f, sh, b0, b1);
  cvRing(cx, cy, R - 0.5f, 1.0f, blend565(disc, 0xFFFF, 70));
  cvCircle(cx, cy, R * lr, label);
  cvRing(cx, cy, R * lr, 1.5f, blend565(label, 0x0000, 90));
  if (e.d != 255) { int sz = (int)(R * lr * 1.5f); custImg(dst, dw, dh, (int)(cx - sz / 2.0f), (int)(cy - sz / 2.0f), e.d, sz, e.hg ? e.cg : 0xFFFF); cvUse(dst, dw, dh); }
  else cvCircle(cx, cy, max(2.0f, R * 0.045f), cBg);
}
static void custVinyl(const CEl &e) {
  float R = min((int)e.w, (int)e.h) / 2.0f; if (R < 6) return;
  vinylPaint(cBase, 480, 320, e.x + e.w / 2.0f, e.y + e.h / 2.0f, R, e, 0);
}
static void custVinylSpin(const CEl &e, float ang) {   // obracajaca sie plyta: rysowana na wierzchu, w kazdej klatce
  int s = min((int)e.w, (int)e.h); if (s < 12 || s * s > TB_PX) return;
  int x = constrain((int)e.x, 0, 480 - s), y = constrain((int)e.y, 0, 320 - s);
  for (int py = 0; py < s; py++) memcpy(tb + py * s, cBase + (y + py) * 480 + x, s * 2);
  vinylPaint(tb, s, s, s / 2.0f, s / 2.0f, s / 2.0f, e, ang);
  GF(draw16bitRGBBitmap, x, y, tb, s, s);
}
static void custClockFace(const CEl &e) {
  float R = min((int)e.w, (int)e.h) / 2.0f; if (R < 10) return;
  cvUse(cBase, 480, 320);
  float cx = e.x + R, cy = e.y + R, bw = (float)e.bw;
  if (e.hb) cvCircle(cx, cy, R, e.cb);
  if (bw > 0) cvRing(cx, cy, R - bw / 2, bw, e.c);
  for (int i = 0; i < 12; i++) {
    float a = i * 0.5235988f, big = (i % 3 == 0) ? 1.0f : 0.0f, r2 = R - bw - 3, r1 = r2 - R * (big ? 0.16f : 0.08f), s = sinf(a), c = cosf(a);
    cvLine(cx + s * r1, cy - c * r1, cx + s * r2, cy - c * r2, big ? 2.5f : 1.5f, e.c);
  }
}
static void custClockHands(const CEl &e, const struct tm &ti) {
  int s = min((int)e.w, (int)e.h); if (s < 20 || s * s > TB_PX) return;
  int x = constrain((int)e.x, 0, 480 - s), y = constrain((int)e.y, 0, 320 - s);
  for (int py = 0; py < s; py++) memcpy(tb + py * s, cBase + (y + py) * 480 + x, s * 2);
  cvUse(tb, s, s);
  float R = s / 2.0f, cx = R, cy = R;
  float ah = ((ti.tm_hour % 12) + ti.tm_min / 60.0f) * 0.5235988f, am = (ti.tm_min + ti.tm_sec / 60.0f) * 0.1047198f, as = ti.tm_sec * 0.1047198f;
  float k = max(1.0f, R / 70.0f);
  cvLine(cx, cy, cx + sinf(ah) * R * 0.5f, cy - cosf(ah) * R * 0.5f, 4 * k, e.c);
  cvLine(cx, cy, cx + sinf(am) * R * 0.75f, cy - cosf(am) * R * 0.75f, 3 * k, e.c);
  uint16_t sc = e.hf ? e.cf : e.c;
  if (e.al) cvLine(cx - sinf(as) * R * 0.15f, cy + cosf(as) * R * 0.15f, cx + sinf(as) * R * 0.85f, cy - cosf(as) * R * 0.85f, 1.5f * k, sc);
  cvCircle(cx, cy, 3 * k, e.al ? sc : e.c);
  GF(draw16bitRGBBitmap, x, y, tb, s, s);
}
static uint16_t barCol(const CEl &e, float t, int x, int y) {   // do 3 kolorow: poczatek (c) -> srodek (f) -> koniec (g2)
  uint16_t m = e.hf ? e.cf : e.c, hi = e.hg ? e.cg : m;
  return t < 0.5f ? ditherLerp(e.c, m, t * 2, x, y) : ditherLerp(m, hi, (t - 0.5f) * 2, x, y);
}
static void custBarDraw(const CEl &e, int v) {   // style e.st: 0 pasek, 1 kreski, 2 luk, 3 kropki, 4 slupki rosnace (jak zasieg), 5 glosnik z falami
  int w = min((int)e.w, 480), h = min((int)e.h, 320);
  if (w <= 0 || h <= 0 || w * h > TB_PX) return;
  int x = constrain((int)e.x, 0, 480 - w), y = constrain((int)e.y, 0, 320 - h);
  const int fw0 = w, fh0 = h; static uint16_t *vtb = nullptr;
  if (e.vt) { if (!vtb) vtb = (uint16_t *)allocBuf(TB_PX * 2); if (!vtb) return; }
  if (e.vt) { w = fh0; h = fw0; for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) tb[py * w + px] = cBase[(y + fh0 - 1 - px) * 480 + x + py]; }
  else for (int py = 0; py < h; py++) memcpy(tb + py * w, cBase + (y + py) * 480 + x, w * 2);
  cvUse(tb, w, h);
  const bool tr = e.hb; uint16_t trk = tr ? e.cb : 0;   // tlo paska (puste miejsce) tylko gdy ustawione - domyslnie przezroczyste
  int st = e.st; v = constrain(v, 0, 100);
  if (st == 0) {
    float r = fminf((float)e.r, fminf((float)w, (float)h) * 0.5f), hw = w * 0.5f, hh = h * 0.5f; int fw = w * v / 100;
    for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) {
      float cov = clamp01(0.5f - sdRR(px + 0.5f, py + 0.5f, hw, hh, hw, hh, r)); if (cov <= 0) continue;
      uint16_t col = trk;
      if (px < fw) { float cf = clamp01(0.5f - sdRR(px + 0.5f, py + 0.5f, fw * 0.5f, hh, fw * 0.5f, hh, fminf(r, fw * 0.5f))); if (cf > 0) { uint16_t fc = barCol(e, (px + 0.5f) / w, px, py); if (!tr) { cvPx(px, py, fc, cov * cf); continue; } col = cf >= 0.99f ? fc : blend565(trk, fc, a8(cf)); } }
      if (!tr && px >= fw) continue;
      cvPx(px, py, col, cov);
    }
  } else if (st == 1) {
    int N = constrain(w / 6, 6, 40), sw = max(3, w / N), lit = v * N / 100;
    for (int i = 0; i < N; i++) { if (i >= lit && !tr) continue; cvRRect(i * sw, 0, sw - 2, h, 1, i < lit ? barCol(e, i / (float)max(1, N - 1), i * sw, h / 2) : trk); }
  } else if (st == 2) {
    float s = (float)min(w, h), R = s / 2, cx = w / 2.0f, cy = h / 2.0f, th = e.bw > 0 ? (float)e.bw : fmaxf(4.0f, s / 8), rc = R - th / 2, sweep = 270.0f * v / 100.0f;
    for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) {
      float dx = px + 0.5f - cx, dy = py + 0.5f - cy, d = sqrtf(dx * dx + dy * dy), cov = 0.5f - (fabsf(d - rc) - th / 2); if (cov <= 0) continue;
      float ang = atan2f(dx, -dy) * 57.29578f; if (ang < 0) ang += 360;
      float rel = ang - 225.0f; if (rel < 0) rel += 360; if (rel > 270.0f) continue;
      if (rel > sweep && !tr) continue;
      cvPx(px, py, rel <= sweep ? barCol(e, rel / 270.0f, px, py) : trk, cov);
    }
  } else if (st == 3) {
    int N = constrain(w / max(6, h), 4, 30), dm = max(3, min(h, w / N - 2)), lit = v * N / 100;
    for (int i = 0; i < N; i++) { if (i >= lit && !tr) continue; cvCircle(i * (w / (float)N) + dm / 2.0f + 1, h / 2.0f, dm / 2.0f, i < lit ? barCol(e, i / (float)max(1, N - 1), i * (w / N), h / 2) : trk); }
  } else if (st == 4) {
    int n = 5, gp = 3, bwid = max(3, (w - (n - 1) * gp) / n);
    for (int i = 0; i < n; i++) { if (v <= i * 20 && !tr) continue; int hi = h * (i + 1) / n; cvRRect(i * (bwid + gp), h - hi, bwid, hi, 2, v > i * 20 ? barCol(e, i / (float)(n - 1), i * (bwid + gp), h / 2) : trk); }
  } else {
    float u = h / 10.0f, cy = h / 2.0f, cx = 5.5f * u; uint16_t c0 = v > 0 ? barCol(e, 0, 2, 2) : trk;
    if (v > 0 || tr) {
    cvRRect(u, cy - 1.2f * u, 2 * u, 2.4f * u, 1, c0);
    float cone[8] = {3 * u, cy - 1.2f * u, 6 * u, cy - 3.4f * u, 6 * u, cy + 3.4f * u, 3 * u, cy + 1.2f * u}; cvPoly(cone, 4, c0); }
    static const int TH[3] = {10, 40, 70};
    for (int i = 0; i < 3; i++) { if (v <= TH[i] && !tr) continue; cvRing(cx, cy, 3.4f * u + i * 2.1f * u, 1.5f * u, v > TH[i] ? barCol(e, (i + 1) / 3.0f, 4 + i * 8, 2) : trk, 315, 45); }
  }
  if (e.vt) { for (int py = 0; py < h; py++) for (int px = 0; px < w; px++) vtb[(fh0 - 1 - px) * fw0 + py] = tb[py * w + px]; GF(draw16bitRGBBitmap, x, y, vtb, fw0, fh0); return; }
  GF(draw16bitRGBBitmap, x, y, tb, w, h);
}
static uint32_t cDrawN = 0;   // licznik przebudowan ekranu (zdjecie przygotowane wczesniej traci wtedy wazność)
static void custBlit(bool anim) {   // pokazuje gotowy ekran; przy zmianie strony z przejsciem (wysuwanie pasami)
  if (!anim || cTr == 0) { GF(draw16bitRGBBitmap, 0, 0, cBase, 480, 320); return; }
  const int B = 8, H = 320 / B;
  for (int k = 0; k < B; k++) { int i = (cTr == 2) ? B - 1 - k : k; GF(draw16bitRGBBitmap, 0, i * H, cBase + i * H * 480, 480, H); for (uint32_t t8 = millis(); millis() - t8 < 8;) { pumpAudio(); delay(1); } }   // przejscie: w przerwach obslugujemy dzwiek
}
// ---- gestures of knobs (v2.68): knob 0 = volume, 1 = station; gesture 0 rot left, 1 rot right, 2 click, 3 multi-click, 4 hold, 5 long hold
static const char *GACT[] = {"", "none", "volup", "voldn", "stnn", "stnp", "pgn", "pgp", "pg1", "coln", "colp", "briup", "bridn", "mute", "wx", "info", "eq", "custtog"};
static uint8_t cGa[2][6] = {{0}}; static uint8_t cGn[2] = {2, 2}; static uint16_t cGt1[2] = {700, 700}, cGt2[2] = {5000, 5000};
static uint8_t gActId(const char *v) { for (uint8_t i = 0; i < sizeof(GACT) / sizeof(GACT[0]); i++) if (!strcmp(v, GACT[i])) return i; return 0; }
static void custGestParse(JsonDocument &d) {
  memset(cGa, 0, sizeof(cGa)); cGn[0] = cGn[1] = 2; cGt1[0] = cGt1[1] = 700; cGt2[0] = cGt2[1] = 5000;
  JsonObject g = d["gest"].as<JsonObject>();
  if (!g.isNull()) {
    const char *pf[2] = {"v", "s"};
    for (int k = 0; k < 2; k++) {
      for (int i = 0; i < 6; i++) { String key = String(pf[k]) + i; cGa[k][i] = gActId(g[key] | ""); }
      cGn[k] = (uint8_t)constrain((int)(g[String(pf[k]) + "n"] | 2), 2, 5);
      cGt1[k] = (uint16_t)constrain((int)((float)(g[String(pf[k]) + "t1"] | 0.7f) * 1000), 300, 9000);
      cGt2[k] = (uint16_t)constrain((int)((float)(g[String(pf[k]) + "t2"] | 5.0f) * 1000), 1000, 20000);
      if (cGt2[k] <= cGt1[k]) cGt2[k] = cGt1[k] + 500;
    }
  } else {   // stare ustawienia (enc): strony/klik/przytrzymanie
    JsonObject en = d["enc"].as<JsonObject>(); const char *ek[6] = {"e1t", "e1s", "e1l", "e2t", "e2s", "e2l"};
    for (int i = 0; i < 6; i++) {
      const char *v = en[ek[i]] | ""; int k = i / 3, kd = i % 3;
      uint8_t a = !strcmp(v, "next") ? 6 : (!strcmp(v, "prev") ? 7 : (!strcmp(v, "home") ? 8 : (!strcmp(v, "none") ? 1 : 0)));
      if (kd == 0) { if (!strcmp(v, "page")) { cGa[k][0] = 7; cGa[k][1] = 6; } } else cGa[k][kd == 1 ? 2 : 4] = a;
    }
  }
  bool has = false; for (int k = 0; k < 2; k++) for (int i = 0; i < 6; i++) if (cGa[k][i] == 17) has = true;
  if (!has && cGa[1][5] != 0) { cGa[1][5] = 17; cGt2[1] = 5000; }   // zawsze musi byc sposob na powrot do ekranu standardowego
}
static void custPage(int d) {   // d: +1 nastepna, -1 poprzednia, 0 pierwsza strona
  const int N = min((int)cPages, CUST_LIVE);   // strona 6 (kreator ukladow) jest poza obiegiem
  if (cStdRot && cAny) {   // obieg przez ekran standardowy: ..., ostatnia strona, ekran standardowy, strona 1, ...
    if (!cOn) { scrRot(true, d < 0 ? N : 1); return; }
    if (d != 0) { int q = cPage == CUST_WORK ? (d > 0 ? N + 1 : N) : cPage + d; if (q > N || q < 1) { scrRot(false, 0); return; } }
  }
  if (cPages < 2 && cPage != CUST_WORK) return;
  int p = d == 0 ? 1 : (cPage == CUST_WORK && d < 0 ? N : cPage + d); if (p > N) p = 1; if (p < 1) p = N;
  if (p == cPage) return; cPage = p; cRedraw = true;
}
static void custShapeDraw(const CEl &e);
static uint16_t *undGet(int i) { for (auto &q : cUnd) if (q.first == i) return q.second; return nullptr; }
static void undSave(const CEl &e) {   // tlo pod oknem ze zdjeciami (zaokraglone rogi, ksztalty): potrzebne, gdy nastepne zdjecie sklada sie w tle
  int x0 = max(0, (int)e.x), x1 = min(480, e.x + e.w), y0 = max(0, (int)e.y), y1 = min(320, e.y + e.h); if (x1 <= x0 || y1 <= y0 || !psramFound()) return;
  int i = (int)(&e - &cel[0]); uint16_t *b = undGet(i);
  if (!b) { b = (uint16_t *)ps_malloc((size_t)(x1 - x0) * (y1 - y0) * 2); if (!b) return; cUnd.push_back({i, b}); }
  for (int y = y0; y < y1; y++) memcpy(b + (size_t)(y - y0) * (x1 - x0), cBase + (size_t)y * 480 + x0, (size_t)(x1 - x0) * 2);
}
static void custElDraw(const CEl &e) {   // jeden element nieruchomy -> cBase
  if (e.t == 'r') {
    int sa = 0, sb = 0, sc = 0, sd = 0; uint16_t *sv = (e.ta && e.hf) ? taSnap(e, sa, sb, sc, sd) : nullptr;   // przezroczyste tlo: najpierw sama wypelniona bryla, potem mieszanie, na koncu ramka
    if (e.gm && e.hf && e.hg) { CEl g = e; g.t = 'G'; g.c = e.cf; g.cf = e.cg; g.hf = true; g.al = e.gm - 1; g.rot = e.rot; custFrame(g, false); if (e.hb && e.bw > 0 && !sv) custRR(e.x, e.y, e.w, e.h, e.r, e.bw, false, 0, true, e.cb); }
    else custRR(e.x, e.y, e.w, e.h, e.r, e.bw, e.hf, e.cf, e.hb && !sv, e.cb);
    if (sv) { taBlend(sv, sa, sb, sc, sd, e.ta); if (e.hb && e.bw > 0) custRR(e.x, e.y, e.w, e.h, e.r, e.bw, false, 0, true, e.cb); }
  }
  else if (e.t == 'l') {
    cvUse(cBase, 480, 320); float th = max(1, (int)e.bw);
    if (!e.hf && !e.hg) cvLine(e.x, e.y, e.x2, e.y2, th, e.c);
    else { float len = hypotf((float)(e.x2 - e.x), (float)(e.y2 - e.y)); int N = constrain((int)(len / 3), 2, 160);   // linia z przejsciem: poczatek -> srodek -> koniec (krotkie odcinki)
      for (int i = 0; i < N; i++) { float t0 = i / (float)N, t1 = (i + 1) / (float)N; uint16_t col = barCol(e, (t0 + t1) * 0.5f, e.x + (int)((e.x2 - e.x) * t0), e.y + (int)((e.y2 - e.y) * t0));
        cvLine(e.x + (e.x2 - e.x) * t0, e.y + (e.y2 - e.y) * t0, e.x + (e.x2 - e.x) * t1, e.y + (e.y2 - e.y) * t1, th, col); } }
  }
  else if (e.t == 't') { if (!e.st) custTextAt(cBase, 480, 320, e.x, e.y, e, e.s); }
  else if (e.t == 'i') { cvUse(cBase, 480, 320); custIcon(e.d, e.x, e.y, e.c); }
  else if (e.t == 'm') custImg(cBase, 480, 320, e.x, e.y, e.d, e.w, e.c);
  else if (e.t == 'u') custPicDraw(cBase, e);
  else if (e.t == 'O') custLogoDraw(cBase, e);
  else if (e.t == 'C') custCoverDraw(cBase, e);
  else if (e.t == 's') {
    if (e.ta && e.hf) { int sa, sb, sc, sd; uint16_t *sv = taSnap(e, sa, sb, sc, sd); CEl f = e; f.hb = false; custShapeDraw(f); taBlend(sv, sa, sb, sc, sd, e.ta); if (e.hb && e.bw > 0) { CEl b = e; b.hf = false; custShapeDraw(b); } }
    else custShapeDraw(e);
  }
  else if (e.t == 'F') custFrame(e, true);
  else if (e.t == 'G') { if (e.ta) { int sa, sb, sc, sd; uint16_t *sv = taSnap(e, sa, sb, sc, sd); custFrame(e, false); taBlend(sv, sa, sb, sc, sd, e.ta); } else custFrame(e, false); }
  else if (e.t == 'A') custArc(e);
  else if (e.t == 'V') { if (!e.st) custVinyl(e); }
  else if (e.t == 'K') custClockFace(e);
}
static void custDraw(bool anim = false) {
  if (cLoadPg != cPage) { custLoadingScr(); custReload(); }   // zmiana strony: radio trzyma w RAM tylko biezaca strone
  if (!cBase) cBase = (uint16_t *)allocBuf(480 * 320 * 2);
  if (!cBase) return;
  { uint8_t pi = cPage < 10 ? cPage : 1; cBg = cBgP[pi]; cPhoto = cPhP[pi]; cFillA = 1.0f - cTrP[pi] / 100.0f; }
  photoBg = cPhoto; underOn = false;
  if (cPhoto) { for (int y = 0; y < 320; y++) for (int x = 0; x < 480; x++) cBase[y * 480 + x] = bgAt(x, y); }
  else for (int i = 0; i < 480 * 320; i++) cBase[i] = cBg;
  bool hasPh = false;
  for (const CEl &e : cel) {
    pumpAudio();   // dzwiek ma pierwszenstwo: po kazdym elemencie karmimy dekoder
    if (e.pg && e.pg != cPage) continue;
    if (e.t == 'p') hasPh = true;
    if (e.t == 'u' && e.pn > 1 && e.psec > 0 && !e.pfv && (e.r > 0 || e.al > 0)) undSave(e);
    custElDraw(e);
  }
  if (hasPh && !phOk && !phIds.empty()) phRefresh();
  cFillA = 1.0f;
  cDrawN++;
  custBlit(anim);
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
// ---- przewijane napisy na wlasnym ekranie (2.109): naprzemiennie - przesuwa sie tylko jeden, po pelnym okrazeniu i postoju rusza nastepny.
// Tresc i szerokosc sa sprawdzane co 250 ms (nie co klatke), a na ekran idzie tylko ten napis, ktory sie przesunal.
static uint32_t cMqT0 = 0, cMqLast = 0, cMqScan = 0; static bool cMqRst = false;
static inline uint32_t custMqMs() { return (uint32_t)constrain(S.mqMs, 20, 80); }
static inline bool custMqOn(const CEl &e) { return e.st && !custFbLit(e) && (e.t == 't' || e.t == 'd') && (!e.pg || e.pg == cPage) && e.f && e.w > 0 && min((int)e.w, 480) * (int)e.f->lh <= TB_PX; }
static inline bool custMqLong(const CEl &e) { return custMqOn(e) && e.tw > min((int)e.w, 480); }
static bool custMqPause(uint32_t nm) { return cMqCur < 0 || nm - cMqT0 < 1500; }   // true, gdy zaden napis sie nie przesuwa (brak dlugich napisow albo postoj przed ruszeniem)
static void custMqNext(uint32_t nm) {   // kolej na nastepny dlugi napis tej strony (przy jednym: on sam, po postoju)
  int n = (int)cel.size(), c = (cMqCur >= 0 && cMqCur < n) ? cMqCur : -1; cMqCur = -1; cMqT0 = nm; cMqRst = false;
  for (int k = 1; k <= n; k++) { int i = (c + k) % n; if (custMqLong(cel[i])) { cMqCur = i; return; } }
}
static void custMqDraw(const CEl &e) {   // tresc jest w e.last, przesuniecie w e.mo (-1 = napis miesci sie w polu)
  const AAFont &f = *e.f; const String &v = e.last; int tw = e.tw, w = min((int)e.w, 480), h = f.lh, off = e.mo;
  int x = constrain((int)e.x, 0, 480 - w), y = constrain((int)e.y, 0, 320 - h);
  for (int py = 0; py < h; py++) memcpy(tb + py * w, cBase + (y + py) * 480 + x, w * 2);
  if (off < 0) { CEl t = e; t.x = 0; t.y = 0; t.w = w; custTextAt(tb, w, h, 0, 0, t, v); }
  else { aaDrawE(tb, w, h, (0 - off) * 16, f.asc, f, v, e); if (off > tw + 40 - w) aaDrawE(tb, w, h, (tw + 40 - off) * 16, f.asc, f, v, e); }
  GF(draw16bitRGBBitmap, x, y, tb, w, h);
}
static void custMqStep(uint32_t nm) {   // jedna klatka przewijania (najwyzej co S.mqMs)
  const uint32_t m = custMqMs(); if (nm - cMqLast < m) return;
  if (nm - cMqLast > 500) cMqT0 += nm - cMqLast;   // przerwa (lista stacji, korektor, rysowanie strony): napis rusza dalej z tego samego miejsca
  cMqLast = nm;
  bool all = nm - cMqScan >= 250; if (all) cMqScan = nm;
  for (int i = 0; i < (int)cel.size(); i++) {
    CEl &e = cel[i]; if (!custMqOn(e)) continue;
    bool inv = e.last.length() == 1 && e.last[0] == 1; if (!inv && !all) continue;   // inv: ekran narysowany od nowa
    String v = e.t == 'd' ? custElVal(e, nm) : e.s; if (!inv && v == e.last) continue;
    e.last = v; e.tw = (int16_t)min(aaWidth(*e.f, v), 32000); e.mo = -3;
    if (!inv && i == cMqCur && !cMqRst) { cMqRst = true; cMqT0 = nm; }   // nowy tytul zaczyna sie od poczatku (raz na kolejke, zeby zmienna tresc nie blokowala pozostalych)
  }
  if (cMqCur < 0 || cMqCur >= (int)cel.size() || !custMqLong(cel[cMqCur])) custMqNext(nm);
  int off = cMqCur < 0 || nm - cMqT0 < 1500 ? 0 : (int)((nm - cMqT0 - 1500) / m);
  if (cMqCur >= 0 && off >= cel[cMqCur].tw + 40) { if (cel[cMqCur].fbi >= 0) cFb[cel[cMqCur].fbi].done = true; custMqNext(nm); off = 0; }
  for (int i = 0; i < (int)cel.size(); i++) {
    CEl &e = cel[i]; if (!custMqOn(e)) continue;
    int o = !custMqLong(e) ? -1 : (i == cMqCur ? off : 0);
    if (o != e.mo) { e.mo = (int16_t)o; custMqDraw(e); }
  }
}
// ---- zdjecie przygotowane z wyprzedzeniem (2.99): nastepne zdjecie okna jest rozpakowywane i rysowane do bufora w PSRAM po kawalku (12 wierszy na obieg petli),
// a w chwili zmiany tylko wstawiane - dzieki temu przewijane napisy (wykonawca, tytul, przypomnienie) nie zatrzymuja sie na czas rysowania ----
static uint16_t *pfBuf = nullptr, *pfJb = nullptr; static uint8_t *pfFileBuf = nullptr; static File pfFile;
static int pfEl = -1, pfPid = 0, pfRow = 0, pfW0 = 0, pfH0 = 0, pfSk = 1, pfOv = 0; static uint32_t pfWait = 0; static uint8_t pfPhase = 0; static bool pfIsJpg = false, pfReady = false;
static size_t pfSize = 0, pfOff = 0; static uint32_t pfDraw = 0, pfT = 0;
static void pfDrop() {
  if (pfFile) pfFile.close();
  if (pfFileBuf) { free(pfFileBuf); pfFileBuf = nullptr; }
  if (pfJb) { free(pfJb); pfJb = nullptr; }
  pfEl = -1; pfReady = false; pfRow = 0; pfPhase = 0; pfIsJpg = false; pfSize = 0; pfOff = 0;
}
static void cBox(const CEl &o, int &x0, int &y0, int &x1, int &y1) {   // ostrożny (zawyzony) prostokat elementu
  if (o.t == 'l') { x0 = min(o.x, o.x2) - o.bw - 3; x1 = max(o.x, o.x2) + o.bw + 3; y0 = min(o.y, o.y2) - o.bw - 3; y1 = max(o.y, o.y2) + o.bw + 3; return; }
  int w = o.w, h = o.h; if (w <= 0) w = 480; if (h <= 0) h = 120;
  int m = (o.t == 'r') ? o.bw + 2 : (o.t == 't' ? 40 : max(w, h));
  x0 = o.x - m; y0 = o.y - m; x1 = o.x + w + m; y1 = o.y + h + m;
}
static bool pfLive(const CEl &o) { return o.t == 'd' || o.t == 'e' || o.t == 'b' || o.t == 'p' || ((o.t == 't' || o.t == 'V') && o.st); }   // rysowane na zywo, nie w cBase
static bool pfOver(const CEl &p, const CEl &o) {   // czy nieruchomy element lezy na oknie ze zdjeciem
  int a, b, c, d; const bool rot = fabsf(o.rot) > 0.01f;
  if (!rot && strchr("uOCm", o.t)) { a = o.x; b = o.y; c = o.x + o.w; d = o.y + o.h; }
  else if (!rot && strchr("FGrsAVK", o.t)) { int m = o.bw + (o.t == 'F' ? o.d : 0) + 3; a = o.x - m; b = o.y - m; c = o.x + o.w + m; d = o.y + o.h + m; }
  else cBox(o, a, b, c, d);
  return a < p.x + p.w && c > p.x && b < p.y + p.h && d > p.y;
}
static void custServe() {   // wywolywane z dekodera JPEG (tylko przy rozpakowywaniu z wyprzedzeniem): przewijane napisy, korektor i dzwiek sie nie zatrzymuja
  if (!cBase) return;
  pumpAudio();
  bool anyEq = false;
  for (const CEl &e : cel) { if ((!e.pg || e.pg == cPage) && e.t == 'e') { anyEq = true; break; } }
  if (anyEq) {
    custEqStep();
    for (auto &e : cel) {
      if (e.t != 'e' || (e.pg && e.pg != cPage)) continue;
      String k; for (int i = 0; i < 12; i++) k += (char)('0' + constrain(barLv[i], 0, 9));
      if (k == e.last) continue; e.last = k; custEqDraw(e);
    }
  }
  custMqStep(millis()); custFbStep(millis());
}
// 2.113: nastepne zdjecie okna sklada sie w tle (pfBuf) po kawalku na obieg petli: plik -> JPEG -> zdjecie pasami po 12 wierszy -> elementy lezace na zdjeciu (ramka, napis, ikona).
// Na ekran trafia gotowy prostokat, wiec korektor, przewijane napisy i dzwiek nie czekaja na rysowanie strony.
static void pfFail() {   // zdjecia nie da sie wczytac: nastepne z zestawu, a gdy zadne - sprobujemy po kolejnym okresie
  int i = pfEl; pfDrop(); if (i < 0 || i >= (int)cel.size()) return;
  if (++pfSk >= cel[i].pn) { pfSk = 1; cel[i].pt = millis() | 1; }
}
static void custPfStep() {
  if (!cBase || !fsOk) return;
  if (pfDraw != cDrawN) { pfDrop(); pfDraw = cDrawN; pfSk = 1; pfWait = 0; }
  if (pfReady) return;
  if (pfPhase == 0) {
    uint32_t nm = millis(); if (nm - pfT < 300) return; pfT = nm;
    int bi = -1; int32_t br = 0;   // okno, ktorego kolej wypada najwczesniej
    for (int i = 0; i < (int)cel.size(); i++) {
      CEl &e = cel[i]; if (e.t != 'u' || e.pn < 2 || e.psec == 0 || e.pfv || (e.pg && e.pg != cPage) || e.x2 <= 0 || e.w < 8 || e.h < 8) continue;
      if (!e.pt) e.pt = nm | 1;
      int32_t r = (int32_t)e.psec * 1000 - (int32_t)(nm - e.pt); if (bi < 0 || r < br) { bi = i; br = r; }
    }
    if (bi < 0) return;
    pfEl = bi; pfPid = cel[bi].pids[(cel[bi].pi + pfSk) % cel[bi].pn];
    if (!pfBuf) pfBuf = (uint16_t *)allocBuf(480 * 320 * 2);
    if (!pfBuf) { pfFail(); return; }
    File f = LittleFS.open("/dane/zdjecia/cu_" + String(pfPid) + ".bin", "r"); if (!f) { pfFail(); return; }
    uint16_t hd[2]; bool rd = f.read((uint8_t *)hd, 4) == 4; size_t sz = f.size();
    if (rd && hd[0] == 0xD8FF && sz >= 100 && sz <= 300000) {
      pfFileBuf = (uint8_t *)allocBuf(sz); if (!pfFileBuf) { f.close(); pfFail(); return; }
      memcpy(pfFileBuf, hd, 4); pfFile = f; pfIsJpg = true; pfSize = sz; pfOff = 4; pfPhase = 1; return;
    }
    if (rd && hd[0] >= 2 && hd[1] >= 2 && hd[0] <= 480 && hd[1] <= 320 && sz == 4 + (size_t)hd[0] * hd[1] * 2) {
      pfJb = (uint16_t *)allocBuf(sz - 4); if (!pfJb) { f.close(); pfFail(); return; }
      pfFile = f; pfW0 = hd[0]; pfH0 = hd[1]; pfIsJpg = false; pfSize = sz - 4; pfOff = 0; pfPhase = 1; return;
    }
    f.close(); pfFail(); return;
  }
  if (pfEl < 0 || pfEl >= (int)cel.size() || cel[pfEl].t != 'u') { pfDrop(); return; }
  const CEl &e = cel[pfEl];
  const int x0 = max(0, (int)e.x), x1 = min(480, e.x + e.w), y0 = max(0, (int)e.y), y1 = min(320, e.y + e.h);
  if (x1 <= x0 || y1 <= y0) { pfFail(); return; }
  if (pfPhase == 1) {   // plik po 4 KB, potem rozpakowanie JPEG (w trakcie ida napisy, korektor i dzwiek)
    uint8_t *dstB = pfIsJpg ? pfFileBuf : (uint8_t *)pfJb;
    size_t chunk = min((size_t)4096, pfSize - pfOff);
    if (chunk > 0) { pumpAudio(); size_t got = pfFile.read(dstB + pfOff, chunk); if (got == 0) { pfFail(); return; } pfOff += got; }
    if (pfOff < pfSize) return;
    pfFile.close();
    if (pfIsJpg) {
      jpgServe = true; uint16_t *jb = custJpgMem(pfFileBuf, pfSize, pfW0, pfH0); jpgServe = false;
      free(pfFileBuf); pfFileBuf = nullptr; if (!jb) { pfFail(); return; } pfJb = jb;
    }
    pfRow = 0; pfPhase = 2; return;
  }
  if (pfPhase == 2) {   // zdjecie: pas 12 wierszy
    int h = constrain((int)e.h, 4, 320), to = min(pfRow + 12, h);
    if (e.r > 0 || e.al > 0) {
      const uint16_t *un = undGet(pfEl); int cw = x1 - x0;
      for (int y = max(y0, e.y + pfRow); y < min(y1, e.y + to); y++) memcpy(pfBuf + (size_t)y * 480 + x0, un ? un + (size_t)(y - y0) * cw : cBase + (size_t)y * 480 + x0, (size_t)cw * 2);
    }
    custPicDraw(pfBuf, e, pfPid, pfJb, pfW0, pfH0, pfRow, to);
    pfRow = to; if (pfRow >= h) { free(pfJb); pfJb = nullptr; pfPhase = 3; pfOv = pfEl + 1; pfRow = y0; }
    return;
  }
  // faza 3: to, co lezy na zdjeciu, w tej samej kolejnosci co na stronie; duze elementy pasami po 12 wierszy
  while (pfOv < (int)cel.size()) { const CEl &o = cel[pfOv]; if ((o.pg && o.pg != cPage) || pfLive(o) || o.t == 'Z' || o.t == 'w' || !pfOver(e, o)) { pfOv++; pfRow = y0; } else break; }
  if (pfOv >= (int)cel.size()) { pfReady = true; pfPhase = 0; pfWait = 0; return; }
  const CEl &o = cel[pfOv]; const bool str = strchr("FGArm", o.t) != nullptr;
  uint16_t *sv = cBase; cBase = pfBuf; cFillA = 1.0f - cTrP[cPage < 10 ? cPage : 1] / 100.0f;
  if (str) { cvY0 = pfRow; cvY1 = min(pfRow + 11, y1 - 1); }
  custElDraw(o);
  cvY0 = 0; cvY1 = 319; cFillA = 1.0f; cBase = sv;
  pfRow += 12; if (!str || pfRow >= y1) { pfOv++; pfRow = y0; }
}
static void custPfSwap(int i) {   // gotowy prostokat: bufor -> cBase -> ekran paskami; miedzy paskami ida dzwiek, korektor i napisy
  CEl &e = cel[i]; const int x0 = max(0, (int)e.x), x1 = min(480, e.x + e.w), y0 = max(0, (int)e.y), y1 = min(320, e.y + e.h), cw = x1 - x0;
  for (int y = y0; y < y1; y++) memcpy(cBase + (size_t)y * 480 + x0, pfBuf + (size_t)y * 480 + x0, (size_t)cw * 2);
  for (int k = 0; k < e.pn; k++) if (e.pids[k] == pfPid) e.pi = (uint8_t)k;
  const int sh = constrain(7680 / max(1, cw), 8, 40);   // pasek ok. 5 ms na magistrali ekranu
  for (int y = y0; y < y1; y += sh) {
    int ch = min(sh, y1 - y);
    for (int j = 0; j < ch; j++) memcpy(tb + (size_t)j * cw, pfBuf + (size_t)(y + j) * 480 + x0, (size_t)cw * 2);
    GF(draw16bitRGBBitmap, x0, y, tb, cw, ch);
    custServe();
  }
  for (int j = 0; j < (int)cel.size(); j++) { CEl &o = cel[j]; if (j == i || (o.pg && o.pg != cPage)) continue; int a, b, c, d; cBox(o, a, b, c, d); if (a < x1 && c > x0 && b < y1 && d > y0) o.last = "\x01"; }   // dane na zywo w tym miejscu rysuja sie od nowa
  e.pt = millis() | 1; cT0 = 0; pfReady = false; pfEl = -1; pfPhase = 0; pfSk = 1; pfWait = 0;
}
static void custTick() {
  songTick(millis());
  if (cRedraw) { cRedraw = false; custDraw(true); return; }
  if (cBase) {   // zmiana stacji lub okladki = nowe logo na stronie
    static uint32_t lgSeen = 0; uint32_t lgNow = logoVer * 2 + (logoOk ? 1 : 0) + coverVer * 7919u + (coverOk ? 3 : 0);
    if (lgNow != lgSeen) for (const CEl &e : cel) if ((e.t == 'O' || e.t == 'C') && (!e.pg || e.pg == cPage)) { lgSeen = lgNow; custDraw(false); return; }
  }
  if (!cBase) return;
  custPfStep();
  if (pfReady && pfEl >= 0 && pfEl < (int)cel.size()) {   // nastepne zdjecie czeka gotowe: po uplywie czasu i w chwili postoju przewijanych napisow (najdluzej 30 s)
    uint32_t nm = millis(); CEl &p = cel[pfEl];
    if ((int32_t)(nm - p.pt) >= (int32_t)p.psec * 1000) { if (!pfWait) pfWait = nm | 1; if (custMqPause(nm) || (int32_t)(nm - pfWait) > 30000) custPfSwap(pfEl); }
  }
  custMqStep(millis()); custFbStep(millis());
  bool anyEq = false, anyPh = false;
  for (const CEl &e : cel) { if (e.pg && e.pg != cPage) continue; if (e.t == 'e') anyEq = true; else if (e.t == 'p') anyPh = true; }
  if (anyEq) {
    custEqStep();
    for (auto &e : cel) {
      if (e.t != 'e' || (e.pg && e.pg != cPage)) continue;
      String k; for (int i = 0; i < 12; i++) k += (char)('0' + constrain(barLv[i], 0, 9));
      if (k == e.last) continue; e.last = k; custEqDraw(e);
    }
  }
  uint32_t n = millis(); if (n - cT0 < 200) return; cT0 = n;
  if (anyPh && !phLoading && phIds.size() > 1 && S.phSec > 0 && millis() - phAt >= (uint32_t)S.phSec * 1000UL) phNext();
  if (anyPh) phStep();
  for (auto &e : cel) {
    if (e.pg && e.pg != cPage) continue;
    if (e.t == 'p') { String pk = String(phCurId) + (phOk ? "1" : "0"); if (pk == e.last) continue; e.last = pk; if (e.alt) e.flip = !e.flip; custPhotoDraw(e); continue; }
    if (e.t == 'b') { int bv = custNum(e.d); String bk = String(bv); if (bk == e.last) continue; e.last = bk; custBarDraw(e, bv); continue; }
    if (e.t == 'w') { if (!wx.ok) continue; String wk = String(wx.code) + (wx.day ? "d" : "n"); if (wk == e.last) continue; e.last = wk; { uint16_t wbg = cBg; const bool wsolid = e.alt && e.hb; if (wsolid) wbg = e.cb; else if (cBase && e.x >= 0 && e.y >= 0 && e.x < 478 && e.y < 318) wbg = cBase[(size_t)(e.y + 2) * 480 + (e.x + 2)]; wxBase = wsolid ? nullptr : cBase; drawWxIcon(e.x, e.y, wx.code, wx.day, wbg, e.w); wxBase = nullptr; } continue; }
    if (e.t == 'V' && e.st) { String vk = String((int)((millis() / 200) % 18)); if (vk == e.last) continue; e.last = vk; custVinylSpin(e, ((millis() / 200) % 18) * 20.0f); continue; }
    if (((e.t == 't' || e.t == 'd') && e.st) || custFbLit(e)) continue;
    if (e.t == 'Z') { struct tm ti; if (!getLocalTime(&ti, 0)) continue; char zb[12]; snprintf(zb, sizeof(zb), "%02d%02d%02d", ti.tm_hour, ti.tm_min, e.al ? ti.tm_sec : 0); String zz = zb; if (zz == e.last) continue; e.last = zz; custSegDraw(e, ti); continue; }
    if (e.t == 'K') { struct tm ti; if (!getLocalTime(&ti, 0)) continue; char kb[12]; snprintf(kb, sizeof(kb), "%02d%02d%02d", ti.tm_hour, ti.tm_min, e.al ? ti.tm_sec : 0); String kk = kb; if (kk == e.last) continue; e.last = kk; custClockHands(e, ti); continue; }
    if (e.t != 'd') continue;
    String v = custElVal(e, n); if (v == e.last) continue;
    e.last = v; custDataDraw(e, v);
  }
}

static void mainStaticState() {
  const Theme &t = thMain;
  listOn = false;
  if (custOn()) { photoBg = cPhoto; underOn = false; custReset(); return; }
  topBg = bgAt(240, 36);
  photoBg = true; underOn = true;
  mArt = {"", 326 + EX(E_ARTIST, 4), 130 + EY(E_ARTIST, 4), EH(E_ARTIST) ? 0 : 140, &ef(E_ARTIST, F22B), K(C_ARTIST), t.panel, 0, false, 0, 0, 0};
  mTit = {"", 326 + EX(E_TITLE, 4), 155 + EY(E_TITLE, 4), EH(E_TITLE) ? 0 : 140, &ef(E_TITLE, F18B), K(C_TITLE), t.panel, 0, false, 0, 0, 0};
  mSt = {"", 297 + EX(E_STATION, 7), 295 + EY(E_STATION, 7), EH(E_STATION) ? 0 : 165, &ef(E_STATION, F16B), K(C_STATION), t.panel, 0, false, 0, 0, 0, 1};
  mArt.stepMs = mTit.stepMs = mSt.stepMs = 45; mArt.cont = mTit.cont = mSt.cont = true;
  mSb.sc = false;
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
  panOp = 1.0f - S.panTr / 100.0f;
  for (int i = 0; i < 6; i++) { int tr = S.pnT[i] >= 0 ? S.pnT[i] : S.panTr; PNO[i] = S.pnF[i] ? 1.0f - tr / 100.0f : 0.0f; PNB[i] = S.pnB[i] ? 1.0f : 0.0f; }
  drawBackground();
  if (!EH(E_SEPH)) { int sy = constrain(61 + (int)LE[E_SEPH][1], 1, 318); sepLine(sy, GX(0), K(C_SEP)); }   // linia pod gornym paskiem (mozna ukryc / przesunac w gore-dol)
  uint16_t sepD = rgbScale(CUSR[C_SEP], 0.55f);
  if (!EH(E_SEPV1)) GF(drawFastVLine, 126 + EX(E_SEPV1, 1), 26 + EY(E_SEPV1, 1), 26, sepD);
  if (!EH(E_SEPV2)) GF(drawFastVLine, 354 + EX(E_SEPV2, 2), 22 + EY(E_SEPV2, 2), 30, sepD);
  glowBox(139 + GX(0), 6 + GY(0), 202, 64, 12, K(C_PANEL), K(C_FCLOCK), K(C_FCLOCK), 0);
  glowBox(PL_X, PL_Y, PNL_W, PNL_H, 10, K(C_PANEL), K(C_FWX), K(C_FWX), 1);
  glowBox(PR_X, PR_Y, PNL_W, PNL_H, 10, K(C_PANEL), K(C_FNOW), K(C_FNOW), 2);
  glowBox(6 + GX(5), 265 + GY(5), 189, 47, 10, K(C_PANEL), K(C_FBL), K(C_FBL), 3);
  glowBox(205 + GX(6), 242 + GY(6), 70, 62, 10, K(C_PANEL), K(C_FPILL), K(C_FPILL), 4);
  glowBox(285 + GX(7), 265 + GY(7), 189, 47, 10, K(C_PANEL), K(C_FBR), K(C_FBR), 5);
  // lewy panel
  if (!EH(E_PIN)) { iconBegin(14, 18, t.panel); icoPin(0, 0, K(C_ICON), t.panel); iconEnd(20 + EX(E_PIN, 3), 88 + EY(E_PIN, 3)); }
  if (!EH(E_DIV)) GF(drawFastHLine, 16 + EX(E_DIV, 3), 201 + EY(E_DIV, 3), 138, sepD);
  if (!EH(E_HUMICO)) { iconBegin(12, 16, t.panel); icoDrop(0, 0, K(C_DROP)); iconEnd(18 + EX(E_HUMICO, 3), 210 + EY(E_HUMICO, 3)); }
  if (!EH(E_WINDICO)) { iconBegin(18, 14, t.panel); icoWind(0, 0, K(C_WINDI)); iconEnd(16 + EX(E_WINDICO, 3), 232 + EY(E_WINDICO, 3)); }
  // prawy panel
  if (!EH(E_NOWLBL)) aaText(326 + EX(E_NOWLBL, 4), 100 + EY(E_NOWLBL, 4), ef(E_NOWLBL, F12B), "Teraz gra:", K(C_NOWLBL), t.panel, 90);
  if (!EH(E_NOTEICO)) { iconBegin(16, 20, t.panel); icoNote(0, 0, K(C_NOTE)); iconEnd(450 + EX(E_NOTEICO, 4), 83 + EY(E_NOTEICO, 4)); }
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
  if (custOn()) {   // wlasny ekran: pokazujemy biezaca strone (mainCv moze pamietac poprzednia, sprzed zmiany strony gałką)
    if (!cBase || cLoadPg != cPage || cRedraw) { cRedraw = false; drawMainStatic(); return; }
    listOn = false; photoBg = cPhoto; underOn = false; custBlit(false);
    for (auto &e : cel) if (e.t != 'u') e.last = "\x01";   // dane na zywo od nowa; zdjecia zostaja, jesli sie w tym czasie nie zmienily
    cT0 = 0; return;
  }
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
    icyDirty = false; String s = icyFix(String(icyBuf)); s.trim();
    String nm = playingSt >= 0 ? stations[playingSt].name : "";
    int p = s.indexOf(" - ");
    if (p > 0) { artist = s.substring(0, p); titleTxt = s.substring(p + 3); } else { artist = ""; titleTxt = s; }   // nazwa stacji jest na dole
    covPub(); dirtyNow = true;
  }
  { static bool lastRun = false; static int lastSt = -2; bool r = audio.isRunning();
    if (r != lastRun || playingSt != lastSt) { lastRun = r; lastSt = playingSt; dirtyNow = true; } }
  if (custOn()) { dirtyNow = dirtyLogo = dirtyBottom = dirtyVol = dirtyWx = false; custTick(); return; }   // wlasny ekran z projektanta
  if (dirtyNow) { dirtyNow = false; layoutNow(); }
  phTick();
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
  { static Mq *mqs[4] = {&mArt, &mTit, &mSt, &mSb}; mqTurn(mqs, 4); }
  fbMainStep(n);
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
      GF(fillRect, 0, 0, SCR_W, 34, 0x0000);   // komunikat na samej gorze, zeby nie zaslanial napisu na dole logo
      aaText(0, 22, F12R, line, t.text, 0x0000, SCR_W, 1);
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
  if (!EH(E_SEPH)) { int sy = constrain(61 + (int)LE[E_SEPH][1], 1, 318); sepLine(sy, GX(0), K(C_SEP)); }   // linia pod gornym paskiem (mozna ukryc / przesunac w gore-dol)
  uint16_t sepD = rgbScale(CUSR[C_SEP], 0.55f);
  if (!EH(E_SEPV1)) GF(drawFastVLine, 126 + EX(E_SEPV1, 1), 26 + EY(E_SEPV1, 1), 26, sepD);
  if (!EH(E_SEPV2)) GF(drawFastVLine, 354 + EX(E_SEPV2, 2), 22 + EY(E_SEPV2, 2), 30, sepD);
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
  { String fa = String((int)lroundf(d.fmax)) + "°", fc2 = String((int)lroundf(d.fmin)) + "°"; const String sl = " / ";
    int w1 = aaWidth(F16B, fa), w2 = aaWidth(F16B, sl);
    aaText(AX, 146 + 11, F11R, String("Odczuwalna maks. / min."), t.muted, t.panel, 124);
    aaText(AX, 146 + 30, F16B, fa, K(C_MAX), t.panel, w1 + 2);
    aaText(AX + w1, 146 + 30, F16B, sl, t.muted, t.panel, w2 + 2);
    aaText(AX + w1 + w2, 146 + 30, F16B, fc2, K(C_MIN), t.panel, 60); }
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
