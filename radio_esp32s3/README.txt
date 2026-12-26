DarkNeon V2 by Haczek (c) 2026 - wszelkie prawa zastrzezone, patrz LICENSE.txt

RADIO INTERNETOWE ESP32-S3 - instalacja (Arduino IDE)

1) Rozpakuj ten folder (radio_esp32s3) np. na Pulpit. Nazwa folderu musi pozostac radio_esp32s3.
2) Otworz radio_esp32s3.ino w Arduino IDE. Wszystkie pliki w folderze (ui.h, web.h, fonts.h, audiohook.h, StartLogo.h) wczytaja sie same.
3) Biblioteki (Menedzer bibliotek): GFX Library for Arduino, ArduinoJson 7.x.
   ESP32-audioI2S (schreibfaul1): dodaj z GitHuba jako ZIP (Szkic -> Dolacz biblioteke -> Dodaj biblioteke .ZIP).
4) Narzedzia: ESP32S3 Dev Module, PSRAM: OPI (lub QSPI), Flash Size: 4MB (lub wg modulu),
   Partition Scheme: Huge APP (3MB No OTA/1MB SPIFFS), Upload Speed: 921600.
   Przy pierwszym wgraniu po zmianie partycji wlacz "Erase All Flash Before Sketch Upload", potem wylacz.
5) Pierwsze uruchomienie: radio utworzy siec RadioSetup -> polacz sie i wejdz na 192.168.4.1, wpisz dane Wi-Fi.
6) Panel WWW: adres IP z ekranu Ustawienia (przytrzymaj galke stacji) lub http://radio.local

Logo startowe: plik StartLogo.h (480x320, RGB565). START_LOGO_MS to czas wyswietlania w milisekundach.

UKLAD (nowe): strona WWW > zakladka "Uklad" - przeciaganie elementow ekranu glownego na zywo, rozmiar tekstu (A-/A+), obłok w tle; "Zapisz uklad" zapamietuje na stale.
Ikony pogody: WxIcons.h (gotowe ikony 78x60 skalowane do 62x48).
Tlo: BgPhoto.h (zdjecie 480x320 (wymaga partitions.csv)) na ekranie glownym i pogody; korektor i ustawienia maja tlo proceduralne.

PARTYCJE (flash 16 MB): plik partitions.csv obok .ino -> program do 8 MB, pliki (LittleFS) ok. 7,9 MB. Ustaw Flash Size: 16MB (128Mb).

EDYTOR UKLADU (strona WWW, zakladka "Uklad"): kazdy napis, ikona i linia ma wlasna pozycje, rozmiar (A-/A+), grubosc (zwykla/pogrubiona) i przelacznik widocznosci.
Profile ukladu (do 4), reset elementu, reset calosci. Kolory na stronie sa pogrupowane. Tlo strony WWW: zdjecie (WebBg.h).
Cyfry godziny i temperatury maja rozmiar do 34 pkt, pozostale napisy do 22 pkt.

ZMIANA: dlugie przytrzymanie galki stacji otwiera ekran Ustawienia (nastepna kolekcja zostala wylaczona z enkodera).

LISTA STACJI: numerowana (1., 2., ...), stale kolumny numerow i nazw; okienko miesci sie w polu pierscienia, wiec po zamknieciu odswiezany jest tylko srodek ekranu.
GLOSNOSC: po zmianie stacji dzwiek narasta od ciszy do ustawionej glosnosci (okolo 1 s), bez "strzalu" na poczatku strumienia.
EQUALIZER: slupki reaguja na muzyke (FFT 512 z probek odtwarzacza). Strona WWW -> System -> "Equalizer" pokazuje, czy dziala z muzyki, czy zostala dawna animacja.

POGODA 7 DNI: przytrzymaj galke glosnosci. Na tym ekranie jej obrot wybiera dzien (pokazuja sie szczegoly: temperatura odczuwalna, opady, wiatr i porywy, UV, wschod i zachod slonca), klik wraca do widoku 7 dni, kolejny klik do radia. Po 10 s bez ruchu radio wraca do glownego ekranu.

LISTA STACJI (v2): caly ekran, 8 wierszy, numery 1., 2., ... w stalej kolumnie, trojkat przy stacji, ktora gra. Dotychczasowa stacja gra podczas przewijania; nowa startuje 1,1 s po ostatnim ruchu galki (bez listy 0,6 s), lista znika po 1,8 s.
EQUALIZER: widmo z wbudowanego analizatora biblioteki (15 pasm -> 12 slupkow); gdy go brak - dawna animacja. Strona WWW -> System -> Equalizer pokazuje tryb.
GLOS: wyciszenie przetwornika na czas laczenia i plynne odciszenie przez biblioteke; 100 stopni glosnosci, jesli biblioteka potrafi setVolumeSteps.

--- Panel WWW (nowy wyglad) ---
Ekran startowy panelu: kafelki (Szukaj, Moje stacje, Korektor, Pogoda, Wyglad, Wi-Fi, Uklad, System) + lista stacji.
Lista stacji nie odswieza sie: przewija sie tylko do grajacej stacji (LIVE ze strzalka), klik = wlacz stacje.
Logo: przycisk "Logo" przy stacji otwiera okno: plik/zdjecie, adres URL, wyszukiwanie w bazie + suwak rozmiaru.
Na ekranie radia lista stacji jest skladana w pamieci i rysowana naraz (bez migania), z oznaczeniem LIVE.

--- Panel WWW v3 ---
Podmenu w kafelkach (Wyglad, System), motywy strony (Neon, Dark Neon PC, Odwrocony, Synthwave),
gotowe motywy radia (Aktualny / Dark Neon PC), wyglad listy stacji (kolory, zapis w przegladarce),
pola kolorow z kodem HEX oraz przyciskami kopiuj/wklej, opcja "jeden kolor dla formatu i bitrate".
Ekran radia: powrot z listy stacji jest szybki (warstwa statyczna w buforze PSRAM).

--- Panel WWW v4 ---
Ekran glowny: lista stacji + wyszukiwarka + stały panel odtwarzacza (glosnosc, korektor, poprzednia/nastepna, wycisz).
Motywy strony: Neon, Dark Neon PC, Synthwave. Motyw i wyglad listy zapisuja sie w radiu (/api/webui) - te same na kazdym urzadzeniu.
Dodanie stacji z wyszukiwarki od razu pobiera logo (kilka zrodel, z serwerem posredniczacym).

--- v5 ---
Panel WWW: stale kafelki funkcji u gory, 3 kolumny (odtwarzacz / lista / szukaj), przewijanie tylko w okienkach,
naglowek z godzina, dniem, IP, miastem i temperatura, obramowki z przejsciem niebieski-pomaranczowy (na przemian),
Moje stacje z logo i przewijaniem w okienku, lista sieci Wi-Fi z ikona zasiegu,
okno logo: przesuwanie obrazu, wybor koloru tla, komunikaty na wierzchu.
Ekran radia: lista stacji ma wlasne kolory (panel WWW -> Wyglad -> Kolory radia -> "Lista stacji").

--- v6 ---
Panel WWW: listy stacji i wyniki szukania przewijaja sie w okienku, odtwarzacz z plyta i equalizerem (ozdobnym),
kafelek pogody z odswiezaniem, naglowek: zegar/data/IP/pogoda na srodku + menu motywow po prawej (napisy z neonowym przejsciem),
przygaszone obramowki, Moje stacje: przeciaganie wierszy uchwytem, Status w 2 kolumnach, Uklad: podglad po lewej i panel po prawej,
przycisk resetu starych kolorow listy (Wyglad -> Gotowe motywy radia).

--- v7 ---
Panel WWW -> Pogoda: mapa (Leaflet + OpenStreetMap, wymaga internetu w przegladarce). Klik na mapie ustawia wspolrzedne,
nazwa miejscowosci pobierana z Nominatim i wpisywana w "Nazwa wyswietlana" (mozna zmienic recznie). Wyniki szukania maja pinezki na mapie.

--- v8 ---
Podglad ekranu radia na zywo: ui.h odbija kazde rysowanie do bufora mirCv (PSRAM, 300 KB), web.h /api/screen oddaje go jako RGB565,
panel WWW -> Wyglad -> "Podglad na zywo" (odswiezanie ok. 1,2 s, przycisk zapisu PNG). Gdyby brakowalo pamieci, podglad sie po prostu nie wlaczy.

--- v9 ---
Panel WWW: Pogoda w dwoch kolumnach (pola | wyszukiwanie + mapa) bez przewijania strony; pogoda przeniesiona do naglowka (ikona odswiezania);
Wyglad: podglad radia na zywo stale po lewej (z jasnoscia), kolory/motywy po prawej, usuniety kafelek "Motyw strony";
System -> Status mniejsza czcionka; nizsze belki wynikow wyszukiwania; usuniete stare czerwone kolory listy stacji na stronie.

--- v10 ---
Panel WWW: przycisk w odtwarzaczu = wyciszenie (strumien dalej plynie); wyszukiwanie stacji bez limitu wynikow; usuniete kolekcje i strzalki
w "Moje stacje" (zostalo przeciaganie); usunieta reczna pogoda i reczny wybor strefy czasowej (strefa z wspolrzednych przez Open-Meteo);
mapa w stylu jasnym (CARTO Voyager); jasnosc zmieniana na zywo (/api/bright); naglowek: stacja + kb/s, wieksza pogoda;
System: bez "Pogoda i restart", restart w Wi-Fi; podglad na zywo: polowa rozdzielczosci (240x160), ruchome elementy odbijane tylko w oknie 1,6 s po zapytaniu,
dzieki czemu podglad nie przerywa dzwieku. /api/now: codec, kbps. UWAGA: kod radia (ui.h, web.h) nieskompilowany przeze mnie.

--- v11 ---
Projektant ekranu (etap 1): panel WWW -> kafelek "Projektant". Elementy: prostokat (z zaokragleniem; kolo = kwadrat z r = w/2), linia, napis,
pola z danymi (godzina, data, stacja, tytul, pogoda, glosnosc, Wi-Fi, format/bitrate). Przeciaganie myszka, uchwyt rozmiaru, cofnij/ponow,
eksport/import pliku JSON. Uklad zapisuje sie w pamieci radia (klucz "scr", /api/scr); po zaznaczeniu "Uzywaj wlasnego ekranu" radio rysuje
ekran glowny z tego ukladu (silnik w ui.h: custLoad/custDraw/custTick). Wylaczenie opcji przywraca wbudowany ekran. Ekran pogody i korektor bez zmian.

v12 (panel WWW + miekki start glosnosci)
- Wyszukiwarka stacji: puste pole = wszystkie stacje z wybranego kraju/swiata, ladowane partiami bez limitu; zmiana kraju od razu szuka.
- Podglad radia w pelnej rozdzielczosci 480x320; mapa znow na kafelkach OpenStreetMap.
- Usunieto: pogode pod data w naglowku, wspolny kolor formatu/bitrate (kolory w Kolory radia > Dolne pola), pasek przewijania w edytorze ukladu.
- "Zapisz ustawienia" w Wyglad przeniesione do gory. 8 nowych motywow strony oraz 8 motywow radia (mozna usuwac przyciskiem X).
- Firmware: po zmianie stacji cisza 0,35 s po zapelnieniu bufora, potem narastanie glosnosci przez 1,2 s.

v13
- Panel: osobne przyciski Pauza (prawdziwe zatrzymanie strumienia, /api/ctl {"pause":true/false}) i Wycisz. Firmware: zmienna paused, wznowienie = ponowne polaczenie ze stacja.
- Lista stacji: naprawiony uklad grajacej stacji (LIVE z migajaca czerwona kropka po prawej), spokojniejsze przewijanie.
- Podglad stacji w wyszukiwarce: przycisk Play zmienia sie w Pauze i zatrzymuje odsluch.
- Usunieto kafelek Projektant z panelu. Menu motywow w naglowku jest kompaktowe i przewijane.
- Nowy staly motyw radia "Dark Neon (glowny)" w Wyglad > Gotowe motywy.

v14
- Motywy: usunieto "Dark Neon PC" (strona i radio) oraz "Aktualny (Twoj)"; motyw strony "Neon" nazywa sie teraz "Dark Neon".
- Lista stacji na ekranie radia: kreska przed stacja nr 1 (granica miedzy ostatnia a pierwsza stacja).

v15
- Moje stacje: przyciski "Zapisz liste stacji" (plik .json na komputerze) i "Wczytaj liste stacji" (zastap lub dopisz).
- Wyglad: zakladki Kolory radia / Gotowe motywy pod podgladem radia (lewa kolumna), edytor kolorow wyzej i drobniejszy; odswiezanie podgladu domyslnie wylaczone.
- Ekran radia: srodkowa pastylka NA ZYWO o 10 px wyzej, antena z napisem 4 px nizej wewnatrz pastylki.

v16
- Podglad na zywo: radio odbija wszystkie elementy zawsze (zegar, antena NA ZYWO, korektor) - bez okienek czasowych; panel odswieza co 2 s (bez drugiego pobrania), limit czasu 7 s zeby nie zawieszal sie.
- Wyglad: zakladki Kolory radia / Gotowe motywy nad podgladem radia.

v16b
- Motyw "Dark Neon (glowny)": zaktualizowane kolory formatu strumienia i bitrate (ff8800).

v17
- Wyglad > edytor kolorow: przywrocony uklad z v14 (dwie kolumny, nazwa nad polem), tylko nieco mniejsze napisy, pola i ikony.

v18 (telefon)
- Panel WWW na waskich ekranach (do 700 px): kompaktowy naglowek, pasek zakladek przewijany palcem, mniejsze karty i przyciski, wiersze stacji w trzech liniach, menu motywow na pelna szerokosc. Zmiany tylko w @media(max-width:700px) - komputer bez zmian.

v19 (telefon, cd.)
- Moje stacje na telefonie: bez pola adresu (tylko logo, nazwa, przyciski), wieksze pola i odstepy.
- Menu motywow nad paskiem zakladek (z-index naglowka). Wieksze przyciski dotykowe, luzniejsze karty. Tylko ekrany do 700 px.

v20
- Panel > Pogoda: przycisk "Aktualizuj czas teraz" (POST /api/time); wybor miejsca na mapie lub z listy wyszukiwania ustawia tez strefe czasowa (tabela stref + obliczenie z przegladarki).
- Panel > System > Aktualizacja: sprawdzanie najnowszego wydania na GitHubie (domyslnie haczek14/DarkNeon-Radio, do zmiany w polu), pobranie i instalacja firmware.bin, albo wgranie pliku .bin z komputera. Pasek postepu.
- Nowa partitions.csv: app0 + app1 po 5 MB (OTA), spiffs ~5,9 MB. WYMAGA JEDNORAZOWEGO wgrania kablem (kasuje stacje i ustawienia - najpierw zapisz liste stacji i wyglad).
- FW_VERSION w .ino (numer wersji porownywany z tagiem wydania).
- "Zapisz wyglad" / "Wczytaj wyglad": plik zawiera teraz tez wyglad strony i wlasny ekran; bez stacji i bez hasla Wi-Fi.
- Folder strona_instalacyjna (osobno): strona "Zainstaluj" dla GitHub Pages + README_INSTALACJA.txt.
- Nie kompilowane i nie testowane na sprzecie przez autora paczki.
- v20 zawiera tez obrot ekranu o 180 stopni z v19.1 (Wyglad > Jasnosc i lista).
