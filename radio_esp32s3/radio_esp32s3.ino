/*
  DARKNEON V2  by Haczek   -   radio internetowe ESP32-S3 + ILI9488 480x320 + PCM5102 + 2 enkodery
  (c) 2026 Haczek. Wszelkie prawa zastrzezone (patrz LICENSE.txt). To nie jest "ESP radio" - to wlasny projekt DarkNeon V2.
  --------------------------------------------------------------------
  Pliki w folderze szkicu: radio_esp32s3.ino, ui.h (grafika), web.h (panel WWW), fonts.h (czcionki), audiohook.h, StartLogo.h (logo).
  Biblioteki (Menedżer bibliotek):
    - GFX Library for Arduino (moononournation)
    - ESP32-audioI2S (schreibfaul1)                [wersja 4.0.x]
    - JPEGDEC (bitbank2)
    - ArduinoJson 7.x
  Plytka: ESP32S3 Dev Module, PSRAM: OPI lub QSPI (zgodnie z modulem), Partition Scheme: Custom (plik partitions.csv ze szkicu: dwa programy po 6,5 MB dla aktualizacji OTA) (musi miec partycje SPIFFS - tam zapisuja sie stacje i ustawienia),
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
#include <algorithm>
#define FW_VERSION "2.114"                       // numer wersji programu (porownywany z tagiem Release na GitHubie, np. v2.21)
#define GH_REPO_DEFAULT "haczek14/DarkNeon-V2-Radio-ESP32"   // domyslne repozytorium z aktualizacjami (zmienisz w panelu: System > Aktualizacja)
#include <LittleFS.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <vector>
#include <time.h>
#include <Arduino_GFX_Library.h>
#include "Audio.h"
#include <JPEGDEC.h>   // dekoder JPEG (biblioteka JPEGDEC, Menedzer bibliotek) - zdjecia w kreatorze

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
#define VLONG_MS 5000
#define EQ_MIN -12
#define EQ_MAX 6
#define AUDIO_NEEDS_LOOP 1   // 1 = biblioteka wymaga ciaglego audio.loop() (potwierdzone testem na tej plytce)

// ===== LOGO NA CALY EKRAN STARTOWY (480x320, RGB565) =====
// Plik StartLogo.h (obok tego szkicu) zawiera Twoje logo oraz START_LOGO_MS = minimalny czas wyswietlania w milisekundach.
// Aby zmienic logo, podmien tylko ten plik. Aby wrocic do prostego ekranu startowego, usun linie ponizej.
#include "StartLogo.h"


// ===================== TYPY (musza byc przed funkcjami, inaczej IDE generuje bledne prototypy) =====================
struct Enc { uint8_t a, b; volatile uint8_t st; volatile int32_t pos; int32_t last; };
enum BtnEv { BTN_NONE, BTN_SHORT, BTN_LONG, BTN_VLONG };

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
// Dane zapisuja sie w plikach LittleFS. Kopia w malej pamieci NVS (20 KB, tam sa tez hasla Wi-Fi) tylko dla ustawien i listy stacji,
// a gdy partycja plikow nie dziala - dla wszystkiego (wtedy tylko logo stacji sa niedostepne).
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
  if (fsOk) {
    File f = LittleFS.open(String("/dane/") + key + ".json", "r");
    if (!f) f = LittleFS.open(String("/") + key + ".json", "r");   // stary adres sprzed 2.38 (przeniesie sie przy nastepnym zapisie)
    if (f) { s = f.readString(); f.close(); }
  }
  if (!s.length()) s = nvLoad(key);
  return s;
}
static void nvDrop(const char *key) { Preferences p; if (!p.begin("radio", false)) return; if (p.isKey(key)) p.remove(key); p.end(); }
static bool nvCopy(const char *key, size_t len) { return len <= 3500 && (!strcmp(key, "settings") || !strcmp(key, "stations")); }   // co wolno kopiowac do NVS, gdy dzialaja pliki
bool storeSave(const char *key, const String &v) {
  bool ok = false;
  if (fsOk) {   // najpierw plik tymczasowy, potem podmiana: brak miejsca lub zanik pradu nie niszczy poprzedniego zapisu
    String fn = String("/dane/") + key + ".json", tmp = fn + ".tmp";
    File f = LittleFS.open(tmp, "w");
    if (f) { ok = f.print(v) == v.length(); f.close(); }
    if (ok) ok = LittleFS.rename(tmp, fn);
    if (!ok) LittleFS.remove(tmp);
    else {
      String old = String("/") + key + ".json"; if (LittleFS.exists(old)) LittleFS.remove(old);
      if (nvCopy(key, v.length())) nvSave(key, v); else nvDrop(key);
    }
  } else ok = nvSave(key, v);
  Serial.printf("zapis '%s' (%u B): %s (LittleFS=%d)\n", key, (unsigned)v.length(), ok ? "OK" : "BLAD", fsOk);
  return ok;
}
void nvTidy() {   // jednorazowo po aktualizacji: usuwa z NVS stare kopie duzych danych, ktore sa juz w plikach
  if (!fsOk) return;
  for (const char *k : {"scr", "profiles", "layprof", "webui", "rem", "phlist", "layout", "ota", "stations"}) {
    File f = LittleFS.open(String("/dane/") + k + ".json", "r"); if (!f) continue; size_t n = f.size(); f.close();
    if (n > 1 && !nvCopy(k, n)) nvDrop(k);
  }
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
  int phMode = 0;          // srodek ekranu: 0 = winyl + logo, 1 = zdjecie okragle z lukami, 2 = zdjecie kwadratowe bez lukow
  int phSec = 30;          // pokaz slajdow: sekundy miedzy zdjeciami (0 = jedno stale zdjecie)
  bool phRand = false;     // kolejnosc losowa
  int phSel = 0;           // id zdjecia stalego (gdy phSec = 0)
  uint8_t pnF[6] = {1,1,1,1,1,1};   // panele: tlo wlaczone (zegar, pogoda, teraz gra, dolne lewe, srodek, dolne prawe)
  uint8_t pnB[6] = {1,1,1,1,1,1};   // panele: ramka i poswiata wlaczone
  int8_t pnT[6] = {-1,-1,-1,-1,-1,-1};   // przezroczystosc panelu w % (-1 = ogolna)
  bool bgOn = false;       // wlasne tlo ekranu (plik /bg_custom.bin 480x320)
  int bgDim = 0;           // przyciemnienie wlasnego tla w % (0-85)
  int pillShape = 0;       // ksztalt loga w pastylce: 0 kolo, 1 kwadrat
  int mqMs = 30;   // szybkosc przewijanych napisow: milisekundy na 1 piksel (20 szybko ... 80 wolno)
  bool holUK = true, holPL = true; int holLead = 3;   // swieta UK i polskie liczone przez radio (nie zajmuja wpisow), wyprzedzenie w dniach
  int blFb = 0, brFb = 0;   // gdy brak przypomnien w polu (tryb 8): 0 domyslna zawartosc, 1-5 jak tryby pola, 6 wlasny napis, 7 puste, 9 najblizsze swieto, 10 wybrane dane (blX/brX: 1-3 pozycje)
  int blMode = 0, brMode = 0;   // dolne pola: co pokazuja (0 domyslnie, 1 nazwa stacji, 2 licznik, 3 rodzaj i kbps, 4 godzina i data, 5 nazwa Wi-Fi, 6 wlasny napis, 7 puste)
  bool remSpeak = false;   // czytanie przypomnien na glos
  int remMin = 1;          // po ilu minutach od wlaczenia radia czytac (0-60)
  int remSp = 255;         // maska rodzajow (ikon) przypomnien czytanych na glos
  int remDays = 7;         // przypomnienia: ile dni przed terminem pokazywac napis (1-14)
  String blTxt = "", brTxt = "", blFt = "", brFt = "", blX = "", brX = "";   // wlasne napisy dolnych pol
  int pillMode = 0;        // srodkowa pastylka: 0 antenka i NA ZYWO, 1 tylko logo stacji, 2 logo nad napisem
  int panTr = 0;           // przezroczystosc paneli na ekranie glownym w % (0 = pelne wypelnienie, jak dotad)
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
  d["mqMs"] = S.mqMs; d["holUK"] = S.holUK; d["holPL"] = S.holPL; d["holLead"] = S.holLead; d["blFb"] = S.blFb; d["brFb"] = S.brFb; d["blFt"] = S.blFt; d["brFt"] = S.brFt; d["blX"] = S.blX; d["brX"] = S.brX; d["remSpeak"] = S.remSpeak; d["remMin"] = S.remMin; d["remSp"] = S.remSp; d["autoLoc"] = S.autoLoc; d["useCoords"] = S.useCoords; d["dst"] = S.dst; d["wxLabel"] = S.wxLabel; d["wxManual"] = S.wxManual; d["stList"] = S.stList; d["flip"] = S.flip; d["phMode"] = S.phMode; d["phSec"] = S.phSec; d["phRand"] = S.phRand; d["phSel"] = S.phSel; d["panTr"] = S.panTr; d["pillMode"] = S.pillMode; d["pillShape"] = S.pillShape; d["bgOn"] = S.bgOn; d["bgDim"] = S.bgDim; d["blMode"] = S.blMode; d["brMode"] = S.brMode; d["blTxt"] = S.blTxt; d["brTxt"] = S.brTxt; d["remDays"] = S.remDays;
  { JsonArray pa = d["pn"].to<JsonArray>(); for (int i = 0; i < 6; i++) { pa.add(S.pnF[i]); pa.add(S.pnB[i]); pa.add((int)S.pnT[i]); } }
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
  S.autoLoc = d["autoLoc"] | S.autoLoc; S.useCoords = d["useCoords"] | S.useCoords; S.dst = d["dst"] | S.dst; S.wxLabel = d["wxLabel"] | S.wxLabel; S.wxManual = d["wxManual"] | S.wxManual; S.stList = d["stList"] | S.stList; S.flip = d["flip"] | S.flip; S.phMode = d["phMode"] | S.phMode; S.phSec = d["phSec"] | S.phSec; S.phRand = d["phRand"] | S.phRand; S.phSel = d["phSel"] | S.phSel; S.panTr = constrain((int)(d["panTr"] | S.panTr), 0, 100); S.bgOn = d["bgOn"] | S.bgOn; S.bgDim = constrain((int)(d["bgDim"] | S.bgDim), 0, 85); S.pillMode = constrain((int)(d["pillMode"] | S.pillMode), 0, 2);
  S.pillShape = constrain((int)(d["pillShape"] | S.pillShape), 0, 1); S.blMode = constrain((int)(d["blMode"] | S.blMode), 0, 8); S.brMode = constrain((int)(d["brMode"] | S.brMode), 0, 8);
  S.remDays = constrain((int)(d["remDays"] | S.remDays), 1, 14);
  S.mqMs = constrain((int)(d["mqMs"] | S.mqMs), 20, 80); S.holUK = d["holUK"] | S.holUK; S.holPL = d["holPL"] | S.holPL; S.holLead = constrain((int)(d["holLead"] | S.holLead), 0, 14); S.blFb = constrain((int)(d["blFb"] | S.blFb), 0, 10); S.brFb = constrain((int)(d["brFb"] | S.brFb), 0, 10); S.blFt = String(d["blFt"] | S.blFt.c_str()); S.brFt = String(d["brFt"] | S.brFt.c_str()); S.blX = String(d["blX"] | S.blX.c_str()); S.brX = String(d["brX"] | S.brX.c_str());
  S.remSpeak = d["remSpeak"] | S.remSpeak; S.remMin = constrain((int)(d["remMin"] | S.remMin), 0, 60); S.remSp = (int)(d["remSp"] | S.remSp) & 255;
  S.blTxt = String(d["blTxt"] | S.blTxt.c_str()); S.brTxt = String(d["brTxt"] | S.brTxt.c_str());
  if (d["pn"].is<JsonArray>() && d["pn"].as<JsonArray>().size() >= 18) { JsonArray pa = d["pn"]; for (int i = 0; i < 6; i++) { S.pnF[i] = pa[i*3] ? 1 : 0; S.pnB[i] = pa[i*3+1] ? 1 : 0; S.pnT[i] = constrain((int)pa[i*3+2], -1, 100); } }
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

const char *DEFAULT_STATIONS =   // stacje domyslne na swiezym radiu (bez logo - logo dodaje sie w panelu)
  "[{\"id\":1,\"name\":\"Radio Eska Kraków\",\"url\":\"http://ic1.smcdn.pl/2070-1.mp3\",\"col\":\"Stacje\"},"
  "{\"id\":2,\"name\":\"RMF MAXXX Hop bec\",\"url\":\"http://31.192.216.10/HOPBEC\",\"col\":\"Stacje\"},"
  "{\"id\":3,\"name\":\"RMF FM\",\"url\":\"http://31.192.216.8/rmf_fm\",\"col\":\"Stacje\"},"
  "{\"id\":4,\"name\":\"Radio Zet\",\"url\":\"http://zet-net-01.cdn.eurozet.pl:8400/\",\"col\":\"Stacje\"}]";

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

// ===================== STAN ODTWARZANIA =====================
enum Screen { SCR_START, SCR_MAIN, SCR_EQ, SCR_INFO, SCR_WEATHER };
char audioMsg[120] = "(brak)";
int failTries = 0;                    // kolejne nieudane proby bez dzwieku (po 2 przelaczamy na nastepna stacje)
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
uint16_t *coverBuf = nullptr; int coverW = 0; bool coverOk = false, coverWanted = false; uint32_t coverVer = 0;
TaskHandle_t uiTask = nullptr;   // zadanie glownej petli: tylko ono rysuje i obsluguje dzwiek
uint16_t *covNew = nullptr; int covNewW = 0; volatile int covJob = 0;   // gotowa okladka z zadania w tle: 1 nowa, 2 brak okladki (podmienia ja glowna petla)
portMUX_TYPE covMux = portMUX_INITIALIZER_UNLOCKED; char covArt[140] = "", covTit[140] = "";   // kopia wykonawcy i tytulu dla zadania w tle
void covPub() {
  char a[140], t[140]; strlcpy(a, artist.c_str(), sizeof(a)); strlcpy(t, titleTxt.c_str(), sizeof(t));
  portENTER_CRITICAL(&covMux); memcpy(covArt, a, sizeof(a)); memcpy(covTit, t, sizeof(t)); portEXIT_CRITICAL(&covMux);
}
void covSwap() {   // wolane z loop()
  if (covJob == 1) { uint16_t *old = coverBuf; coverBuf = covNew; coverW = covNewW; covNew = nullptr; coverOk = true; coverVer++; covJob = 0; if (old) free(old); }
  else if (covJob == 2) { if (coverOk) { coverOk = false; coverVer++; } covJob = 0; }
}   // okladka granego utworu (pobierana z internetu tylko gdy w kreatorze jest element Okladka)
uint32_t logoVer = 0;   // zmienia sie przy kazdym wczytaniu logo (odswieza pastylke)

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
  logoOk = false; logoVer++;
  if (!logoBuf) logoBuf = (uint16_t *)(psramFound() ? ps_malloc(LOGO_BYTES) : malloc(LOGO_BYTES));   // PSRAM: oszczedza 14 KB szybkiej pamieci
  if (!logoBuf) return;
  File f = LittleFS.open("/dane/logo/logo_" + String(id) + ".bin", "r");
  if (f && f.size() == LOGO_BYTES) { f.read((uint8_t *)logoBuf, LOGO_BYTES); logoOk = true; }
  if (f) f.close();
}
// czytanie przypomnien na glos (stan; obsluga nizej)
static bool remSpeakBusy = false, remBootDone = false, remTestNow = false; static uint32_t remSpeakStart = 0; static int remSpeakDay = -1, remLastHour = -1;
static bool remPre = false; static uint32_t remPreAt = 0; static String remPreTxt;   // plynne wyciszenie muzyki przed odczytem
void startStation(int si) {
  if (si < 0 || si >= (int)stations.size()) return;
  remSpeakBusy = false; remPre = false;   // wybor stacji przerywa czytanie przypomnienia
  playingSt = si; pendingSt = -1; startedAt = millis(); paused = false; failTries = 0;
  Station &s = stations[si];
  artist = ""; titleTxt = ""; previewName = s.name; covPub();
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
int nextSameCol(int si) {   // nastepna stacja w tej samej kolekcji (z zawinieciem), -1 gdy jest tylko jedna
  if (si < 0 || si >= (int)stations.size()) return -1;
  int n = stations.size();
  for (int k = 1; k < n; k++) { int j = (si + k) % n; if (stations[j].col == stations[si].col) return j; }
  return -1;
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
struct Weather { bool ok = false; float t = 0, tmin = 0, tmax = 0; int hum = 0, cloud = 0, wdir = 0, code = 0; float wind = 0; bool day = true; char upd[6] = "--:--"; float pres = 0; } wx;
struct Day { int code, pop, wd, md, mo; float tmax, tmin, fmax, fmin, rain, wind, gust, uv; char sr[6], ss[6]; };
Day fc[7]; int fcN = 0; volatile bool fcOk = false, fcDirty = false;   // prognoza na 7 dni
static int dowOf(int y, int mo, int d) { static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4}; if (mo < 3) y--; return (y + y / 4 - y / 100 + y / 400 + t[mo - 1] + d) % 7; }   // 0 = niedziela
volatile bool wxForce = false;
int aqiV = -1; float pmV = -1, fxP = 0, fxE = 0, fxU = 0;   // jakosc powietrza (EAQI, PM2.5) i kursy 1 GBP -> PLN/EUR/USD (dane dodatkowe do pol "Dane" w kreatorze)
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
  S.autoLoc = false; markSettings(); dirtyWx = true;   // zapis robi glowna petla
 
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
             "&current=pressure_msl,temperature_2m,relative_humidity_2m,cloud_cover,wind_speed_10m,wind_direction_10m,weather_code,is_day"
             "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max,apparent_temperature_max,apparent_temperature_min,precipitation_sum,wind_speed_10m_max,wind_gusts_10m_max,uv_index_max,sunrise,sunset&timezone=auto&forecast_days=7";
  if (!httpJson(u, d, true)) { snprintf(wxMsg, sizeof(wxMsg), "pobieranie pogody: błąd %d", lastHttp); return; }
  JsonObject c = d["current"];
  wx.t = c["temperature_2m"] | 0.0; wx.hum = c["relative_humidity_2m"] | 0; wx.cloud = c["cloud_cover"] | 0;
  wx.wind = c["wind_speed_10m"] | 0.0; wx.wdir = c["wind_direction_10m"] | 0; wx.code = c["weather_code"] | 0;
  wx.day = (c["is_day"] | 1) == 1; wx.pres = c["pressure_msl"] | 0.0;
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
void fetchExtra() {   // jakosc powietrza (Open-Meteo) i kursy walut (Frankfurter, dane EBC) - darmowe, bez klucza
  if (S.lat > 900) return;
  { JsonDocument d; String u = "https://air-quality-api.open-meteo.com/v1/air-quality?latitude=" + String(S.lat, 4) + "&longitude=" + String(S.lon, 4) + "&current=european_aqi,pm2_5";
    if (httpJson(u, d, true)) { aqiV = d["current"]["european_aqi"] | -1; pmV = d["current"]["pm2_5"] | -1.0f; } }
  { JsonDocument d; if (httpJson("https://api.frankfurter.dev/v1/latest?base=GBP&symbols=PLN,EUR,USD", d, true)) { fxP = d["rates"]["PLN"] | 0.0f; fxE = d["rates"]["EUR"] | 0.0f; fxU = d["rates"]["USD"] | 0.0f; } }
}
void weatherTask(void *) {
  static uint32_t exAt = 0;
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) { fetchWeather(); if (!exAt || millis() - exAt > 1800000UL) { fetchExtra(); exAt = millis() | 1; } }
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
  uint8_t pin; bool raw = false, stable = false, longDone = false; uint32_t tChange = 0, tDown = 0; bool defer = false;
  // defer = true (gałka stacji): przytrzymanie 0,7-5 s daje BTN_LONG dopiero po puszczeniu, a 5 s daje BTN_VLONG od razu
  BtnEv update() {
    bool r = digitalRead(pin) == LOW; uint32_t n = millis();
    if (r != raw) { raw = r; tChange = n; }
    BtnEv ev = BTN_NONE;
    if (n - tChange > 25 && stable != raw) {
      stable = raw;
      if (stable) { tDown = n; longDone = false; }
      else if (!longDone) ev = (defer && n - tDown > LONG_MS) ? BTN_LONG : BTN_SHORT;
    }
    if (stable && !longDone) {
      if (defer) { if (n - tDown > VLONG_MS) { longDone = true; ev = BTN_VLONG; } }
      else if (n - tDown > LONG_MS) { longDone = true; ev = BTN_LONG; }
    }
    return ev;
  }
};
Btn btn1 = {ENC_BTNB}, btn2 = {ENC2_BTNB};
struct BtnDeferInit { BtnDeferInit() { btn2.defer = true; } } btnDeferInit;


// ===================== ZDJECIA W SRODKU EKRANU (v2.24) =====================
// Zdjecie to gotowy obrazek 160x160 RGB565 (51200 B) w pliku /ph_<id>.bin; lista id w pliku phlist.json.
#define PH_SZ 160
#define PH_BYTES (PH_SZ * PH_SZ * 2)
#define PH_MAX 20
std::vector<int> phIds;
uint16_t *phBuf = nullptr;
bool phOk = false;
int phCurId = 0;
uint32_t phAt = 0;
void phSaveList() {
  JsonDocument d; JsonArray a = d.to<JsonArray>();
  for (int i : phIds) a.add(i);
  String o; serializeJson(d, o); storeSave("phlist", o);
}
void phLoadList() {
  phIds.clear();
  String t = storeLoad("phlist"); if (!t.length() || !fsOk) return;
  JsonDocument d; if (deserializeJson(d, t) != DeserializationError::Ok) return;
  for (JsonVariant v : d.as<JsonArray>()) {
    int id = v | 0;
    if (id > 0 && (int)phIds.size() < PH_MAX && LittleFS.exists("/dane/zdjecia/ph_" + String(id) + ".bin")) phIds.push_back(id);
  }
}
bool phHas(int id) { for (int i : phIds) if (i == id) return true; return false; }
uint16_t *phBuf2 = nullptr;   // drugi bufor: zdjecie wczytuje sie po kawalku w tle i dopiero na koncu zamienia z widocznym
File phLf; bool phLoading = false; size_t phGot = 0; int phLoadId = 0;
void phAbort() { if (phLoading) { phLf.close(); phLoading = false; } }
void phSelect(int id) {   // wczytuje zdjecie od razu (po zmianie ustawien z panelu / po starcie)
  phAbort();
  phOk = false; phCurId = id; phAt = millis();
  if (!fsOk || id <= 0) return;
  if (!phBuf) phBuf = (uint16_t *)(psramFound() ? ps_malloc(PH_BYTES) : malloc(PH_BYTES));
  if (!phBuf) return;
  File f = LittleFS.open("/dane/zdjecia/ph_" + String(id) + ".bin", "r");
  if (!f) return;
  if (f.size() == PH_BYTES) {
    uint8_t *p = (uint8_t *)phBuf; size_t got = 0;
    while (got < PH_BYTES) {
      size_t n = f.read(p + got, min((size_t)4096, (size_t)PH_BYTES - got));
      if (n == 0) break;
      got += n;
      if (audioLoopOn) callLoop(audio, 0);
    }
    phOk = (got == PH_BYTES);
  }
  f.close();
  dirtyLogo = true;
}
void phStartLoad(int id) {   // pokaz slajdow: wczytanie w tle (4 KB na obieg petli), zeby nie przycinac napisow na ekranie
  if (!fsOk || id <= 0) return;
  if (!phBuf2) phBuf2 = (uint16_t *)(psramFound() ? ps_malloc(PH_BYTES) : malloc(PH_BYTES));
  if (!phBuf2 || !phBuf) { phSelect(id); return; }
  phLf = LittleFS.open("/dane/zdjecia/ph_" + String(id) + ".bin", "r");
  if (!phLf || phLf.size() != PH_BYTES) { if (phLf) phLf.close(); phAt = millis(); return; }
  phLoading = true; phGot = 0; phLoadId = id; phAt = millis();
}
void phStep() {
  if (!phLoading) return;
  size_t n = phLf.read((uint8_t *)phBuf2 + phGot, min((size_t)4096, (size_t)PH_BYTES - phGot));
  if (n == 0) { phAbort(); phAt = millis(); return; }
  phGot += n;
  if (phGot >= PH_BYTES) {
    phLf.close(); phLoading = false;
    uint16_t *t = phBuf; phBuf = phBuf2; phBuf2 = t;   // zamiana buforow - widoczne zdjecie zmienia sie od razu
    phOk = true; phCurId = phLoadId; phAt = millis(); dirtyLogo = true;
  }
}
void phRefresh() {   // po starcie i po kazdej zmianie listy lub ustawien
  if (phIds.empty()) { phOk = false; phCurId = 0; dirtyLogo = true; return; }
  if (S.phSec == 0 || phIds.size() == 1) { int id = phIds[0]; if (phHas(S.phSel)) id = S.phSel; if (id != phCurId || !phOk) phSelect(id); else dirtyLogo = true; return; }
  if (!phHas(phCurId) || !phOk) phSelect(phIds[0]); else dirtyLogo = true;
}
void phNext() {
  if (phIds.size() < 2) return;
  int cur = 0; for (size_t i = 0; i < phIds.size(); i++) if (phIds[i] == phCurId) cur = i;
  int nx = (cur + 1) % phIds.size();
  if (S.phRand) { do { nx = esp_random() % phIds.size(); } while (nx == cur); }
  phStartLoad(phIds[nx]);
}
void phTick() {   // pokaz slajdow
  if (S.phMode <= 0 || S.phSec <= 0 || phIds.size() < 2 || screen != SCR_MAIN) { phAbort(); return; }
  phStep();
  if (!phLoading && millis() - phAt >= (uint32_t)S.phSec * 1000UL) phNext();
}

// ===================== WLASNE TLO EKRANU =====================
#define BG_BYTES (480 * 320 * 2)
uint16_t *bgCust = nullptr; bool bgActive = false;
void bgLoad() {   // wczytuje /bg_custom.bin do pamieci (PSRAM) i od razu przyciemnia; wolane po starcie i po zmianie tla
  bgActive = false;
  if (!S.bgOn || !fsOk) return;
  File f = LittleFS.open("/dane/tla/bg_custom.bin", "r");
  if (!f) return;
  if (f.size() != BG_BYTES) { f.close(); return; }
  if (!bgCust) bgCust = (uint16_t *)(psramFound() ? ps_malloc(BG_BYTES) : malloc(BG_BYTES));
  if (!bgCust) { f.close(); return; }
  int k = 256 * (100 - constrain(S.bgDim, 0, 90)) / 100;
  uint8_t *p = (uint8_t *)bgCust; size_t got = 0;
  while (got < BG_BYTES) {
    size_t n = f.read(p + got, min((size_t)4096, (size_t)BG_BYTES - got));
    if (n == 0) break;
    uint16_t *q = (uint16_t *)(p + got);
    for (size_t i = 0; i < n / 2; i++) { uint16_t c = q[i]; int r = (((c >> 11) & 31) * k) >> 8, g = (((c >> 5) & 63) * k) >> 8, b = ((c & 31) * k) >> 8; q[i] = (r << 11) | (g << 5) | b; }
    got += n;
    if (audioLoopOn) callLoop(audio, 0);
  }
  f.close();
  bgActive = (got == BG_BYTES);
}

// ===================== GRAFIKA (ui.h + fonts.h) =====================
// ===================== PRZYPOMNIENIA (urodziny) =====================
// Lista w pliku /rem.json (do 30 wpisow: dzien, miesiac, tekst). Napis pokazuje sie w dolnym polu (tryb 8) od S.remDays dni przed terminem
// do dnia wlacznie. Wpisy powtarzaja sie co roku. (Bez sygnalu dzwiekowego - przygaszanie muzyki powodowalo zacinanie.)
struct Rem { uint8_t d, m, ic; int8_t h; int8_t l; uint16_t y; char t[52]; uint8_t mi, kd, aw, off; };   // kd: 0 przypomnienie, 1 odliczanie do daty, 2 dni od daty; aw: odliczanie pokazuj zawsze; off: wpis wylaczony   // ic: rodzaj (0 urodziny,1 spotkanie,2 wizyta,3 rocznica,4 swieto,5 zadanie,6 prezent,7 inne); y: 0 = co roku, inaczej jednorazowo; h: godzina czytania (-1 = po wlaczeniu)
Rem rems[30]; int remN = 0;
static bool remSave();
// ---- swieta (UK i PL) liczone przez radio ----
static void holShift(int y, int m, int d, int off, uint8_t &om, uint8_t &od) { struct tm x = {}; x.tm_year = y - 1900; x.tm_mon = m - 1; x.tm_mday = d + off; x.tm_hour = 12; x.tm_isdst = -1; mktime(&x); om = x.tm_mon + 1; od = x.tm_mday; }
static int holWd(int y, int m, int d) { struct tm x = {}; x.tm_year = y - 1900; x.tm_mon = m - 1; x.tm_mday = d; x.tm_hour = 12; x.tm_isdst = -1; mktime(&x); return x.tm_wday; }
static void holEaster(int y, int &m, int &d) { int a = y % 19, b = y / 100, c = y % 100, dd = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3, h = (19 * a + b - dd - g + 15) % 30, i = c / 4, k = c % 4, l = (32 + 2 * e + 2 * i - h - k) % 7, mm = (a + 11 * h + 22 * l) / 451; m = (h + l - 7 * mm + 114) / 31; d = (h + l - 7 * mm + 114) % 31 + 1; }
static int holGet(int y, bool uk, uint8_t *od, uint8_t *om, const char **on) {   // bez wlasnego typu w parametrach (Arduino generuje prototypy przed definicja struktury)
  int n = 0, em, ed; holEaster(y, em, ed); uint8_t m, d;
  auto add = [&](uint8_t mm, uint8_t dd, const char *nm) { om[n] = mm; od[n] = dd; on[n] = nm; n++; };
  if (uk) {
    int dd = 1, w = holWd(y, 1, 1); if (w == 6) dd = 3; else if (w == 0) dd = 2; add(1, dd, "New Year's Day");
    holShift(y, em, ed, -2, m, d); add(m, d, "Good Friday"); holShift(y, em, ed, 1, m, d); add(m, d, "Easter Monday");
    w = holWd(y, 5, 1); add(5, 1 + ((1 - w + 7) % 7), "Early May Bank Holiday");
    w = holWd(y, 5, 31); add(5, 31 - ((w - 1 + 7) % 7), "Spring Bank Holiday");
    w = holWd(y, 8, 31); add(8, 31 - ((w - 1 + 7) % 7), "Summer Bank Holiday");
    w = holWd(y, 12, 25); add(12, (w == 6 || w == 0) ? 27 : 25, "Christmas Day");
    w = holWd(y, 12, 26); add(12, (w == 6 || w == 0) ? 28 : 26, "Boxing Day");
  } else {
    add(1, 1, "Nowy Rok"); add(1, 6, "Trzech Króli"); add(em, ed, "Wielkanoc"); holShift(y, em, ed, 1, m, d); add(m, d, "Poniedziałek Wielkanocny");
    add(5, 1, "Święto Pracy"); add(5, 3, "Święto 3 Maja"); holShift(y, em, ed, 49, m, d); add(m, d, "Zielone Świątki"); holShift(y, em, ed, 60, m, d); add(m, d, "Boże Ciało");
    add(8, 15, "Wniebowzięcie NMP"); add(11, 1, "Wszystkich Świętych"); add(11, 11, "Święto Niepodległości"); add(12, 24, "Wigilia"); add(12, 25, "Boże Narodzenie"); add(12, 26, "Drugi dzień Świąt");
  }
  return n;
}
static bool holIsName(const char *t) { uint8_t hd[16], hm[16]; const char *hn[16]; for (int u = 0; u < 2; u++) { int n = holGet(2026, u == 0, hd, hm, hn); for (int i = 0; i < n; i++) if (!strcmp(hn[i], t)) return true; } return false; }
void remLoad() {
  remN = 0; String txt = storeLoad("rem"); if (!txt.length()) return;
  JsonDocument d; if (deserializeJson(d, txt) != DeserializationError::Ok || !d.is<JsonArray>()) return;
  for (JsonObject o : d.as<JsonArray>()) {
    if (remN >= 30) break;
    int dd = o["d"] | 0, mm = o["m"] | 0; if (dd < 1 || dd > 31 || mm < 1 || mm > 12) continue;
    Rem &r = rems[remN]; r.d = dd; r.m = mm; r.ic = constrain((int)(o["ic"] | 7), 0, 7); r.h = constrain((int)(o["h"] | -1), -1, 23); r.l = constrain((int)(o["l"] | -1), -1, 30); r.y = (uint16_t)constrain((int)(o["y"] | 0), 0, 2100); r.mi = (uint8_t)constrain((int)(o["mi"] | 0), 0, 59); r.kd = (uint8_t)constrain((int)(o["kd"] | 0), 0, 2); r.aw = (o["aw"] | 0) ? 1 : 0; r.off = (o["off"] | 0) ? 1 : 0;
    strlcpy(r.t, o["t"] | "", sizeof(r.t)); remN++;
  }
  bool ch = false;   // stare wpisy ze swietami (dodawane kiedys z kalendarza) usuwamy - swieta liczy teraz radio
  for (int i = remN - 1; i >= 0; i--) if (rems[i].ic == 4 && !rems[i].kd && holIsName(rems[i].t)) { for (int j = i; j < remN - 1; j++) rems[j] = rems[j + 1]; remN--; ch = true; }
  if (ch) remSave();
}
static bool remSave() {
  JsonDocument d; JsonArray a = d.to<JsonArray>();
  for (int i = 0; i < remN; i++) { JsonObject o = a.add<JsonObject>(); o["d"] = rems[i].d; o["m"] = rems[i].m; o["t"] = rems[i].t; o["ic"] = rems[i].ic; if (rems[i].y) o["y"] = rems[i].y; if (rems[i].h >= 0) o["h"] = rems[i].h; if (rems[i].h >= 0 && rems[i].mi) o["mi"] = rems[i].mi; if (rems[i].kd) o["kd"] = rems[i].kd; if (rems[i].aw) o["aw"] = 1; if (rems[i].off) o["off"] = 1; if (rems[i].l >= 0) o["l"] = rems[i].l; }
  String out; serializeJson(d, out); return storeSave("rem", out);
}
static int remDaysTo(int rd, int rm, int ry, const struct tm &now) {   // za ile dni termin (0 = dzis); jednorazowe po terminie: liczba ujemna
  struct tm a = now; a.tm_hour = 12; a.tm_min = 0; a.tm_sec = 0; a.tm_isdst = -1; time_t t0 = mktime(&a);
  if (ry) { struct tm x = {}; x.tm_year = ry - 1900; x.tm_mon = rm - 1; x.tm_mday = rd; x.tm_hour = 12; x.tm_isdst = -1; return (int)lround(difftime(mktime(&x), t0) / 86400.0); }
  for (int dy = 0; dy < 2; dy++) {
    struct tm x = {}; x.tm_year = now.tm_year + dy; x.tm_mon = rm - 1; x.tm_mday = rd;
    { int yy = x.tm_year + 1900; bool leap = (yy % 4 == 0 && yy % 100 != 0) || yy % 400 == 0; if (rm == 2 && rd == 29 && !leap) x.tm_mday = 28; }   // 29 lutego w roku nieprzestepnym wypada 28 lutego
    x.tm_hour = 12; x.tm_isdst = -1;
    time_t t1 = mktime(&x); int df = (int)lround(difftime(t1, t0) / 86400.0);
    if (df >= 0) return df;
  }
  return 9999;
}
static void remPurge(const struct tm &ti) {   // jednorazowe przypomnienia po terminie znikaja same (dzien po wydarzeniu)
  bool ch = false;
  for (int i = remN - 1; i >= 0; i--) if (rems[i].y && rems[i].kd != 2 && remDaysTo(rems[i].d, rems[i].m, rems[i].y, ti) < 0) { for (int j = i; j < remN - 1; j++) rems[j] = rems[j + 1]; remN--; ch = true; }
  if (ch) remSave();
}
int remAct[30], remActD[30], remActN = 0; uint32_t remAt = 0;
void remRefresh(bool force = false) {   // przelicza, ktore przypomnienia sa teraz aktywne (co 5 s)
  uint32_t n = millis(); if (!force && remAt && n - remAt < 5000) return; remAt = n; remActN = 0;
  struct tm ti; if (!remN || !getLocalTime(&ti, 0) || ti.tm_year <= 100) return;
  for (int i = 0; i < remN; i++) {
    const Rem &r = rems[i]; if (r.off) continue;
    int df = remDaysTo(r.d, r.m, r.y, ti); bool show;
    if (r.kd == 2) show = r.y && df <= 0;   // dni od daty: zawsze, gdy data minela
    else show = df >= 0 && ((r.kd == 1 && r.aw) || df <= (r.l >= 0 ? (int)r.l : (int)S.remDays));
    if (show) { remAct[remActN] = i; remActD[remActN] = df; remActN++; }
  }
}
static String holActive(bool speak) {   // swieta w oknie wyprzedzenia (S.holLead dni): "Za 2 dni: Boxing Day"
  struct tm ti; String out; if ((!S.holUK && !S.holPL) || !getLocalTime(&ti, 0) || ti.tm_year <= 100) return out;
  uint8_t hd[16], hm[16]; const char *hn[16];
  for (int u = 0; u < 2; u++) {
    if (u == 0 ? !S.holUK : !S.holPL) continue;
    for (int y = ti.tm_year + 1900; y <= ti.tm_year + 1901; y++) { int n = holGet(y, u == 0, hd, hm, hn); for (int i = 0; i < n; i++) { int df = remDaysTo(hd[i], hm[i], y, ti); if (df < 0 || df > S.holLead) continue;
      if (out.length()) out += speak ? ". " : " / ";
      out += df == 0 ? String(speak ? "Dzisiaj: " : "Dziś: ") : (df == 1 ? String("Jutro: ") : String("Za ") + String(df) + " dni: "); out += hn[i]; } }
  }
  return out;
}
String remText() {   // napis do dolnego pola (pusty, gdy nic nie jest aktywne); kilka aktywnych = jeden ciagly pasek przewijany bez przerwy
  remRefresh();
  static String hsC; static uint32_t hsAt = 0;   // swieta liczone co 5 s (wolane przy kazdym odswiezeniu ekranu, a liczenie to kilkadziesiat mktime)
  if (!hsAt || millis() - hsAt > 5000) { hsC = holActive(false); hsAt = millis() | 1; }
  String hs = hsC; if (!remActN) return hs;
  String out;
  for (int k = 0; k < remActN; k++) {
    int df = remActD[k];
    String p = df == 0 ? String("Dziś: ") : (df == 1 ? String("Jutro: ") : String("Za ") + String(df) + " dni: ");
    if (k) out += " / ";
    if (rems[remAct[k]].kd == 2) { int n = -df; out += String(rems[remAct[k]].t) + ": " + n + (n == 1 ? " dzień" : " dni"); }   // dni od daty
    else out += p + rems[remAct[k]].t;
  }
  if (hs.length()) out += " / " + hs;
  return out;
}
String holidayText() {   // najblizsze swieto (UK/PL, wlaczone); pusty, gdy oba wylaczone
  struct tm ti; if ((!S.holUK && !S.holPL) || !getLocalTime(&ti, 0) || ti.tm_year <= 100) return String("");
  uint8_t hd[16], hm[16]; const char *hn[16]; int bd = 9999; const char *bn = nullptr;
  for (int u = 0; u < 2; u++) { if (u == 0 ? !S.holUK : !S.holPL) continue;
    for (int y = ti.tm_year + 1900; y <= ti.tm_year + 1901; y++) { int n = holGet(y, u == 0, hd, hm, hn); for (int i = 0; i < n; i++) { int df = remDaysTo(hd[i], hm[i], y, ti); if (df >= 0 && df < bd) { bd = df; bn = hn[i]; } } } }
  if (!bn) return String("");
  String p = bd == 0 ? String("Dziś: ") : (bd == 1 ? String("Jutro: ") : String("Za ") + String(bd) + " dni: ");
  return p + bn;
}
#include "ui.h"


// ===================== OKLADKA ALBUMU =====================
// Co 2,5 s sprawdza, czy zmienil sie wykonawca/tytul; wtedy szuka okladki (iTunes Search, bez klucza), pobiera mala miniature JPEG i rozpakowuje ja do pamieci.
static void coverTask(void *) {
  String lastKey;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(2500));
    if (!coverWanted || covJob || WiFi.status() != WL_CONNECTED) continue;
    char ca[140], ct[140]; portENTER_CRITICAL(&covMux); memcpy(ca, covArt, sizeof(ca)); memcpy(ct, covTit, sizeof(ct)); portEXIT_CRITICAL(&covMux);
    String a = ca, t = ct, key = a + "|" + t; if (key == lastKey) continue; lastKey = key;
    if (!a.length() || !t.length()) { covJob = 2; continue; }
    bool got = false;
    { JsonDocument d; String u = "https://itunes.apple.com/search?media=music&entity=song&limit=1&term=" + urlEnc(a + " " + t);
      if (httpJson(u, d, true)) {
        String au = String((const char *)(d["results"][0]["artworkUrl100"] | ""));
        if (au.length() > 10) {
          HTTPClient h; h.setTimeout(8000); WiFiClientSecure cs; cs.setInsecure();
          if (h.begin(cs, au)) {
            int code = h.GET(), len = h.getSize();
            if (code == 200 && len > 200 && len <= 60000) {
              uint8_t *buf = (uint8_t *)allocBuf(len);
              if (buf) {
                WiFiClient *st = h.getStreamPtr(); int n = 0; uint32_t t0 = millis();
                while (n < len && millis() - t0 < 8000 && h.connected()) { int av = st->available(); if (av > 0) n += st->readBytes(buf + n, min(av, len - n)); else vTaskDelay(pdMS_TO_TICKS(5)); }
                if (n == len) {
                  int w = 0, hh = 0; uint16_t *img = custJpgMem(buf, len, w, hh);
                  if (img && w == hh) { covNew = img; covNewW = w; covJob = 1; got = true; }
                  else if (img) free(img);
                }
                free(buf);
              }
            }
            h.end();
          }
        }
      }
    }
    if (!got) covJob = 2;   // brak okladki: pokaz logo stacji
  }
}

// ===================== CZYTANIE PRZYPOMNIEN NA GLOS =====================
// Wycisza stacje, czyta tekst glosem Google (biblioteka audio), potem wraca do tej samej stacji.
static void remSpeakGo(const String &txt) {
  if (!txt.length() || WiFi.status() != WL_CONNECTED) return;
  String t = txt.substring(0, 180);
  audio.stopSong(); audio.connecttospeech(t.c_str(), "pl");
  remSpeakBusy = true; remSpeakStart = millis(); Serial.printf("czytam: %s\n", t.c_str());
}
static void remSpeakNow(const String &txt) {
  if (!txt.length() || WiFi.status() != WL_CONNECTED) return;
  if (!audio.isRunning() || muted || S.vol == 0) { remSpeakGo(txt); return; }
  remPre = true; remPreAt = millis(); remPreTxt = txt;
}
static String remSpeakText(int hour, int minute = 0) {   // przypomnienia do przeczytania: w dniu wydarzenia albo (gdy wpis ma wyprzedzenie l) od l dni wczesniej; hour = -1: wpisy bez ustawionej godziny
  struct tm ti; if (!getLocalTime(&ti, 0) || ti.tm_year <= 100) return String("");
  String out;
  for (int i = 0; i < remN; i++) {
    if (rems[i].off || rems[i].kd == 2 || !((S.remSp >> rems[i].ic) & 1)) continue;
    if (hour < 0 ? rems[i].h >= 0 : (rems[i].h != hour || rems[i].mi != minute)) continue;
    int df = remDaysTo(rems[i].d, rems[i].m, rems[i].y, ti), lead = rems[i].l > 0 ? rems[i].l : 0;
    if (df < 0 || df > lead) continue;
    if (out.length()) out += ". ";
    out += df == 0 ? String("Dzisiaj: ") : (df == 1 ? String("Jutro: ") : String("Za ") + String(df) + " dni: ");
    out += rems[i].t;
  }
  if (hour < 0 && ((S.remSp >> 4) & 1)) { String hs = holActive(true); if (hs.length()) { if (out.length()) out += ". "; out += hs; } }
  return out;
}
static void remSpeakTick() {
  if (remPre) {   // 1,2 s plynnego wyciszania, potem odczyt
    uint32_t d = millis() - remPreAt;
    if (d >= 1200) { remPre = false; audio.setVolume(targetVol()); remSpeakGo(remPreTxt); }
    else { float k = 1.0f - d / 1200.0f; audio.setVolume((int)(targetVol() * k * k + 0.5f)); }
    return;
  }
  if (remSpeakBusy) {
    if ((millis() - remSpeakStart > 4000 && !audio.isRunning()) || millis() - remSpeakStart > 60000) {
      remSpeakBusy = false; if (playingSt >= 0 && !paused) startStation(playingSt);
    }
    return;
  }
  struct tm ti; if (!getLocalTime(&ti, 0) || ti.tm_year <= 100) return;
  if (remTestNow) { remTestNow = false; String t = remSpeakText(-1); remSpeakNow(t.length() ? t : String("To jest próba czytania przypomnień.")); return; }
  int today = ti.tm_year * 400 + ti.tm_yday;
  if (remSpeakDay != today) { bool first = remSpeakDay < 0; remSpeakDay = today; remPurge(ti); remRefresh(true); dirtyBottom = true; if (!first && S.remSpeak) { String t = remSpeakText(-1); if (t.length()) { remSpeakNow(t); return; } } }
  if (!S.remSpeak) return;
  if (!remBootDone && millis() > (uint32_t)S.remMin * 60000UL) { remBootDone = true; String t = remSpeakText(-1); if (t.length()) { remSpeakNow(t); return; } }
  { int key = ti.tm_hour * 60 + ti.tm_min; if (key != remLastHour) { remLastHour = key; String t = remSpeakText(ti.tm_hour, ti.tm_min); if (t.length()) remSpeakNow(t); } }   // czytanie co minute o ustawionej godzinie i minucie (domyslnie pelna godzina)
}
// przytrzymanie gałki stacji 5 s: ekran standardowy <-> wlasny (wybor zapamietany w pliku ekranu)
static void scrSetOn(bool on, int page) {   // page: 0 = bez zmiany strony; wybor "wlaczone" zapamietany w pliku ekranu
  if (on && !cAny) return;
  bool ch = (on != cOn); cOn = on;
  if (cPgOk(page)) { if (page != cPage) { cPage = page; if (!ch && on) cRedraw = true; } } else if (ch && on) cPage = 1;
  if (ch) nvSave("scron", cOn ? "1" : "0");   // tylko mala wartosc (wczesniej przepisywany byl caly plik ekranu)
  if (ch && on) cPgUntil = millis() + 5000;   // po wejsciu na wlasny ekran galka kreci stronami przez 5 s
  if (ch && screen == SCR_MAIN && !listOn) drawMainStatic();
}
static void scrToggle() { scrSetOn(!cOn, 0); }
static void scrRot(bool on, int page) {   // obieg gałką przez ekran standardowy (bez zapisu)
  if (on && !cAny) return;
  bool ch = (on != cOn); cOn = on;
  if (on) { cPage = (uint8_t)constrain(page, 1, (int)cPages); cRedraw = true; cPgUntil = millis() + 5000; }
  if (ch && screen == SCR_MAIN && !listOn) drawMainStatic();
}

// ===================== OBSLUGA WEJSC =====================
static bool listPend = false; static uint32_t listDrawAt = 0;   // lista stacji: rysowanie co najwyzej co ~35 ms, ostatni stan zawsze dorysowany
void stepStation(int d) {
  int n = colCount(); if (n == 0) return;
  curIdx = ((curIdx + d) % n + n) % n;
  pendingSt = colStation(curIdx); pendingAt = millis();
  previewName = stations[pendingSt].name;
  if (!S.stList) { loadLogo(stations[pendingSt].id); dirtyLogo = dirtyBottom = true; }   // przy liscie logo wczytuje sie dopiero przy starcie stacji (bez zacinania)
  if (S.stList) listPend = true;   // opcjonalna lista stacji z zaznaczeniem (ustawienie w panelu WWW); rysuje ja handleInputs
}
void nextCollection() {
  curCol = (curCol + 1) % cols.size(); curIdx = 0;
  pendingSt = colStation(0); pendingAt = millis();
  if (pendingSt >= 0) { previewName = stations[pendingSt].name; loadLogo(stations[pendingSt].id); }
  dirtyLogo = dirtyBottom = true;
}
void prevCollection() {
  curCol = (curCol + cols.size() - 1) % cols.size(); curIdx = 0;
  pendingSt = colStation(0); pendingAt = millis();
  if (pendingSt >= 0) { previewName = stations[pendingSt].name; loadLogo(stations[pendingSt].id); }
  dirtyLogo = dirtyBottom = true;
}
// ---- gałki na własnym ekranie (v2.68): obrót lewo/prawo, klik, wielokrotny klik, przytrzymanie, długie przytrzymanie
static bool gOn() { return (custOn() || (cStdRot && cAny && !cOn)) && screen == SCR_MAIN; }   // gałki z kreatora dzialaja tez na ekranie standardowym, gdy jest on w obiegu
static uint8_t gCode(int k, int g) {
  uint8_t a = cGa[k][g]; if (a) return a;
  static const uint8_t DF[2][6] = {{3, 2, 13, 1, 14, 1}, {5, 4, 16, 1, 15, 17}};   // domyslne: glosnosc / stacje, mute / korektor, pogoda / info, 5 s = zmiana ekranu
  return DF[k][g];
}
static void gDo(uint8_t a) {
  switch (a) {
    case 2: case 3: S.vol = constrain(S.vol + (a == 2 ? 2 : -2), 0, 100); if (muted) muted = false; applyVolume(); dirtyVol = true; markSettings(); break;
    case 4: stepStation(1); break;
    case 5: stepStation(-1); break;
    case 6: custPage(1); break;
    case 7: custPage(-1); break;
    case 8: custPage(0); break;
    case 9: if (cols.size()) nextCollection(); break;
    case 10: if (cols.size()) prevCollection(); break;
    case 11: case 12: S.bright = constrain(S.bright + (a == 11 ? 15 : -15), 10, 255); ledcWrite(BRIGHTNESS_PIN, S.bright); markSettings(); break;
    case 13: muted = !muted; applyVolume(); dirtyVol = true; break;
    case 14: openWx(); break;
    case 15: openInfo(); break;
    case 16: openEq(); break;
    case 17: scrToggle(); break;
    default: break;
  }
}
static void gRot(int k, int d) { for (int i = 0; i < abs(d); i++) gDo(gCode(k, d > 0 ? 1 : 0)); }
struct GS { bool dn = false, h2 = false; uint32_t tDn = 0, tUp = 0; uint8_t clk = 0; };
static GS gst[2];
static void gBtn(int k) {
  Btn &b = k ? btn2 : btn1;
  GS &g = gst[k]; uint32_t n = millis(); bool st = b.stable; bool multiOn = gCode(k, 3) != 1;
  if (st && !g.dn) { g.dn = true; g.h2 = false; g.tDn = n; return; }
  if (st && g.dn) { if (!g.h2 && n - g.tDn >= cGt2[k]) { g.h2 = true; g.clk = 0; gDo(gCode(k, 5)); } return; }
  if (!st && g.dn) {
    g.dn = false; if (g.h2) return;
    if (n - g.tDn >= cGt1[k]) { g.clk = 0; gDo(gCode(k, 4)); return; }
    g.clk++; g.tUp = n; if (!multiOn) { g.clk = 0; gDo(gCode(k, 2)); }
    return;
  }
  if (!g.dn && g.clk && n - g.tUp > 450) { uint8_t c = g.clk; g.clk = 0; gDo(gCode(k, c >= cGn[k] ? 3 : 2)); }
}
static void gIdle() { for (int k = 0; k < 2; k++) { gst[k].clk = 0; gst[k].dn = (k ? btn2 : btn1).stable; gst[k].h2 = gst[k].dn; } }
void handleInputs() {
  fadeTick();
  const bool gon = gOn();
  int d1 = encDelta(e1);
  if (gon && d1) { gRot(0, d1); d1 = 0; }
  if (d1 && screen != SCR_WEATHER) { S.vol = constrain(S.vol + d1 * 2, 0, 100); if (muted) muted = false; applyVolume(); dirtyVol = true; markSettings(); }
  BtnEv b1 = btn1.update();
  int d2 = encDelta(e2); BtnEv b2 = btn2.update();
  if (gon) { gBtn(0); gBtn(1); b1 = b2 = BTN_NONE; if (d2) { gRot(1, d2); d2 = 0; } }
  else { gIdle(); if (b2 == BTN_VLONG) { if (screen == SCR_MAIN) scrToggle(); b2 = BTN_NONE; } }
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
  if (listPend && millis() - listDrawAt >= 35) { listPend = false; showStationList(); listDrawAt = millis(); }   // plynne przewijanie: szybkie obroty nie kolejkuja pelnych przerysowan
  if (pendingSt >= 0 && !listPend && millis() - pendingAt > (S.stList ? 1100 : 600)) {
    startStation(pendingSt);
    if (listOn) { listAt = millis(); }   // laczenie ze stacja moze trwac dlugo: lista nie ma znikac w trakcie, bo kolejny obrot od razu by ja otwieral od nowa
  }   // z lista dluzej, zeby mozna bylo przewijac dalej, gdy gra dotychczasowa stacja
  // jesli stacja nie zagrala w 15 s: ponow probe; przy adresie https co druga proba idzie przez http (lzejsze dla ESP32)
  if (audio.isRunning()) failTries = 0;
  if (playingSt >= 0 && !paused && !remSpeakBusy && pendingSt < 0 && WiFi.status() == WL_CONNECTED && !audio.isRunning() && millis() - startedAt > 15000) {
    retryN++;
    if (WiFi.status() == WL_CONNECTED) failTries++; else failTries = 0;   // bez sieci nie przeskakujemy po liscie
    if (failTries >= 2) {   // 2 proby po 15 s bez dzwieku: przelacz na nastepna stacje z tej kolekcji
      int nx = nextSameCol(playingSt);
      if (nx >= 0) {
        Serial.printf("stacja '%s' nie gra - przelaczam na '%s'\n", stations[playingSt].name.c_str(), stations[nx].name.c_str());
        selectById(stations[nx].id);
        strlcpy(audioMsg, "stacja niedostępna – przełączono na następną", sizeof(audioMsg));
        return;
      }
    }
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
  uiTask = xTaskGetCurrentTaskHandle();
  pinMode(BRIGHTNESS_PIN, OUTPUT); digitalWrite(BRIGHTNESS_PIN, LOW);   // podswietlenie wylaczone, dopoki nie ma logo (brak bialego bloku)
  bootT0 = millis();
  Serial.begin(115200);
  fsOk = LittleFS.begin(true);
  Serial.printf("LittleFS: %s\n", fsOk ? "OK" : "BLAD (brak partycji plikow?)");
  migrateFiles(); nvTidy();
  loadSettings(); buildThemes(); layoutDefaults(); layoutLoad(); custLoad(); remLoad();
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
  phLoadList(); phRefresh(); bgLoad();
  hookAudio<Audio>(0);
  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  if (trySteps(audio, 100, 0)) volMax = 100;   // 100 stopni glosnosci, jesli biblioteka to potrafi
  enableSpectrum(audio, 0);                     // widmo z biblioteki + wolniejsze plynne zmiany glosnosci
  applyVolume(); applyEq();
  setupWeb();
  xTaskCreatePinnedToCore(weatherTask, "weather", 20480, nullptr, 1, nullptr, 0);
  xTaskCreatePinnedToCore(coverTask, "cover", 20480, nullptr, 1, nullptr, 0);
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
  if (otaState == 1) { web.handleClient(); delay(10); return; }   // podczas aktualizacji z GitHuba nie rysujemy i nie obslugujemy gałek (stabilne pobieranie)
  // Niektore wersje biblioteki audio wymagaja wywolywania audio.loop(); wykrywamy to sami:
  // jesli polaczono, a bufor jest pusty po 12 s, wlaczamy audio.loop().
  if (!audioLoopOn && playingSt >= 0 && audio.isRunning() && millis() - startedAt > 12000 && audio.inBufferFilled() == 0) {
    audioLoopOn = true;
    strlcpy(audioMsg, "bufor pusty - włączono audio.loop()", sizeof(audioMsg));
    Serial.println("audio: bufor pusty po 12 s - wlaczam audio.loop()");
  }
  if (audioLoopOn) callLoop(audio, 0);
  web.handleClient();
  covSwap(); wifiTick();
  handleInputs();
  remSpeakTick();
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
