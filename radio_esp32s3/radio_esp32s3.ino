/*
  DARKNEON V2  by Haczek   -   radio internetowe ESP32-S3 + ILI9488 480x320 + PCM5102 + 2 enkodery
  (c) 2026 Haczek. Wszelkie prawa zastrzezone (patrz LICENSE.txt). To nie jest "ESP radio" - to wlasny projekt DarkNeon V2.
  --------------------------------------------------------------------
  Pliki w folderze szkicu: radio_esp32s3.ino, ui.h (grafika), web.h (panel WWW), fonts.h (czcionki), audiohook.h, StartLogo.h (logo).
  Biblioteki (Menedżer bibliotek):
    - GFX Library for Arduino (moononournation)
    - ESP32-audioI2S (schreibfaul1)                [wersja 3.x; dla 2.x ustaw AUDIO_NEEDS_LOOP 1]
    - ArduinoJson 7.x
  Plytka: ESP32S3 Dev Module, PSRAM: OPI lub QSPI (zgodnie z modulem), Partition Scheme: Custom (plik partitions.csv ze szkicu: dwa programy po 5 MB dla aktualizacji OTA) (musi miec partycje SPIFFS - tam zapisuja sie stacje i ustawienia),
          core arduino-esp32 3.x.
  Pierwsze uruchomienie: urzadzenie utworzy siec "RadioSetup" -> wejdz na 192.168.4.1 i wpisz dane Wi-Fi.
  Potem panel WWW: http://radio.local lub adres IP widoczny na ekranie startowym.

  Sterowanie:
    Enkoder 1: obrot = glosnosc, klik = MUTE, przytrzymanie = pogoda na 7 dni (na tym ekranie pokretlo wybiera dzien i pokazuje szczegoly, klik = wstecz, po 10 s bez ruchu powrot do radia)
    Enkoder 2: obrot = stacja, klik = korektor (basy/srednie/soprany), dlugi klik = ekran Ustawienia (informacje o radiu i adres strony WWW)
    W korektorze: obrot = wybor pasma, klik = edycja/zatwierdzenie wartosci, dlugi klik lub 8 s bezczynnosci = powrot
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Update.h>
#include "esp_sntp.h"
#define FW_VERSION "2.20"                       // numer wersji programu (porownywany z tagiem Release na GitHubie, np. v2.21)
#define GH_REPO_DEFAULT "haczek14/DarkNeon-Radio"   // domyslne repozytorium z aktualizacjami (zmienisz w panelu: System > Aktualizacja)
#include <LittleFS.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <vector>
#include <time.h>
#include <Arduino_GFX_Library.h>
#include "Audio.h"

// ===================== PINY =====================
// --- Piny wyswietlacza ILI9488 (magistrala SPI) ---
#define TFT_SCK 12
#define TFT_MOSI 11
#define TFT_MISO GFX_NOT_DEFINED
#define TFT_DC 9
#define TFT_CS 10
#define TFT_RST -1
#define TFT_SPI_HZ 40000000
#define BRIGHTNESS_PIN 14

// --- Piny przetwornika DAC I2S ---
#define I2S_BCLK 5
#define I2S_LRC 6
#define I2S_DOUT 4

// --- Enkoder 1: glosnosc (zamien 41 i 40 jesli kreci odwrotnie) ---
#define ENC_BTNL 41
#define ENC_BTNR 40
#define ENC_BTNB 39
// --- Enkoder 2: stacje i korektor (zamien 47 i 48 jesli kreci odwrotnie) ---
#define ENC2_BTNL 47
#define ENC2_BTNR 48
#define ENC2_BTNB 21

// ===================== USTAWIENIA OGOLNE =====================
#define SCR_W 480
#define SCR_H 320
#define LOGO_SZ 84
#define LOGO_BYTES (LOGO_SZ * LOGO_SZ * 2)
#define ENC_STEPS 4          // impulsy na jedno "klikniecie" enkodera (4 lub 2, zalezy od modelu)
#define LONG_MS 700
#define EQ_MIN -12
#define EQ_MAX 6
#define AUDIO_NEEDS_LOOP 1   // 1 = biblioteka wymaga ciaglego audio.loop() (potwierdzone testem na tej plytce)

// ===== LOGO NA CALY EKRAN STARTOWY (480x320, RGB565) =====
// Plik StartLogo.h (obok tego szkicu) zawiera Twoje logo oraz START_LOGO_MS = minimalny czas wyswietlania w milisekundach.
// Aby zmienic logo, podmien tylko ten plik. Aby wrocic do prostego ekranu startowego, usun linie ponizej.
#include "StartLogo.h"


// ===================== TYPY (musza byc przed funkcjami, inaczej IDE generuje bledne prototypy) =====================
struct Enc { uint8_t a, b; volatile uint8_t st; volatile int32_t pos; int32_t last; };
enum BtnEv { BTN_NONE, BTN_SHORT, BTN_LONG };

// ===================== WYSWIETLACZ I AUDIO =====================
Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, TFT_SCK, TFT_MOSI, TFT_MISO, FSPI);
Arduino_GFX *gfx = new Arduino_ILI9488_18bit(bus, TFT_RST, 1 /*obrot: 480x320*/, false);
Audio audio;
WebServer web(80);

static inline uint16_t rgb(uint32_t h) {
  return ((h >> 8) & 0xF800) | ((h >> 5) & 0x07E0) | ((h >> 3) & 0x001F);
}
static uint16_t rgbScale(uint32_t h, float f) {
  uint8_t r = ((h >> 16) & 255) * f, g = ((h >> 8) & 255) * f, b = (h & 255) * f;
  return rgb((r << 16) | (g << 8) | b);
}

// ===================== MOTYWY (osobne kolory dla kazdego ekranu) =====================
struct Theme { uint16_t bg, panel, border, text, muted, a, b, track; };
Theme thMain, thEq, thStart;

// ===================== PAMIEC TRWALA =====================
// Dane zapisuja sie w pliku LittleFS ORAZ w kopii w pamieci NVS, wiec nie znikaja nawet,
// gdy partycja plikow nie dziala (wtedy tylko logo stacji sa niedostepne).
bool fsOk = false;
String nvLoad(const char *key) {
  Preferences p; String s;
  if (!p.begin("radio", true)) return s;
  size_t n = p.getBytesLength(key);
  if (n > 0 && n < 16000) { char *b = (char *)malloc(n + 1); if (b) { p.getBytes(key, b, n); b[n] = 0; s = b; free(b); } }
  p.end(); return s;
}
bool nvSave(const char *key, const String &v) {
  Preferences p;
  if (!p.begin("radio", false)) return false;
  bool ok = p.putBytes(key, v.c_str(), v.length()) == v.length();
  p.end(); return ok;
}
String storeLoad(const char *key) {
  String s;
  if (fsOk) { File f = LittleFS.open(String("/") + key + ".json", "r"); if (f) { s = f.readString(); f.close(); } }
  if (!s.length()) s = nvLoad(key);
  return s;
}
bool storeSave(const char *key, const String &v) {
  bool ok = false;
  if (fsOk) {
    File f = LittleFS.open(String("/") + key + ".json", "w");
    if (f) { ok = f.print(v) == v.length(); f.close(); }
  }
  if (nvSave(key, v)) ok = true;
  Serial.printf("zapis '%s' (%u B): %s (LittleFS=%d)\n", key, (unsigned)v.length(), ok ? "OK" : "BLAD", fsOk);
  return ok;
}

// ===================== KOLORY ELEMENTOW (kazdy ustawiany osobno ze strony WWW) =====================
enum ColSlot { C_FRAME, C_PANEL, C_FCLOCK, C_FWX, C_FNOW, C_FBL, C_FPILL, C_FBR, C_SEP, C_WIFI, C_DBM, C_VOL, C_VOLTXT, C_CLOCK, C_DATE, C_DAYNUM, C_MONTH, C_YEAR, C_CITY, C_TEMP, C_DESC, C_MIN, C_MAX, C_INFO, C_ICON, C_DROP, C_WINDI, C_NOWLBL, C_NOTE, C_ARTIST, C_TITLE, C_BUF, C_PTIME, C_SPEC1, C_SPEC2, C_PROG, C_LIVE, C_KBPS, C_STAR, C_COUNTER, C_STATION, C_RINGA1, C_RINGA2, C_RINGB1, C_RINGB2, C_DISC, C_EQ, C_RAIN, C_BITRATE, C_LFR, C_LTXT, C_LNUM, C_LSEL, C_LSELBG, C_LSELFR, C_LLIVE, C_COUNT };
const char *CKEY[] = {"frame", "panel", "fclock", "fwx", "fnow", "fbl", "fpill", "fbr", "sep", "wifi", "dbm", "vol", "voltxt", "clock", "date", "daynum", "month", "year", "city", "temp", "desc", "min", "max", "info", "icon", "drop", "windi", "nowlbl", "note", "artist", "title", "buf", "ptime", "spec1", "spec2", "prog", "live", "kbps", "star", "counter", "station", "ringa1", "ringa2", "ringb1", "ringb2", "disc", "eq", "rain", "bitrate", "lfr", "ltxt", "lnum", "lsel", "lselbg", "lselfr", "llive"};
const char *CNAME[] = {"Ekran Ustawienia – obramówka i adres", "Tło wszystkich paneli", "Obramówka – zegar (góra)", "Obramówka – pogoda", "Obramówka – Teraz gra", "Obramówka – lewy dolny (ulubione)", "Obramówka – NA ŻYWO", "Obramówka – prawy dolny (nazwa stacji)", "Kreski rozdzielające (góra i pogoda)", "Wi-Fi (ikona)", "Wi-Fi (napis dBm)", "Głośność (ikona i pasek)", "Głośność (liczba)", "Zegar", "Data – dzień tygodnia (pon–pt; sobota niebieska, niedziela czerwona)", "Data – numer dnia", "Data – miesiąc", "Data – rok", "Nazwa miasta", "Temperatura aktualna", "Opis pogody", "Temperatura minimalna", "Temperatura maksymalna", "Wilgotność i wiatr", "Ikona lokalizacji (pinezka)", "Ikona wilgotności (kropla)", "Ikona wiatru (smuga)", "Napis „Teraz gra”", "Nutka", "Wykonawca", "Tytuł utworu", "Napis „Bufor”", "Czas odtwarzania", "Spektrum – dół", "Spektrum – góra", "Pasek bufora", "NA ŻYWO (napis i antena)", "Format strumienia (MP3, AAC…)", "Gwiazdka", "Licznik stacji (np. 5/12)", "Nazwa stacji", "Płyta – łuk lewy (góra)", "Płyta – łuk lewy (dół)", "Płyta – łuk prawy (góra)", "Płyta – łuk prawy (dół)", "Płyta – kolor winylu", "Korektor – kolor główny", "Prognoza 7 dni – szansa opadów", "Bitrate (np. 128k)", "Lista stacji – obramówka i nazwa kolekcji", "Lista stacji – nazwy", "Lista stacji – numery", "Lista stacji – zaznaczona stacja (napis)", "Lista stacji – zaznaczona stacja (tło)", "Lista stacji – zaznaczona stacja (ramka)", "Lista stacji – LIVE i strzałka"};
const uint32_t CDEF[] = {0x19b8ff, 0x06101e, 0xff7b00, 0xff7b00, 0xff7b00, 0xff7b00, 0xff7b00, 0xff7b00, 0xff7b00, 0x4dff00, 0x73ff00, 0x4dff00, 0x36fa00, 0xf2f5fb, 0xf2f5fb, 0xf2f5fb, 0xf2f5fb, 0xf2f5fb, 0xff6400, 0xfff700, 0xfff700, 0x2495ff, 0xff3333, 0xf2f2f2, 0xff1a1a, 0x0055ff, 0x00ff2a, 0xffffff, 0xffea00, 0xf97f1a, 0xffffff, 0x00fffb, 0x00fffb, 0xb62eff, 0xff7b00, 0xff7b00, 0xada4a9, 0x00ff2a, 0xfbff00, 0xff7b00, 0xfb924b, 0x0008ff, 0x36fa00, 0xff7b00, 0xc800ff, 0x333348, 0xff7b00, 0x4da6ff, 0x00ff2a, 0x19b8ff, 0x9fb0cc, 0x9fb0cc, 0xf2f5fb, 0x073749, 0x19b8ff, 0x19b8ff};
static_assert(sizeof(CKEY) / sizeof(CKEY[0]) == C_COUNT, "CKEY");
static_assert(sizeof(CNAME) / sizeof(CNAME[0]) == C_COUNT, "CNAME");
static_assert(sizeof(CDEF) / sizeof(CDEF[0]) == C_COUNT, "CDEF");
uint32_t CUSR[C_COUNT];   // kolory wybrane przez uzytkownika (RGB 24-bit)
uint16_t CC[C_COUNT];     // to samo w RGB565 (do rysowania)
static inline uint16_t K(int i) { return CC[i]; }

// ===================== USTAWIENIA UZYTKOWNIKA =====================
struct Settings {
  String city = "Warszawa";
  double lat = 999, lon = 999;
  String tz = "CET-1CEST,M3.5.0,M10.5.0/3";
  int bright = 200;
  int vol = 40;            // 0..100 %
  int eq[3] = {0, 0, 0};   // basy, srednie, soprany (dB)
  int col = 0;
  int stId = -1;
  bool useCoords = false;  // lokalizacja pogody z wpisanych wspolrzednych
  bool dst = true;         // automatyczna zmiana czasu letni/zimowy
  bool autoLoc = true;     // przy pierwszym uruchomieniu wykryj miasto i strefe czasowa z internetu
  String wxLabel = "";     // wlasna nazwa miasta na ekranie (puste = nazwa miasta do pogody)
  bool wxManual = false;   // pogoda wpisana recznie
  bool stList = true;      // lista stacji z zaznaczeniem przy kreceniu galka stacji
  bool flip = false;       // ekran obrocony o 180 stopni (wyswietlacz zamontowany do gory nogami)
  float mT = 7, mMin = 5, mMax = 9, mWind = 12;
  int mHum = 87, mCloud = 78, mCode = 3; bool mDay = true;
} S;
bool settingsDirty = false;
uint32_t settingsAt = 0;

void buildThemes() {
  for (int i = 0; i < C_COUNT; i++) CC[i] = rgb(CUSR[i]);
  uint32_t f = CUSR[C_FRAME], e = CUSR[C_EQ], st = 0x19b8ff;   // ekran startowy bez logo: staly kolor
  thMain = {rgb(0x03060f), CC[C_PANEL], rgbScale(f, 0.55), rgb(0xf2f5fb), rgb(0x9fb0cc), CC[C_FRAME], CC[C_MAX], rgb(0x10243d)};
  thEq = {rgb(0x03060f), CC[C_PANEL], rgbScale(e, 0.5), rgb(0xf2f5fb), rgb(0x9fb0cc), rgb(e), rgb(e), rgb(0x10243d)};
  thStart = {rgb(0x000000), CC[C_PANEL], rgbScale(st, 0.5), rgb(0xf2f5fb), rgb(0x9fb0cc), rgb(st), rgb(st), rgb(0x10243d)};
}

bool saveSettings() {
  JsonDocument d;
  d["city"] = S.city; d["lat"] = S.lat; d["lon"] = S.lon; d["tz"] = S.tz; d["bright"] = S.bright; d["vol"] = S.vol;
  d["eq0"] = S.eq[0]; d["eq1"] = S.eq[1]; d["eq2"] = S.eq[2]; d["col"] = S.col; d["st"] = S.stId;
  d["autoLoc"] = S.autoLoc; d["useCoords"] = S.useCoords; d["dst"] = S.dst; d["wxLabel"] = S.wxLabel; d["wxManual"] = S.wxManual; d["stList"] = S.stList; d["flip"] = S.flip;
  d["mT"] = S.mT; d["mMin"] = S.mMin; d["mMax"] = S.mMax; d["mWind"] = S.mWind; d["mHum"] = S.mHum; d["mCloud"] = S.mCloud; d["mCode"] = S.mCode; d["mDay"] = S.mDay;
  JsonObject co = d["colors"].to<JsonObject>();
  char b[8];
  for (int i = 0; i < C_COUNT; i++) { snprintf(b, 8, "%06x", (unsigned)CUSR[i]); co[CKEY[i]] = b; }
  String out; serializeJson(d, out);
  settingsDirty = false;
  return storeSave("settings", out);
}
void loadSettings() {
  for (int i = 0; i < C_COUNT; i++) CUSR[i] = CDEF[i];
  String txt = storeLoad("settings");
  if (!txt.length()) return;
  JsonDocument d;
  if (deserializeJson(d, txt) != DeserializationError::Ok) return;
  S.city = d["city"] | S.city; S.lat = d["lat"] | 999.0; S.lon = d["lon"] | 999.0; S.tz = d["tz"] | S.tz;
  S.bright = d["bright"] | S.bright; S.vol = d["vol"] | S.vol;
  S.eq[0] = d["eq0"] | 0; S.eq[1] = d["eq1"] | 0; S.eq[2] = d["eq2"] | 0;
  S.col = d["col"] | 0; S.stId = d["st"] | -1;
  S.autoLoc = d["autoLoc"] | S.autoLoc; S.useCoords = d["useCoords"] | S.useCoords; S.dst = d["dst"] | S.dst; S.wxLabel = d["wxLabel"] | S.wxLabel; S.wxManual = d["wxManual"] | S.wxManual; S.stList = d["stList"] | S.stList; S.flip = d["flip"] | S.flip;
  S.mT = d["mT"] | S.mT; S.mMin = d["mMin"] | S.mMin; S.mMax = d["mMax"] | S.mMax; S.mWind = d["mWind"] | S.mWind;
  S.mHum = d["mHum"] | S.mHum; S.mCloud = d["mCloud"] | S.mCloud; S.mCode = d["mCode"] | S.mCode; S.mDay = d["mDay"] | S.mDay;
  JsonObject co = d["colors"];
  if (!co.isNull()) {
    for (int i = 0; i < C_COUNT; i++) { const char *v = co[CKEY[i]]; if (v) CUSR[i] = strtoul(v, nullptr, 16); }
    // starsze zapisy: nowe, osobne kolory dziedzicza po dawnych wspolnych
    const int FR[] = {C_FCLOCK, C_FWX, C_FNOW, C_FBL, C_FPILL, C_FBR, C_SEP};
    for (int i : FR) if (!co[CKEY[i]].is<const char *>()) CUSR[i] = CUSR[C_FRAME];
    const char *l3 = co["line3"];   // dawny wspolny kolor napisow Kolekcja / Bufor / czas
    if (l3 && !co[CKEY[C_BUF]].is<const char *>()) CUSR[C_BUF] = strtoul(l3, nullptr, 16);
    if (l3 && !co[CKEY[C_PTIME]].is<const char *>()) CUSR[C_PTIME] = strtoul(l3, nullptr, 16);
    const int DT[] = {C_DAYNUM, C_MONTH, C_YEAR};
    for (int i : DT) if (!co[CKEY[i]].is<const char *>()) CUSR[i] = CUSR[C_DATE];
    if (!co[CKEY[C_DROP]].is<const char *>()) CUSR[C_DROP] = CUSR[C_ICON];
    if (!co[CKEY[C_WINDI]].is<const char *>()) CUSR[C_WINDI] = CUSR[C_ICON];
    if (!co[CKEY[C_NOTE]].is<const char *>()) CUSR[C_NOTE] = CUSR[C_ICON];
    if (!co[CKEY[C_COUNTER]].is<const char *>()) CUSR[C_COUNTER] = CUSR[C_STATION];
  }
}
// strefa czasowa: z automatyczna zmiana czasu (pelny zapis POSIX) albo tylko czas standardowy
String effTz() {
  if (S.dst) return S.tz;
  int i = 0, n = S.tz.length();
  while (i < n && isalpha((uint8_t)S.tz[i])) i++;
  while (i < n && (S.tz[i] == '+' || S.tz[i] == '-' || S.tz[i] == ':' || isdigit((uint8_t)S.tz[i]))) i++;
  return S.tz.substring(0, i);
}
void applyTz() { configTzTime(effTz().c_str(), "pool.ntp.org", "time.nist.gov"); }
void markSettings() { settingsDirty = true; settingsAt = millis(); }

// ===================== STACJE =====================
struct Station { int id; String name, url, col; };
std::vector<Station> stations;
std::vector<String> cols;
int curCol = 0, curIdx = 0, playingSt = -1, pendingSt = -1;
uint32_t pendingAt = 0, startedAt = 0;

const char *DEFAULT_STATIONS =
  "[{\"id\":1,\"name\":\"SomaFM Groove Salad\",\"url\":\"http://ice1.somafm.com/groovesalad-128-mp3\",\"col\":\"Swiat\"},"
  "{\"id\":2,\"name\":\"Radio Paradise\",\"url\":\"http://stream.radioparadise.com/mp3-128\",\"col\":\"Swiat\"}]";

void parseStations(const String &txt) {
  JsonDocument d;
  if (deserializeJson(d, txt) != DeserializationError::Ok) return;
  for (JsonObject o : d.as<JsonArray>()) {
    Station s; s.id = o["id"] | 0; s.name = o["name"] | ""; s.url = o["url"] | ""; s.col = o["col"] | "Stacje";
    if (s.url.length()) stations.push_back(s);
  }
}
void loadStations() {
  String txt = storeLoad("stations");
  if (!txt.length()) { txt = DEFAULT_STATIONS; storeSave("stations", txt); }
  stations.clear();
  parseStations(txt);
  if (stations.empty()) parseStations(DEFAULT_STATIONS);   // zawsze jest co grac
  cols.clear();
  for (auto &s : stations) {
    bool found = false;
    for (auto &c : cols) if (c == s.col) { found = true; break; }
    if (!found) cols.push_back(s.col);
  }
  if (cols.empty()) cols.push_back("Stacje");
  if (curCol >= (int)cols.size()) curCol = 0;
  Serial.printf("stacje: %u, kolekcje: %u\n", (unsigned)stations.size(), (unsigned)cols.size());
}
int colCount() { int n = 0; for (auto &s : stations) if (s.col == cols[curCol]) n++; return n; }
int colStation(int k) {
  int n = 0;
  for (size_t i = 0; i < stations.size(); i++) if (stations[i].col == cols[curCol]) { if (n == k) return i; n++; }
  return -1;
}
String hostOf(const String &u) {
  int p = u.indexOf("://"); String h = p >= 0 ? u.substring(p + 3) : u;
  int s = h.indexOf('/'); if (s > 0) h = h.substring(0, s);
  int c = h.indexOf(':'); if (c > 0) h = h.substring(0, c);
  return h;
}

// ===================== STAN ODTWARZANIA =====================
enum Screen { SCR_START, SCR_MAIN, SCR_EQ, SCR_INFO, SCR_WEATHER };
char audioMsg[120] = "(brak)";
int retryN = 0;                       // licznik ponownych prob polaczenia ze stacja
char alog[10][110]; int alogN = 0;    // ostatnie komunikaty audio (podglad w panelu WWW)
void logAudio(const char *m) { snprintf(alog[alogN % 10], 110, "[%us] %s", (unsigned)(millis() / 1000), m); alogN++; }
char wxMsg[100] = "czekam na sieć";
Screen screen = SCR_START;
bool muted = false;
bool paused = false;   // prawdziwa pauza (strumien zatrzymany), niezalezna od wyciszenia
String artist = "", titleTxt = "", previewName = "";
char icyBuf[200] = "";
volatile bool icyDirty = false;
bool dirtyNow = true, dirtyLogo = true, dirtyBottom = true, dirtyVol = true, dirtyWx = true;
uint16_t *logoBuf = nullptr;
bool logoOk = false;

// Miekkie wejscie glosu po zmianie stacji: przetwornik jest wyciszony (audio.setMute), a gdy strumien zacznie grac, biblioteka sama
// plynnie podnosi glosnosc (settings.VOL_FADING_SPEED) - bez "strzalu" na poczatku strumienia
int volMax = 21;   // zakres audio.setVolume(): 21, a gdy biblioteka pozwala - 100 stopni
bool fadeOn = false; uint32_t fadeT0 = 0;
int targetVol() { return muted ? 0 : (S.vol * volMax + 50) / 100; }
int fadePh = 0; uint32_t fadeP0 = 0;   // 0 brak, 1 cisza po starcie bufora, 2 narastanie
void applyVolume() { if (fadePh == 2) return; audio.setVolume(targetVol()); }
void fadeBegin() { fadeOn = true; fadePh = 0; fadeT0 = millis(); audio.setMute(true); }
void fadeTick() {
  uint32_t n = millis();
  if (fadePh == 2) {   // reczne narastanie glosnosci (kwadratowo) przez ok. 1,2 s - bez "strzalu" na poczatku strumienia
    uint32_t d = n - fadeP0;
    if (d >= 1200) { fadePh = 0; audio.setVolume(targetVol()); return; }
    float k = d / 1200.0f; audio.setVolume((int)(targetVol() * k * k + 0.5f));
    return;
  }
  if (!fadeOn) return;
  // czekamy, az strumien zacznie naprawde grac (dane w buforze); po 6 s odciszamy mimo wszystko
  if (n - fadeT0 < 6000 && !(audio.isRunning() && audio.inBufferFilled() > 1000)) return;
  if (fadePh == 0) { fadePh = 1; fadeP0 = n; return; }
  if (n - fadeP0 < 350) return;   // jeszcze chwila ciszy, zeby przetwornik sie ustabilizowal
  audio.setVolume(0); audio.setMute(false);
  fadeOn = false; fadePh = 2; fadeP0 = n;
}
void applyEq() { audio.setTone(S.eq[0], S.eq[1], S.eq[2]); }

void loadLogo(int id) {
  logoOk = false;
  if (!logoBuf) logoBuf = (uint16_t *)malloc(LOGO_BYTES);
  if (!logoBuf) return;
  File f = LittleFS.open("/logo_" + String(id) + ".bin", "r");
  if (f && f.size() == LOGO_BYTES) { f.read((uint8_t *)logoBuf, LOGO_BYTES); logoOk = true; }
  if (f) f.close();
}
void startStation(int si) {
  if (si < 0 || si >= (int)stations.size()) return;
  playingSt = si; pendingSt = -1; startedAt = millis(); paused = false;
  Station &s = stations[si];
  artist = ""; titleTxt = ""; previewName = s.name;
  loadLogo(s.id);
  fadeBegin();   // najpierw cisza, potem narastanie
  audio.stopSong();
  bool okc = audio.connecttohost(s.url.c_str());
  audio.setMute(true);   // polaczenie moglo wyzerowac wyciszenie
  Serial.printf("stacja '%s' %s -> %s\n", s.name.c_str(), s.url.c_str(), okc ? "laczenie" : "BLAD polaczenia");
  if (!okc) strlcpy(audioMsg, "nie udało się połączyć ze strumieniem", sizeof(audioMsg));
  S.stId = s.id; S.col = curCol; markSettings();
  dirtyNow = dirtyLogo = dirtyBottom = true;
}
bool selectById(int id) {
  for (size_t i = 0; i < stations.size(); i++) if (stations[i].id == id) {
    for (size_t c = 0; c < cols.size(); c++) if (cols[c] == stations[i].col) curCol = c;
    int k = 0;
    for (size_t j = 0; j < i; j++) if (stations[j].col == stations[i].col) k++;
    curIdx = k; startStation(i); return true;
  }
  return false;
}
void startFirstStation() {
  if (curCol >= (int)cols.size()) curCol = 0;
  if (colCount() == 0) curCol = 0;
  curIdx = 0;
  int si = colStation(0);
  if (si < 0 && !stations.empty()) { for (size_t c = 0; c < cols.size() && si < 0; c++) { curCol = c; si = colStation(0); } }
  if (si >= 0) startStation(si);
}

// Callbacki biblioteki audio
void audio_info(const char *info) { Serial.print("audio: "); Serial.println(info); strlcpy(audioMsg, info, sizeof(audioMsg)); logAudio(info); }
void audio_showstreamtitle(const char *info) { strlcpy(icyBuf, info, sizeof(icyBuf)); icyDirty = true; }

int audioHookMode = 0;   // 1 = nowa biblioteka audio, 2 = starsza (ustawia hookAudio)
#include "AudioCompat.h"
#include "audiohook.h"
bool audioLoopOn = AUDIO_NEEDS_LOOP;   // audio.loop() jest wolane w loop() oraz w dlugich funkcjach rysujacych

// ===================== POGODA =====================
struct Weather { bool ok = false; float t = 0, tmin = 0, tmax = 0; int hum = 0, cloud = 0, wdir = 0, code = 0; float wind = 0; bool day = true; char upd[6] = "--:--"; } wx;
struct Day { int code, pop, wd, md, mo; float tmax, tmin, fmax, fmin, rain, wind, gust, uv; char sr[6], ss[6]; };
Day fc[7]; int fcN = 0; volatile bool fcOk = false, fcDirty = false;   // prognoza na 7 dni
static int dowOf(int y, int mo, int d) { static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4}; if (mo < 3) y--; return (y + y / 4 - y / 100 + y / 400 + t[mo - 1] + d) % 7; }   // 0 = niedziela
volatile bool wxForce = false;
int lastHttp = 0;

String urlEnc(const String &s) {
  String o; char b[4];
  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = s[i];
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') o += (char)c;
    else { snprintf(b, 4, "%%%02X", c); o += b; }
  }
  return o;
}
bool httpJson(const String &url, JsonDocument &d, bool secure) {
  HTTPClient h; h.setTimeout(8000);
  WiFiClientSecure cs; WiFiClient cp; bool b;
  if (secure) { cs.setInsecure(); b = h.begin(cs, url); } else b = h.begin(cp, url);
  if (!b) { lastHttp = -100; return false; }
  int code = h.GET(); lastHttp = code; bool ok = false;
  if (code == 200) { ok = deserializeJson(d, h.getString()) == DeserializationError::Ok; if (!ok) lastHttp = -200; }
  h.end();
  return ok;
}
const char *tzFromIana(const String &z) {
  static const struct { const char *n, *tz; } T[] = {
    {"Europe/London", "GMT0BST,M3.5.0/1,M10.5.0"}, {"Europe/Dublin", "IST-1GMT0,M10.5.0,M3.5.0/1"}, {"Europe/Lisbon", "WET0WEST,M3.5.0/1,M10.5.0"},
    {"Europe/Warsaw", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Berlin", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Paris", "CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Madrid", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Rome", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Amsterdam", "CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Brussels", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Vienna", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Prague", "CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Budapest", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Stockholm", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Oslo", "CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Copenhagen", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Zurich", "CET-1CEST,M3.5.0,M10.5.0/3"}, {"Europe/Helsinki", "EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Kiev", "EET-2EEST,M3.5.0/3,M10.5.0/4"}, {"Europe/Kyiv", "EET-2EEST,M3.5.0/3,M10.5.0/4"}, {"Europe/Athens", "EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Bucharest", "EET-2EEST,M3.5.0/3,M10.5.0/4"}, {"America/New_York", "EST5EDT,M3.2.0,M11.1.0"}, {"America/Chicago", "CST6CDT,M3.2.0,M11.1.0"},
    {"America/Denver", "MST7MDT,M3.2.0,M11.1.0"}, {"America/Los_Angeles", "PST8PDT,M3.2.0,M11.1.0"}};
  for (auto &e : T) if (z == e.n) return e.tz;
  return nullptr;
}
// wykrycie miasta i strefy czasowej po adresie IP (jednorazowo, dopoki uzytkownik sam nie ustawi miasta)
bool ipLocate() {
  JsonDocument d;
  if (!httpJson("http://ip-api.com/json/?fields=status,city,lat,lon,timezone", d, false) || String(d["status"] | "") != "success") {
    snprintf(wxMsg, sizeof(wxMsg), "wykrywanie lokalizacji: błąd %d", lastHttp); return false;
  }
  String city = d["city"] | "";
  if (city.length()) S.city = city;
  S.lat = d["lat"] | 999.0; S.lon = d["lon"] | 999.0;
  const char *tz = tzFromIana(String(d["timezone"] | ""));
  if (tz) { S.tz = tz; applyTz(); }
  S.autoLoc = false; saveSettings(); dirtyWx = true;
  Serial.printf("lokalizacja z IP: %s (%.3f, %.3f) tz=%s\n", S.city.c_str(), S.lat, S.lon, S.tz.c_str());
  return true;
}
void applyManualWx() {
  wx.t = S.mT; wx.tmin = S.mMin; wx.tmax = S.mMax; wx.hum = S.mHum; wx.wind = S.mWind; wx.cloud = S.mCloud;
  wx.code = S.mCode; wx.day = S.mDay; wx.wdir = 0; wx.ok = true; dirtyWx = true; fcOk = false; fcDirty = true;
  strlcpy(wxMsg, "wpisana ręcznie", sizeof(wxMsg));
}
void fetchWeather() {
  if (S.wxManual) { applyManualWx(); return; }
  if (S.autoLoc) ipLocate();
  if (S.lat > 900) {
    JsonDocument g;
    if (!httpJson("https://geocoding-api.open-meteo.com/v1/search?count=1&language=pl&format=json&name=" + urlEnc(S.city), g, true)) {
      snprintf(wxMsg, sizeof(wxMsg), "szukanie miasta '%s': błąd %d", S.city.c_str(), lastHttp); return;
    }
    JsonArray r = g["results"].as<JsonArray>();
    if (r.isNull() || r.size() == 0) { snprintf(wxMsg, sizeof(wxMsg), "nie znaleziono miasta '%s'", S.city.c_str()); return; }
    S.lat = r[0]["latitude"] | 999.0; S.lon = r[0]["longitude"] | 999.0; markSettings();
  }
  JsonDocument d;
  String u = "https://api.open-meteo.com/v1/forecast?latitude=" + String(S.lat, 4) + "&longitude=" + String(S.lon, 4) +
             "&current=temperature_2m,relative_humidity_2m,cloud_cover,wind_speed_10m,wind_direction_10m,weather_code,is_day"
             "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max,apparent_temperature_max,apparent_temperature_min,precipitation_sum,wind_speed_10m_max,wind_gusts_10m_max,uv_index_max,sunrise,sunset&timezone=auto&forecast_days=7";
  if (!httpJson(u, d, true)) { snprintf(wxMsg, sizeof(wxMsg), "pobieranie pogody: błąd %d", lastHttp); return; }
  JsonObject c = d["current"];
  wx.t = c["temperature_2m"] | 0.0; wx.hum = c["relative_humidity_2m"] | 0; wx.cloud = c["cloud_cover"] | 0;
  wx.wind = c["wind_speed_10m"] | 0.0; wx.wdir = c["wind_direction_10m"] | 0; wx.code = c["weather_code"] | 0;
  wx.day = (c["is_day"] | 1) == 1;
  wx.tmax = d["daily"]["temperature_2m_max"][0] | 0.0; wx.tmin = d["daily"]["temperature_2m_min"][0] | 0.0;
  {
    JsonObject dl = d["daily"]; JsonArray tm = dl["time"]; int n = min(7, (int)tm.size()), k = 0;
    for (int i = 0; i < n; i++) {
      int y = 0, mo = 0, md = 0; const char *ds = tm[i] | "";
      if (sscanf(ds, "%d-%d-%d", &y, &mo, &md) != 3 || mo < 1 || mo > 12) continue;
      fc[k] = {dl["weather_code"][i] | 0, dl["precipitation_probability_max"][i] | 0, dowOf(y, mo, md), md, mo, dl["temperature_2m_max"][i] | 0.0f, dl["temperature_2m_min"][i] | 0.0f};
      fc[k].fmax = dl["apparent_temperature_max"][i] | 0.0f; fc[k].fmin = dl["apparent_temperature_min"][i] | 0.0f;
      fc[k].rain = dl["precipitation_sum"][i] | 0.0f; fc[k].wind = dl["wind_speed_10m_max"][i] | 0.0f; fc[k].gust = dl["wind_gusts_10m_max"][i] | 0.0f; fc[k].uv = dl["uv_index_max"][i] | 0.0f;
      strcpy(fc[k].sr, "--:--"); strcpy(fc[k].ss, "--:--");
      { const char *a = dl["sunrise"][i] | ""; const char *b = dl["sunset"][i] | ""; if (strlen(a) >= 16) { memcpy(fc[k].sr, a + 11, 5); fc[k].sr[5] = 0; } if (strlen(b) >= 16) { memcpy(fc[k].ss, b + 11, 5); fc[k].ss[5] = 0; } }
      k++;
    }
    fcN = k; fcOk = k > 0; fcDirty = true;
  }
  struct tm ti; if (getLocalTime(&ti, 0)) snprintf(wx.upd, 6, "%02d:%02d", ti.tm_hour, ti.tm_min);
  wx.ok = true; dirtyWx = true;
  snprintf(wxMsg, sizeof(wxMsg), "OK (%s, %s)", S.city.c_str(), wx.upd);
}
void weatherTask(void *) {
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) fetchWeather();
    int waitS = S.wxManual ? 3600 : (wx.ok ? 900 : 60);
    for (int i = 0; i < waitS && !wxForce; i++) vTaskDelay(pdMS_TO_TICKS(1000));
    wxForce = false;
  }
}

// ===================== ENKODERY I PRZYCISKI =====================
Enc e1 = {ENC_BTNL, ENC_BTNR, 0, 0, 0}, e2 = {ENC2_BTNL, ENC2_BTNR, 0, 0, 0};
void IRAM_ATTR encIsr(void *arg) {
  static const int8_t tbl[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  Enc *e = (Enc *)arg;
  e->st = ((e->st << 2) | (digitalRead(e->a) << 1) | digitalRead(e->b)) & 0x0F;
  e->pos += tbl[e->st];
}
void encInit(Enc &e) {
  pinMode(e.a, INPUT_PULLUP); pinMode(e.b, INPUT_PULLUP);
  e.st = (digitalRead(e.a) << 1) | digitalRead(e.b);
  attachInterruptArg(e.a, encIsr, &e, CHANGE); attachInterruptArg(e.b, encIsr, &e, CHANGE);
}
int encDelta(Enc &e) {
  noInterrupts(); int32_t p = e.pos; interrupts();
  int d = (p - e.last) / ENC_STEPS;
  e.last += d * ENC_STEPS;
  return d;
}
struct Btn {
  uint8_t pin; bool raw = false, stable = false, longDone = false; uint32_t tChange = 0, tDown = 0;
  BtnEv update() {
    bool r = digitalRead(pin) == LOW; uint32_t n = millis();
    if (r != raw) { raw = r; tChange = n; }
    BtnEv ev = BTN_NONE;
    if (n - tChange > 25 && stable != raw) {
      stable = raw;
      if (stable) { tDown = n; longDone = false; }
      else if (!longDone) ev = BTN_SHORT;
    }
    if (stable && !longDone && n - tDown > LONG_MS) { longDone = true; ev = BTN_LONG; }
    return ev;
  }
};
Btn btn1 = {ENC_BTNB}, btn2 = {ENC2_BTNB};

// ===================== GRAFIKA (ui.h + fonts.h) =====================
#include "ui.h"

// ===================== OBSLUGA WEJSC =====================
void stepStation(int d) {
  int n = colCount(); if (n == 0) return;
  curIdx = ((curIdx + d) % n + n) % n;
  pendingSt = colStation(curIdx); pendingAt = millis();
  previewName = stations[pendingSt].name;
  if (!S.stList) { loadLogo(stations[pendingSt].id); dirtyLogo = dirtyBottom = true; }   // przy liscie logo wczytuje sie dopiero przy starcie stacji (bez zacinania)
  if (S.stList) showStationList();   // opcjonalna lista stacji z zaznaczeniem (ustawienie w panelu WWW)
}
void nextCollection() {
  curCol = (curCol + 1) % cols.size(); curIdx = 0;
  pendingSt = colStation(0); pendingAt = millis();
  if (pendingSt >= 0) { previewName = stations[pendingSt].name; loadLogo(stations[pendingSt].id); }
  dirtyLogo = dirtyBottom = true;
}
void handleInputs() {
  fadeTick();
  int d1 = encDelta(e1);
  if (d1 && screen != SCR_WEATHER) { S.vol = constrain(S.vol + d1 * 2, 0, 100); if (muted) muted = false; applyVolume(); dirtyVol = true; markSettings(); }
  BtnEv b1 = btn1.update();
  int d2 = encDelta(e2); BtnEv b2 = btn2.update();
  const int scr0 = screen;   // ekran z poczatku obiegu: klik zamykajacy Ustawienia/pogode nie moze od razu otworzyc korektora
  if (screen == SCR_INFO) {
    if (b1 != BTN_NONE || b2 != BTN_NONE) closeInfo();
  } else if (screen == SCR_WEATHER) {
    if (d1 || b1 != BTN_NONE || b2 != BTN_NONE) wxOpenAt = millis();   // kazda czynnosc odnawia 10 s do powrotu do radia
    if (d1 && fcOk && fcN > 0) wxStep(d1);                              // pokretlo glosnosci wybiera dzien
    if (b1 == BTN_SHORT) { if (wxSel >= 0) { wxSel = -1; drawWxBody(); } else closeWx(); }   // klik: z szczegolow do 7 dni, potem do radia
    else if (b1 == BTN_LONG || b2 != BTN_NONE) closeWx();             // przytrzymanie lub dowolny przycisk stacji = wyjście
  } else if (screen != SCR_START) {
    if (b1 == BTN_SHORT) { muted = !muted; applyVolume(); dirtyVol = true; }
    else if (b1 == BTN_LONG) openWx();   // przytrzymanie gałki głośności = pogoda na 7 dni
  }
  if (scr0 == SCR_MAIN && screen == SCR_MAIN) {
    if (d2) stepStation(d2);
    if (b2 == BTN_SHORT) openEq(); else if (b2 == BTN_LONG) openInfo();   // przytrzymanie gałki stacji = ekran Ustawienia (informacje o radiu)
  } else if (scr0 == SCR_EQ && screen == SCR_EQ) eqInput(d2, b2);
  if (pendingSt >= 0 && millis() - pendingAt > (S.stList ? 1100 : 600)) startStation(pendingSt);   // z lista dluzej, zeby mozna bylo przewijac dalej, gdy gra dotychczasowa stacja
  // jesli stacja nie zagrala w 15 s: ponow probe; przy adresie https co druga proba idzie przez http (lzejsze dla ESP32)
  if (playingSt >= 0 && !paused && pendingSt < 0 && !audio.isRunning() && millis() - startedAt > 15000) {
    retryN++;
    String u = stations[playingSt].url;
    if (u.startsWith("https://") && (retryN & 1)) u = "http://" + u.substring(8);
    startedAt = millis();
    fadeBegin();
    audio.stopSong();
    bool okc = audio.connecttohost(u.c_str());
    audio.setMute(true);
    Serial.printf("ponowna proba #%d: %s -> %s\n", retryN, u.c_str(), okc ? "laczenie" : "BLAD");
    if (!okc) strlcpy(audioMsg, "ponowna próba nieudana", sizeof(audioMsg));
  }
}

// ===================== SERWER WWW (web.h) =====================
#include "web.h"

// ===================== SETUP / LOOP =====================
uint32_t bootT0 = 0;
void setup() {
  pinMode(BRIGHTNESS_PIN, OUTPUT); digitalWrite(BRIGHTNESS_PIN, LOW);   // podswietlenie wylaczone, dopoki nie ma logo (brak bialego bloku)
  bootT0 = millis();
  Serial.begin(115200);
  fsOk = LittleFS.begin(true);
  Serial.printf("LittleFS: %s\n", fsOk ? "OK" : "BLAD (brak partycji plikow?)");
  loadSettings(); buildThemes(); layoutDefaults(); layoutLoad(); custLoad();
  if (!gfx->begin(TFT_SPI_HZ)) Serial.println("Blad inicjalizacji wyswietlacza");
  gfx->setRotation(S.flip ? 3 : 1);   // 1 = normalnie, 3 = obrot o 180 stopni
  gfx->fillScreen(0x0000);
  Serial.printf("PSRAM: %u KB, wolna pamiec: %u KB\n", (unsigned)(ESP.getPsramSize() / 1024), (unsigned)(ESP.getFreeHeap() / 1024));
  if (!uiInit()) {   // brak pamieci na grafike - najczesciej wylaczony lub zle dobrany PSRAM w ustawieniach plytki
    digitalWrite(BRIGHTNESS_PIN, HIGH);
    gfx->fillScreen(0x0000); gfx->setTextColor(0xFFFF); gfx->setTextSize(2);
    gfx->setCursor(10, 20);  gfx->println("BLAD: brak pamieci graficznej");
    gfx->setCursor(10, 60);  gfx->println("Arduino IDE: Narzedzia ->");
    gfx->setCursor(10, 84);  gfx->println("PSRAM: OPI albo QSPI");
    gfx->setCursor(10, 120); gfx->println("(sprobuj drugiej opcji)");
    gfx->setCursor(10, 170); gfx->printf("PSRAM wykryty: %u KB", (unsigned)(ESP.getPsramSize() / 1024));
    for (;;) delay(1000);
  }
  mirInit();   // lustrzany bufor ekranu dla podgladu na zywo w panelu WWW
  drawStart("Uruchamianie…", 5);
  ledcAttach(BRIGHTNESS_PIN, 5000, 8); ledcWrite(BRIGHTNESS_PIN, S.bright);   // dopiero teraz zapalamy podswietlenie
  encInit(e1); encInit(e2);
  pinMode(ENC_BTNB, INPUT_PULLUP); pinMode(ENC2_BTNB, INPUT_PULLUP);

  if (!connectWifi()) runPortal();
  WiFi.setSleep(false);   // bez oszczedzania energii Wi-Fi strumien jest stabilniejszy
  drawStart("Synchronizacja czasu…", 60);
  applyTz();
  MDNS.begin("radio");
  drawStart("Wczytywanie stacji…", 75);
  loadStations();
  hookAudio<Audio>(0);
  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  if (trySteps(audio, 100, 0)) volMax = 100;   // 100 stopni glosnosci, jesli biblioteka to potrafi
  enableSpectrum(audio, 0);                     // widmo z biblioteki + wolniejsze plynne zmiany glosnosci
  applyVolume(); applyEq();
  setupWeb();
  xTaskCreatePinnedToCore(weatherTask, "weather", 20480, nullptr, 1, nullptr, 0);
  drawStart("", 95);
#ifdef START_LOGO_MS
  while (millis() - bootT0 < START_LOGO_MS) { web.handleClient(); delay(5); }   // logo widoczne co najmniej tyle, ile ustawiono w StartLogo.h
#else
  delay(1200);
#endif

  screen = SCR_MAIN;
  curCol = constrain(S.col, 0, (int)cols.size() - 1);
  drawMainStatic();
  if (S.stId < 0 || !selectById(S.stId)) startFirstStation();
}

void loop() {
  // Niektore wersje biblioteki audio wymagaja wywolywania audio.loop(); wykrywamy to sami:
  // jesli polaczono, a bufor jest pusty po 12 s, wlaczamy audio.loop().
  if (!audioLoopOn && playingSt >= 0 && audio.isRunning() && millis() - startedAt > 12000 && audio.inBufferFilled() == 0) {
    audioLoopOn = true;
    strlcpy(audioMsg, "bufor pusty - włączono audio.loop()", sizeof(audioMsg));
    Serial.println("audio: bufor pusty po 12 s - wlaczam audio.loop()");
  }
  if (audioLoopOn) callLoop(audio, 0);
  web.handleClient();
  handleInputs();
  static uint32_t tDbg = 0;
  if (millis() - tDbg > 5000) {
    tDbg = millis();
    Serial.printf("[audio] gra=%d bufor=%u/%u wifi=%d wolne=%uKB tryb=%d\n", audio.isRunning(), (unsigned)audio.inBufferFilled(), (unsigned)audio.inBufferFree(), (int)WiFi.status(), (unsigned)(ESP.getFreeHeap() / 1024), audioHookMode);
  }
  if (screen == SCR_MAIN) mainTick();
  else if (screen == SCR_INFO) infoTick();
  else if (screen == SCR_WEATHER) wxTick();
  if (settingsDirty && millis() - settingsAt > 3000) saveSettings();
  delay(1);
}
