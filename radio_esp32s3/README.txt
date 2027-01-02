DarkNeon V2 by Haczek (c) 2026 - wszelkie prawa zastrzezone, patrz LICENSE.txt

RADIO INTERNETOWE ESP32-S3 - instalacja (Arduino IDE)

1) Rozpakuj ten folder (radio_esp32s3) np. na Pulpit. Nazwa folderu musi pozostac radio_esp32s3.
2) Otworz radio_esp32s3.ino w Arduino IDE. Wszystkie pliki w folderze (ui.h, web.h, fonts.h, audiohook.h, StartLogo.h) wczytaja sie same.
3) Biblioteki: GFX Library for Arduino, ArduinoJson 7.x, JPEGDEC (Menedzer bibliotek) oraz ESP32-audioI2S 4.0.x (schreibfaul1, z GitHuba jako ZIP:
   Szkic -> Dolacz biblioteke -> Dodaj biblioteke .ZIP). Rdzen esp32 3.3.x.
4) Narzedzia: ESP32S3 Dev Module, PSRAM: OPI PSRAM, Flash Size: 16MB (128Mb), Partition Scheme: Custom (plik partitions.csv ze szkicu), Upload Speed: 921600.
   Przy pierwszym wgraniu po zmianie partycji wlacz "Erase All Flash Before Sketch Upload", potem wylacz.
5) Pierwsze uruchomienie: radio utworzy siec RadioSetup -> polacz sie i wejdz na 192.168.4.1, wpisz dane Wi-Fi.
6) Panel WWW: adres IP z ekranu Ustawienia (przytrzymaj galke stacji) lub http://radio.local

Logo startowe: plik StartLogo.h (480x320, RGB565). START_LOGO_MS to czas wyswietlania w milisekundach.

UKLAD (nowe): strona WWW > zakladka "Uklad" - przeciaganie elementow ekranu glownego na zywo, rozmiar tekstu (A-/A+), obłok w tle; "Zapisz uklad" zapamietuje na stale.
Ikony pogody: WxIcons.h (gotowe ikony 78x60 skalowane do 62x48).
Tlo: BgPhoto.h (zdjecie 480x320 (wymaga partitions.csv)) na ekranie glownym i pogody; korektor i ustawienia maja tlo proceduralne.

PARTYCJE (flash 16 MB): plik partitions.csv obok .ino -> dwa programy po 6,5 MB (aktualizacje), pliki (LittleFS) ok. 2,9 MB. Ustaw Flash Size: 16MB (128Mb).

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

v2.22
- Stacje domyslne na swiezym radiu: Radio Eska Krakow, RMF MAXXX Hop bec, RMF FM, Radio Zet (kolekcja "Stacje", bez logo). Dotyczy tylko pustej listy.
- Domyslne repozytorium aktualizacji: haczek14/DarkNeon-V2-Radio-ESP32; sprawdzanie wydan podaza za przekierowaniem GitHuba (po zmianie nazwy repozytorium).
- Zapis listy stacji do pliku zawiera logo (gotowe obrazki 84x84), wczytanie wgrywa je do radia (zastap i dopisz). Stare pliki bez logo dalej sie wczytuja.
- Gdy stacja nie gra: 2 proby po 15 s, potem automatyczne przelaczenie na nastepna stacje z tej samej kolekcji (tylko gdy radio ma Wi-Fi).
- FW_VERSION 2.22. Nie kompilowane i nie testowane na sprzecie przez autora paczki.

v2.23
- Wersja testowa aktualizacji: zmieniony tylko numer wersji (FW_VERSION 2.23).

v2.28 (wersja testowa)
- Okno "Logo" przy stacji: dwa podglady obok siebie (kwadrat dla pastylki i kolo dla winyla) z tego samego kadru, rozmiar obrazu do 300%, wybor "Zapisz jako": kwadrat (domyslnie, caly kwadrat) albo kolo (rogi w kolorze tla). Na winylu radio i tak wycina kolo z kwadratowego logo.
- FW_VERSION 2.28. Zmiana tylko w panelu WWW (numer wersji w programie rowniez).

v2.27 (wersja testowa)
- Wlasne tlo ekranu: Wyglad -> "Zdjecia i tlo" -> "Tlo ekranu": wybierasz zdjecie, kadrujesz je (przesuwanie, powiekszanie) do ekranu 480x320, ustawiasz przyciemnienie 0-85% (zmiana dziala od razu, bez ponownego wgrywania). Tlo dziala na ekranie glownym i pogody. Plik /bg_custom.bin (300 KB) w pamieci radia. "Usun wlasne tlo" przywraca domyslne.
- Przezroczystosc paneli (ogolna i dla kazdego panelu) do 100%.
- Pelna kopia zawiera tez wlasne tlo.
- FW_VERSION 2.27. Nie kompilowane i nie testowane na sprzecie przez autora paczki.

v2.26 (wersja testowa)
- Pastylka "NA ZYWO": logo stacji wypelnia pole (56 px), ksztalt do wyboru: kolo albo kwadrat (Uklad -> pastylka -> "Wyglad panelu").
- Dolne pola (lewe i prawe): wybor co pokazuja - jak dotad, nazwa stacji, licznik ulubionych, rodzaj i kbps, godzina i data, nazwa Wi-Fi, wlasny napis (do 24 znakow) albo puste.
- System -> "Wyglad i kopia ustawien": nowa "Pelna kopia" w jednym pliku (wyglad, ustawienia, stacje z logo, zdjecia ze srodka ekranu; bez hasla Wi-Fi).
- FW_VERSION 2.26. Nie kompilowane i nie testowane na sprzecie przez autora paczki.

v2.25 (wersja testowa)
- Edytor Układ: blok "Wygląd panelu" - dla każdego panelu osobno: tło (wypełnienie) włączone/wyłączone, ramka i poświata włączone/wyłączone, przezroczystość tego panelu (albo ogólna z Kolory radia). Zapisuje się w ustawieniach i w kopii wyglądu.
- Srodkowa pastylka ("NA ZYWO") jest wieksza o 2 px z kazdej strony (70x62) i moze pokazywac logo aktualnej stacji: Uklad -> wybierz pastylke -> "Zawartosc pastylki" (antenka i napis / samo logo / logo nad napisem). Gdy stacja nie ma logo, pokazuje sie antenka.
- Pokaz slajdow zdjec: kolejne zdjecie wczytuje sie w tle po kawalku (bez przycinania napisow na ekranie "Teraz gra").

v2.24 (wersja testowa - do wgrywania kablem, nie na GitHuba)
- Nowa funkcja: zdjecia w srodku ekranu zamiast winyla i logo stacji. Panel WWW: Wyglad -> Zdjecia (trzeci przycisk obok podgladu na zywo).
- Tryby: winyl + logo (jak dotad), zdjecie okragle z lukami, zdjecie kwadratowe bez lukow.
- Jedno stale zdjecie albo pokaz slajdow (co 10 s / 30 s / 1 min / 5 min / 15 min), kolejnosc po kolei lub losowa.
- Do 20 zdjec (kazde 160x160, 51200 B, plik /ph_<id>.bin); dodawanie z kadrowaniem i przyblizaniem, zmiana kolejnosci, usuwanie.
- Zdjecia nie wchodza do pliku kopii wygladu. FW_VERSION 2.24. Nie kompilowane i nie testowane na sprzecie przez autora paczki.

- 2.24: domyslne polozenie paneli pogody i "Teraz gra" przesuniete o -4 / +4 (zdjecie w srodku nie zachodzi na panele); zawartosc prawego panelu (napisy, widmo, pasek, czas i bufor) rozciagnieta na cala szerokosc panelu.

- 2.24: suwak "Przezroczystosc paneli" (Wyglad -> Kolory radia): panele na ekranie glownym (zegar, pogoda, Teraz gra, pastylka, dolne pola) moga byc przezroczyste, zdjecie w tle widac przez nie. 0% = jak dotad. Ustawienie wchodzi do pliku kopii wygladu.

v2.29
- Przypomnienia (urodziny): System -> Przypomnienia. Lista do 30 wpisow (dzien, miesiac, tekst), szablon i wczytywanie z pliku CSV, reczne dodawanie.
- Dolne pole ekranu: nowy tryb "przypomnienia" - napis od 1-14 dni (domyslnie 7) przed terminem do dnia wlacznie ("Za 3 dni: ...", "Jutro: ...", "Dzis: ...").
- Sygnal: po minucie grania, raz na wlaczenie, muzyka trzy razy sie przycisza (opcja do wylaczenia). Nie jest to osobny dzwiek.
- Przypomnienia wchodza do pelnej kopii. Nowe endpointy /api/rem, ustawienia remDays i remSnd.
- Panel: System -> Pierwsza instalacja (kabel, Erase, BOOT/RESET). Strona instalacyjna opisuje tez aktualizacje. FW_VERSION 2.29. Nie kompilowane przez autora paczki.

v2.30
- Usuniety sygnal przy przypomnieniach (przygaszanie muzyki powodowalo zacinanie). Przypomnienia nadal pokazuja napis na ekranie.
- Przypomnienia sa ogolne (urodziny, spotkania...), miesiace wybierane nazwami; w pliku CSV miesiac to liczba albo nazwa.
- Ekran radia: dBm - stala pozycja, ikona przesunieta w prawo, zmieniaja sie tylko cyfry; Bufor - napis stoi, zmieniaja sie tylko cyfry (miesci 100%); "NA ZYWO"/"LACZENIE" mniejsza czcionka w pastylce.
- Panel: pola nazwy i tytulu w Radio maja stala wysokosc (strona nie skacze); Uklad - jeden suwak; Moje stacje - nizsze wiersze; Pogoda - lista miejscowosci pod polem miasta (mapa nie rusza sie); cienkie, jednolite suwaki; motywy strony: tylko Dark Neon i Neon Dark.
- Przycisk "Instalacja kablem i czyszczenie pamieci" w System -> Aktualizacja. FW_VERSION 2.30. Nie kompilowane przez autora paczki.

v2.31
- Nowe logo startowe (StartLogo.h, 480x320): przerobione logo HACZEK w kolorach radia (cyjan i pomaranczowy), napisy DARK NEON / INTERNET RADIO / by HACZEK. FW_VERSION 2.31.


v2.32
- Panel WWW: zakładki "Wygląd" i "Układ" scalone w jedną "Wygląd i układ" (podzakładki: Elementy i położenie, Kolory radia, Gotowe motywy, Zdjęcia i tło). Funkcje bez zmian.
- Poprzednia wersja (2.31) zachowana jako kopia zapasowa.

v2.33
- Panel WWW: podgląd ekranu radia stoi cały czas po lewej także w "Elementy i położenie"; edytor układu jako mniejsze okienko ze schematem + funkcje obok; zwężone karty kolorów. Strona się nie przesuwa.

v2.34
- Ekran: "Teraz gra", czas odtwarzania i Bufor domyslnie pogrubione; w pogodzie dziennej odczuwalna maks. czerwona, min. niebieska (kolory Maks/Min z "Kolory radia").
- Panel WWW: wezszy podglad na zywo po lewej, podzakladki nad prawa strona, wiekszy edytor ukladu rozciagniety do dolu.

v2.35
- Panel WWW: "Kolory radia" - sekcje domyslnie zwiniete, nizszy gorny blok; wyższa lista znalezionych miejscowosci w Pogodzie; poprawione zakladki w System (Przypomnienia).

v2.36
- Projektant "Wlasny ekran" w panelu (Wyglad i uklad -> Wlasny ekran): nowe elementy: ikona (11 ikon), pasek (glosnosc / bufor / Wi-Fi), ikona pogody; nowe pola danych: bufor %, czas odtwarzania, przypomnienie, licznik ulubionych.
- Przypomnienie z 29 lutego w roku nieprzestepnym wypada 28 lutego.
- Aktualizacja z GitHuba: HTTP/1.0 (bez chunked), do 3 prob, wstrzymane rysowanie i galki na czas pobierania, czytelniejszy komunikat bledu.
- Panel: podzakladki w System bez ucinania napisow.

v2.37 (nowy plik: Icons.h - biblioteka ikon; kolorowe z Noto Color Emoji (Apache 2.0), jednokolorowe z DejaVu Sans)
- Projektant (Wyglad i uklad -> Wlasny ekran): biblioteka 48 ikon kolorowych i 50 jednokolorowych (kolor wybierasz sam), rozmiar 12-64 px; element Zdjecia (galeria radia w ramce/kole); element Korektor (slupki na zywo); kilka stron ekranu (do 9) z przejsciem (wysuwanie z gory/dolu); przypisanie galek (obrot/klik/przytrzymanie = zmiana strony); narzedzia warstw (na wierzch, na spod, caly ekran, cala szerokosc, blokada); "Pokaz bez zapisu" i "Wroc do zapisanego".


v2.38: Wlasny ekran - edytowany ekran stoi w miejscu po lewej, narzedzia w 2 kolumnach po prawej (bez podgladu na zywo); folder danych /dane (stare pliki przenosza sie przy zapisie); biblioteka "Moje zestawy" (/dane/zestawy): zapis, wczytanie, pobranie i usuwanie nazwanych wygladow (kolory, uklad, wlasny ekran, caly wyswietlacz); API /api/lib, /api/lib/get, /api/lib/save, /api/lib/del.

v2.39: Wlasny ekran na caly ekran (strzalka Wroc, pytanie o zapis, ostrzezenie przy zamknieciu karty); pasek przyciskow przeorganizowany; "Przejscia i galki" zwiniete na koncu; strona nie przewija sie sama po kliknieciach; gruby pasek przewijania; wyciagniecie elementu poza ekran usuwa go; pliki uzytkownika w folderze /dane (logo, zdjecia, tla, zestawy) - stare pliki przenosza sie same przy starcie.

v2.40: Wlasny ekran - stabilny uklad prawej strony (lista elementow w przewijanym oknie, wlasciwosci zawsze po prawej); zdjecia dowolnej wielkosci (do calego ekranu, dopasowanie do proporcji ramki); ksztalt zdjecia: kwadrat / zaokraglony / kolo / na przemian; ikony do 200 px.

v2.41: Korektor - 3 kolory (dol, srodek, gora) z plynnym przejsciem; nowy element "Wlasne zdjecie" (wgrywane z komputera, dowolnej wielkosci, ostre, kwadrat/zaokraglony/kolo); pasek narzedzi kreatora w jednej linii; lista elementow na pelna wysokosc; mniejszy podglad po lewej.

v2.42: nowy zestaw ikon kolorowych (radio, muzyka, dzwiek, equalizer, pogoda; plik Icons.h wymieniony); wieksze przyciski Cofnij/Ponow (pomaranczowo-niebieskie z czarnym obrysem); zakladka "Elementy i polozenie" ukryta - ekran radia edytuje sie w kreatorze (przycisk "Szablon ekranu radia"); czyszczenie zbednych plikow (System > Czyszczenie pamieci radia, /api/clean).

v2.43 (nowy plik: Fonts2.h - czcionki Poppins, Anton, Lora, Anonymous Pro, licencja SIL OFL): kreator w 3 kolumnach (ekran + narzedzia pod nim, lista elementow, wlasciwosci); przyciski Wroc/Cofnij/Ponow w jednym stylu DarkNeon; osobne okno "Przejscia i galki"; siatka (przyciaganie, pokazywanie), wyrownywanie do ekranu; ikony jednokolorowe wymienione na rysowane (odtwarzanie, nuta, mikrofon, sluchawki itd.); automatyczne czyszczenie zbednych plikow po kazdym zapisie ekranu.

v2.44: NOWA TABLICA PARTYCJI (partitions.csv): dwa sloty programu po 6,5 MB, ok. 2,9 MB na pliki - wgrac kablem z "Erase All Flash Before Sketch Upload" (najpierw Pelna kopia w panelu); edytowany ekran w kreatorze 1:1 (480 px) z wyborem wielkosci podgladu, ulozenie kreatora dopasowane do niskich okien; ikona pogody ze zmiana wielkosci (16-140 px).

v2.45: usunieta czcionka Lora (zostaja Poppins, Anton, Anonymous Pro); przelacznik "Ekran radia: Standardowy / Moj wlasny" (na gorze Wyglad i uklad oraz w pasku kreatora, dziala od razu); pasek kreatora stabilny - Cofnij/Ponow/Zapisz nie przesuwaja sie po dodaniu strony (strony w osobnym wierszu).

v2.46: poprawka stron kreatora - nowe elementy zawsze naleza do aktualnej strony, a przy dodaniu 2. strony dotychczasowe elementy zostaja na stronie 1 (wczesniej byly widoczne na wszystkich stronach).

v2.47: kolory motywu dzialaja tez na wlasnym ekranie (kolor elementu "z motywu", szablon ekranu radia uzywa ich domyslnie); pastelowy przelacznik Standardowy/Moj wlasny; usuniete "Pokaz bez zapisu"/"Wroc do zapisanego"; zakladki Strona 1/2, radio po zapisie pokazuje edytowana strone; zapis/wczytanie na komputerze w 3 grupach (stacje, zdjecia, caly wyglad) + wszystko; podpowiedz o warstwach w prawej kolumnie.

v2.48: kreator - elementy bez przypisania do strony trafiaja na strone 1 (strony naprawde sie rozni), przycisk "Uzyj kolorow motywu" laczy pola, linie i ramki z Kolory radia.

v2.49: kreator: nowe ksztalty (trojkat, romb, szesciokat, gwiazda, serce, strzalka, elipsa, polkole, scieta ramka, pieciokat) i 7 stylow korektora (slupki, ze szczytami, lustrzane, kropki, kreski, fala, okragle); strona wybierana tylko u gory; lista kolorow zalezna od elementow wlasnego ekranu; brak paska przewijania przy podgladzie maly/sredni/1:1. Radio: przytrzymanie galki stacji 5 s przelacza ekran standardowy/wlasny (zapamietane), obrot galki stacji na wlasnym ekranie zmienia strony, napis o sieci na gorze ekranu startowego. Przypomnienia: rodzaj z ikona, jednorazowe (znikaja dzien po) i coroczne, czytanie na glos (po wlaczeniu po X min, o polnocy, o godzinie przy przypomnieniu, osobno dla rodzajow), przycisk proby, strona /dodaj do szybkiego dodawania z telefonu.

v2.50: poprawka kompilacji (remDaysTo bez struktury w parametrach).

v2.51: jeden przelacznik ekranu Standardowy / Strona 1 / Strona 2 (od razu zmienia radio i podglad, panel sam sie synchronizuje z gałka co 3 s); osobna paleta kolorow wlasnego ekranu (Kolory radia edytuje to, co jest na radiu); lista elementow, zaznaczanie i warstwy tylko dla otwartej strony; szablon ekranu radia tylko na otwartej stronie; limity rozmiarow w panelu; bufor korektora i pol do 480x160 (PSRAM); podglad na zywo odswieza sie domyslnie; brak paska przewijania w kreatorze (opcja "duzy" znika w niskim oknie).

v2.52: przywrocona zakladka "Elementy i polozenie" (ekran standardowy: wlasny tekst w dolnych polach, polozenie paneli); nowa pozycja "Kreator" na koncu menu glownego (od razu otwiera wlasny ekran, napisy na kazdej stronie).

v2.53: usuniete z menu podzakladki "Gotowe motywy" i "Moje zestawy" (kopie robi System > Zapis i kopia).

v2.54: w "Elementy i polozenie" (ekran standardowy) nie ma przelacznika Strona 1 / Strona 2.

v2.55: osobna paleta kolorow dla kazdej strony wlasnego ekranu (pal po stronach); wejscie w "Elementy i polozenie" przelacza radio na ekran standardowy; podglad na zywo domyslnie bez automatycznego odswiezania.

v2.56: kreator wysyla kazda zmiane na radio na zywo (podglad bez zapisu, na edytowanej stronie; wyjscie bez zapisu przywraca zapisany ekran); radio nie zmienia strony przy zapisie kolorow; krotki przelacznik stron (Std 1 2 3 ... do 9).

v2.57: Kolory radia dla wlasnego ekranu pokazuja elementy otwartej strony razem z ich kolorami stalymi (zmiana od razu na radiu); pusta strona = komunikat zamiast wszystkich kolorow.

v2.58: nowe elementy kreatora: Ramka z przejsciem (6 trybow, w tym pol na pol, poswiata neonowa, zaokraglenia), Luk (katy, przejscie kolorow), Winyl, Gradient (6 trybow), Zegar analogowy (z sekundnikiem); korektor: 3 nowe style (matryca LED, pelne zaokraglone, pierscienie); poprawka zmiany wysokosci ksztaltu; kompaktowe przyciski dodawania.

v2.59: kreator: wejscie do kreatora przelacza radio na edytowana strone (1:1), podglad kwadratowy, obrot (luk, ksztalt, ramka, gradient), przejscia kolorow dla prostokata/kola/ksztaltu (z ditheringiem), winyl (rozmiar etykiety, ikona, krecenie), paski w 6 stylach z 3 kolorami, przewijany tekst, zdjecie wgrywane w calosci z kadrem (zoom/przesuniecie), lista przeciagana mysza, zaznaczanie kilku elementow (Ctrl/Shift) i wspolne przesuwanie, przyciski -/+ przy liczbach, limity do krawedzi ekranu, czerwone/zielone podpowiedzi, licznik elementow; gałka przewracajaca strony wraca do normalnej funkcji po 5 s.

v2.60: strona /dodaj na telefon: rodzaje przypomnien z podpisami (Urodziny, Spotkanie, Wizyta...), lista istniejacych przypomnien z "za N dni" / "dzis" / "jutro", edycja i usuwanie; w panelu (Przypomnienia) tez "za N dni", nazwa rodzaju i przycisk edycji.

v2.61: pasek przypomnien: kilka aktywnych wpisow jedzie jako jeden ciagly napis (Dzis: ... • Jutro: ...) zamiast zmiany co 6 s; lista stacji: rysowanie co najwyzej co 35 ms (ostatni stan zawsze dorysowany), stacja nie startuje dopoki lista sie rysuje, a lista nie znika w trakcie laczenia ze stacja (brak "wyskakiwania" do ekranu glownego i przeskokow).

v2.62: przypomnienia: separator " / " na pasku, wyprzedzenie per wpis (pole l), czytanie nadchodzacych ("Jutro:", "Za 3 dni:"), plynne wyciszenie muzyki przed odczytem (1,2 s); kalendarz miesieczny w panelu i na stronie /dodaj, swieta: bank holidays UK (angielskie nazwy) i polskie (liczone w przegladarce, dodawane do radia jednym przyciskiem); kreator: krzyzak przesuwania i rozmiaru, siatka od 1 px, blokada krawedzi ekranu z odblokowaniem (per element), grupowanie i zaznaczanie ramka, zywe ostrzezenia, przycisk 🏠 (ekran glowny radia); ikony kolorowe przyciete do krawedzi grafiki, 15 nowych ikon 3D (plyty winylowe, sluchawki, mikrofon, radiomagnetofon, kaseta, gramofon, gitara, glosnik, nuta, radio retro).

v2.63: nowy uklad panelu (wzor: nowoczesny edytor, kolory DarkNeon): boczne menu po lewej, kreator w trzech kolumnach (narzedzia | podglad | lista elementow i wlasciwosci, wlasciwosci jako wiersze etykieta-pole), wspolrzedne w liscie elementow, licznik elementow, naprawiony przycisk szablonu ekranu radia. Zmiany tylko w web.h (wyglad strony), kod radia bez zmian poza numerem wersji.

v2.64: uklad panelu: menu glowne po lewej, praca na srodku (Wyglad: podglad radia na zywo + pod nim edytor ukladu ekranu glownego; System/Moje stacje: tresc), podfunkcje po prawej jako lista z rozwijanymi ustawieniami, bez przewijania calej strony; nizszy naglowek (ok. 1,2 cm). Zmiany tylko w web.h (wyglad strony), kod radia bez zmian poza numerem wersji.

v2.65: panel: podfunkcje wchodza w lewa kolumne w miejsce menu glownego (przycisk Menu glowne wraca); Wyglad: podglad na zywo i edytor ukladu tej samej wielkosci przy lewej krawedzi, prawa kolumna szersza i na cala wysokosc; kreator: podglad przy lewej, narzedzia jako kapsulki jedna pod druga, Wyrownaj pod ekranem, szersza prawa kolumna, pola liczbowe zmieniane kolkiem myszy (bez strzalek), pola kodu koloru do kopiowania/wklejania. Zmiany tylko w web.h.

v2.65 (poprawka): w kreatorze przyciski Grupuj/Rozgrupuj, krzyzaki i blokady byly ukryte poza prawa krawedzia panelu (dwie kolumny); wrocono do jednej kolumny z przewijaniem.

v2.66: kreator: strzalki-podpowiedzi przy X/Y/szerokosc/wysokosc, zageszczone pola, kopiuj/wklej kolor (ikony), zrzut PNG ekranu, Test ekranu (najdluzsze dane), ostrzezenie dla czcionki 34 px (tylko cyfry), nowy element podswietlony i przewiniety na liscie; nowe pola z danymi: temperatura min i maks osobno. Radio: godzina nie miga kreskami, ikona pogody na wlasnym ekranie ma tlo z tego, co jest pod nia, brak tytulu = nazwa stacji.

2.67: kreator - usunięte strzałki przesuwania (zostają pola z kółkiem), usunięty kod koloru i kopiuj/wklej, właściwości elementu w grupach (Położenie, Właściwości, Kolory), tło i zdjęcie-tło osobno dla każdej strony, nowe dane (numer stacji, liczba stacji, nazwa/numer/liczba kolekcji), Test ekranu widoczny też na radiu, przycisk Zrzut z radia (PNG z wyświetlacza).
2.68: gałki (obrót lewo/prawo, klik, wielokrotny klik 2-5, przytrzymanie i długie przytrzymanie z czasem w s, 17 akcji), paski pionowe, ikona pogody z przezroczystym tłem na LCD (piksel po pikselu), kompaktowy prawy panel, usunięty Zrzut PNG.
2.69: czcionki 34 px (Inter, Poppins, Anton, Anonymous Pro) z pełnym zestawem liter i polskich znaków, ostrzeżenia o 34 px usunięte, pełne opisy ostrzeżeń w liście elementów, kolory stałe elementów strony pogrupowane tematycznie (rozwijane grupy), paleta strony zamrażana przy pierwszym otwarciu (nie śledzi zmian ekranu standardowego).
2.70: panel: jedno menu po lewej ze wszystkimi funkcjami w kategoriach (Radio, Wygląd radia, System), strony ekranu radia jako małe pastylki po 2 w rzędzie, kolory strony w zwijanych kategoriach (osobne dla każdej strony), krótkie strzałki-podpowiedzi, zwarty prawy panel w kolumnach, dolny pasek pod ekranem (Eksport, Import, Tło/zdjęcie tej strony, Zrzut z radia, Test ekranu), bez wyboru "stały/z motywu". Firmware bez zmian poza numerem wersji.
2.71: poprawka błędów kompilacji (Btn has not been declared w gBtn, custGestParse bez deklaracji) – kod gałek z 2.68 nie był wcześniej kompilowany.
2.72: panel: menu po lewej w jednej czcionce (napisy mieszczą się w pastylkach, bez poziomego paska), numerki stron (Główny, 1, 2, …) pod edytowanym ekranem w kreatorze, kolory stron własnych w stylu głównego panelu (kategorie, kod koloru, kopiuj/wklej). Firmware bez zmian poza numerem.
2.73: zdjecia osobno dla kazdej strony: okno "Wlasne zdjecie" ma wlasny zestaw do 8 zdjec (dowolne proporcje, np. 16:9), czas zmiany 5 s - 15 min, kadrowanie; "Zdjecie w tle tej strony" (tylko ta strona); stara wspolna galeria/tlo nie dotyczy juz stron wlasnych; notatka w Zdjecia i tlo. Firmware: pids/psec w elemencie zdjecia, pokaz slajdow na wlasnym ekranie.
2.74: zdjecia: zestaw do 12 zdjec w oknie, pasek wolnej pamieci radia (nowy /api/fsinfo), przycisk kopiowania zestawu na inne strony, wycinanie zdjecia w ksztalcie (trojkat, romb, gwiazda, serce...); przelacznik stron (Glowny, 1, 2, 3...) pod podgladem radia zamiast w menu i w kreatorze, w kreatorze dom po lewej; opisy kolorow elementow (korektor: dol/srodek/gora itd.); przezroczystosc paneli osobno dla kazdej strony wlasnej; ikona pogody domyslnie z przezroczystym tlem (tlo tylko gdy wlaczone). Firmware: pids[12], ksztalt pk, ptr, tlo ikony pogody tylko przy alt.
2.75: poprawka kompilacji (shapeUnit bez deklaracji przed custPicDraw).
2.76: menu "Ekran glowny" (Elementy i polozenie + Zdjecia i tlo jako zakladki, tylko ekran glowny, bez stron 1-3); przyciemnienie tapety (zdjecie w tle strony) osobno dla kazdej strony; strona w edycji ekranu glownego i w kreatorze nie przewija sie; przelacznik stron tylko pod podgladem w Kolorach radia.
2.77: wlasne zdjecia i tapeta bez kwadracikow: wygladzanie dwuliniowe przy powiekszaniu, dithering (mniej pasow koloru), panel zmniejsza zdjecie schodkowo w wysokiej jakosci.
2.78: kreator: strzalki ‹ › przy polach liczbowych, pola bez nachodzenia (listy i suwaki na cala szerokosc), dluzsze pole tekstu; paski: kolor 1/2/3 (poczatek/srodek/koniec) i tlo wylaczone domyslnie; linie z przejsciem 3 kolorow; licznik elementow na biezacej stronie; Zapisz i wyjdz z paskiem "Zapisuje" i przyciskiem Wyjdz teraz; strona kreatora nieruchoma; ekran glowny: ukrywanie/przesuwanie linii poziomej i dwoch kresek pionowych.
2.79: zdjecia w kreatorze zapisywane jako JPEG (ok. 30-60 KB zamiast 300 KB; biblioteka JPEGDEC z Menedzera bibliotek Arduino IDE), stare surowe zdjecia dzialaja dalej; miniatury zdjec z przyciskami przesun w lewo / prawo, gwiazdka (przypiecie - wyswietla sie tylko to zdjecie) i usun.
2.80: kreator: nowy element "Logo stacji" (logo aktualnie granej stacji, przezroczyste tlo, rozmiar i zaokraglenie: kwadrat / zaokraglony / kolo; zmienia sie razem ze stacja).
2.81: panel: srodkowa kolumna kreatora stoi nieruchomo (podglad dopasowuje sie do wysokosci okna), zdjecia po 5 w rzedzie, suwak jakosci nowych zdjec 0-100% (30-150 KB, z licznikiem ile zdjec jeszcze sie zmiesci).
2.81: nowe pola "Dane": wschod/zachod slonca, dlugosc dnia, ksiezyc (faza, %), UV, cisnienie, opady, jakosc powietrza (AQI, PM2.5), kursy funta/euro/dolara do zlotego i funta w euro, odliczanie do daty, dni od daty, zegar swiatowy (13 miast, czas letni liczy sie sam); pole z danymi jest w grupach.
2.81: nowe elementy kreatora: "Okladka albumu" (okladka granego utworu z iTunes Search; bez okladki pokazuje logo stacji) i "Zegar cyfrowy" (7 segmentow, GG:MM lub GG:MM:SS, 24 h, przezroczyste tlo).
2.81: przypomnienia czytane o dokladnej godzinie i minucie (np. 04:00), nie tylko o pelnej godzinie; pole "min" w panelu, pole godziny na stronie z telefonu.

2.82: usunieto suwak jakosci zdjec (stala jakosc); odliczanie do daty i dni od daty przeniesione z kreatora do przypomnien (panel + strona telefonu), wlacz/wylacz wpisu, "pokazuj zawsze".

2.83: radio trzyma w RAM tylko biezaca strone wlasnego ekranu (reszta w pliku), limit 150 elementow na strone, ekran "Ladowanie strony", limit zapisu ekranu 250 KB, czyszczenie plikow czyta wszystkie strony; panel: licznik N/150 na strone, blokada dodawania, zdjecia HEIC zamieniane na JPG w przegladarce.

2.84: nowe pole Dane "Pogoda - caly opis (przewijany)": opis, temperatura (min/maks), wiatr, wilgotnosc, zachmurzenie i cisnienie w jednej przewijanej linii.

2.85: motyw jednej strony (Zapisz stronę / Wczytaj stronę, plik z numerem strony); kopia: wyglad bez przypomnien, przypomnienia osobno, wszystko naraz; opcja ekran standardowy w obiegu galka; wlaczenie wlasnego ekranu zapisywane w NVS zamiast przepisywania calego pliku.

2.86: przycisk 'Zapisz uklad - strona N na komputer' u gory kreatora (nazwa, numer strony, zapamietany folder w Chrome); ekran standardowy zawsze w obiegu galka (opcja usunieta); z opcji galek usunieto jasnosc i kolekcje; naprawiony zapis 'Przypomnienia' i 'Wszystko naraz'; 'Caly wyglad' zawiera tez zdjecia.
2.87: przyciski 'Zapisz uklad' i 'Wczytaj' obok siebie u gory kreatora; w oknie 'Przejscia i galki' przycisk 'Zapisz i pokaz na radiu', usunieta akcja 'Pierwsza strona'; przezroczystosc tla elementu (0-100%); gradient napisow (dwa kolory wzdluz napisu).
2.88: przypomnienia na telefonie w zakladkach (Moje / swieta UK / swieta PL / caly rok), zwarte wiersze, usuwanie tylko w edycji z potwierdzeniem; naprawiony zapis w radiu (wylaczenie wpisu, odliczanie, minuty); strona telefonu /zdjecia (zdjecia strony glownej + zdjecia wlasne stron: dodaj, zamien, usun); nazwy 'Zdjecia strony glownej' i 'Wlasne zdjecie' + przycisk Zarzadzaj zdjeciami.
2.88 (poprawka): zdjecia w panelu pobierane bez pamieci podrecznej (po zamianie zdjecia podglad pokazuje aktualne).
2.88 (logo): logo startowe radia z mocniejszymi kolorami neonu (pomaranczowy i blekitny).
2.89: strona Radio dla telefonu (/radio): odtwarzanie/pauza, poprzednia/nastepna stacja, glosnosc, wyciszenie, korektor, lista stacji z logo, dodawanie (reczne i wyszukiwarka) i usuwanie stacji, zmiana logo; kolory w kalendarzach: zielony moje wpisy, niebieski swieta UK, czerwony swieta PL; strony radia bez pamieci podrecznej przegladarki; w aplikacji kafelek Radio i usuniety tryb diagnostyczny.
2.90: strony telefonu: Przypomnienia i Zdjecia w pierwszym stylu z nowym rozmieszczeniem (zakladki, ukryty formularz, okienka z przewijaniem); Radio w stylu radia (kolory jak ekran listy stacji, odtwarzacz na dole, glosnosc w karcie, lista stacji bez logo, dodawanie przez wyszukiwarke); Zdjecia: mozliwosc utworzenia okna zdjec na wybranej stronie z telefonu.
2.91: strony telefonu: Przypomnienia z formularzem zawsze otwartym (jak wczesniej); Zdjecia: jedna lista Strona glowna / Strona 1..N, jeden rzad miniatur z 🔄 (zamien) i 🗑 (usun), jeden przycisk Dodaj (okno zdjec na stronie tworzy sie samo); Radio: prosty player z rozwijanym korektorem, bez zakladek.
2.92: strony telefonu: Zdjecia – blok Strona glowna + wiersz dla kazdej strony z oknem 'Wlasne zdjecie' (strony bez okna wyszarzone, okna tworzy sie w panelu), ostrzejsze zdjecia z telefonu (zmniejszanie schodkowe jak w panelu); Przypomnienia – lista pogrupowana (Urodziny, Wizyty... z licznikiem, najblizszym terminem i rozwijaniem), swieta UK/PL zwiniete w jednej grupie; Radio – dluzsza lista stacji.
2.93: panel (komputer): lista przypomnien pogrupowana i zwijana (Urodziny, Wizyty... , Swieta UK/PL) z liczba wpisow przy kazdej grupie; urodziny rozwiniete, swieta zwiniete.
2.94: kalendarz (panel i telefon): dni z wlasnymi wpisami maja kolor wedlug rodzaju (urodziny zolte, spotkania zielone, wizyty rozowe...) + legenda; opisy przy wlaczniku/edycji/grupach; strony telefonu odswiezaja dane po powrocie do karty.
2.95: dolne pola (panel: Wyglad panelu -> dolne pole): przy wyborze 'przypomnienia' nowy wybor 'Gdy brak przypomnienia pokaz:' (zawartosc domyslna, nazwa stacji, licznik, kbps, godzina i data, Wi-Fi, najblizsze swieto, wlasny napis, puste) – osobno dla lewego i prawego pola; zapisuje sie tez w kopii zapasowej.
2.96: swieta UK i polskie liczy teraz samo radio (nie zajmuja wpisow, nie da sie ich usunac ani edytowac): wlaczniki Swieta UK / Swieta PL + wspolne wyprzedzenie (ustawienia holUK, holPL, holLead); osobne zwijane grupy swiat UK i PL w panelu i na telefonie; usuniete przyciski Dodaj/Usun swieta; przy pierwszym starcie stare wpisy ze swietami (dodane z kalendarza) sa usuwane z listy; swieta w dolnym polu, 'najblizsze swieto' i czytanie na glos dzialaja z nowych swiat.
2.97: POPRAWKA: okno 'Wlasne zdjecie' z ustawionym czasem zmiany (pokaz slajdow) nie wylacza juz danych na zywo na stronie – radio w kolko rysowalo strone od nowa (custReset zerowal znacznik zdjecia), przez co dane, zegar i bufor nigdy sie nie rysowaly i strona wygladala na zamrozona; Zdjecia (telefon): gwiazdka na kazdym zdjeciu przypina je i zatrzymuje pokaz slajdow (strona glowna i okna stron), ponowne dotkniecie odpina.
2.98: pokaz slajdow w oknie 'Wlasne zdjecie' odswieza tylko prostokat okna ze zdjeciem (zamiast calego ekranu) – koniec migania ekranu przy kazdej zmianie zdjecia; zmiana logo/okladki odswieza strone jak dotad.
2.99: przewijane napisy (wykonawca, tytul, przypomnienie) nie zatrzymuja sie przy zmianie zdjecia w oknie 'Wlasne zdjecie': nastepne zdjecie jest rozpakowywane i rysowane z wyprzedzeniem do bufora w PSRAM (po 12 wierszy na obieg petli), a w chwili zmiany tylko wstawiane. Gdy na okno zachodzi inny element rysowany w ekranie (np. napis na zdjeciu), albo zdjecie jest surowe, radio rysuje jak w 2.98.
2.100: okno 'Wlasne zdjecie' z pokazem slajdow nie zatrzymuje wszystkiego: nowe zdjecia (panel i telefon) sa zapisywane gotowe w rozmiarze okna (surowe piksele z ditheringiem, do 160 KB na zdjecie; wieksze okno = JPEG jak dotad), a radio wczytuje je z wyprzedzeniem bez rozpakowywania JPEG. Zdjecia wgrane wczesniej (JPEG) dzialaja jak dotad - wgraj je ponownie, zeby skorzystac. Bez zmian w funkcjach ustawien graficznych.
2.101: (1) POPRAWKA kreatora: dodanie nowego elementu przy zaznaczonym innym przestawialo zaznaczony element na 0,0 i rozciagalo go (dwie funkcje cuFull o tej samej nazwie: limit elementow i 'Caly ekran' - przycisk 'Caly ekran' dziala jak dotad, limit nazwany cuAtMax). (2) przy rozpakowywaniu JPEG z wyprzedzeniem (okno 'Wlasne zdjecie' z pokazem slajdow) przewijane napisy i dzwiek ida dalej (dekoder JPEG wywoluje obsluge napisow co ok. 70 ms).
2.102: POPRAWKA strony Zdjecia na telefonie: dodanie zdjecia / przypiecie ulubionego nie przelacza juz radia na strone 1 (telefon odsylal numer strony z kreatora 'cp'; teraz go pomija).
2.103: (1) ochrona pamieci: wgrywanie zdjec sprawdza wolne miejsce (zapas 180 KB), bez miejsca radio odmawia (507) z komunikatem, uciete pliki sa usuwane; (2) telefon (Zdjecia): po powrocie na strone miniatury pobierane od nowa (zdjecia dodane na komputerze), miniatury ladowane po kolei; (3) POPRAWKA: zmiana koloru na ekranie glownym nie przelacza juz radia na ostatnia strone wlasna (custLoad nie zmienia juz wlaczenia ekranu ani strony); (4) telefon (Przypomnienia): przycisk Usun przy wpisie (z potwierdzeniem); (5) kreator: 'Zapisz i pokaz na radiu' w rzedzie stron, 'Zapisz uklad - strona N' i 'Wczytaj' na gorze; (6) nowe okno 'Wlasne zdjecie' ma zaokraglenie 0; (7) czas zmiany zdjec w oknie: 10 s, 30 s, 1 min, 2 min, 5 min, 15 min, 30 min (starsze 5 s -> 10 s); (8) napisy: wspolny cykl i postoj przewijanych napisow (pary startuja i stoja razem), zmiana zdjecia czeka na postoj (najwyzej 3 s); (9) suwak szybkosci przewijanych napisow (Przejscia i galki, ustawienie mqMs: 20-80 ms na piksel, 1 piksel na klatke); (10) nowy Szablon 2 - neon z okladka; (11) muzyka ma pierwszenstwo: dzwiek karmiony podczas rysowania strony, rozpakowywania JPEG, wgrywania zdjec i oczekiwania na czas.

2.104: panel zapisuje kopie, stacje, wyglad, uklady stron i zrzuty do jednego wybranego folderu (Chrome/Edge, zakladka Zapis i kopia); bez zmian w programie radia.

2.105: naprawione polskie znaki w czcionkach Fonts2.h (posortowane tabele); konwersja kodowania tytulow ICY (Windows-1250 / ISO-8859-2 -> UTF-8); pola daty daynum/month/year w kreatorze; usuniety przycisk Szablon ekranu radia; komunikat o stronie http przy wyborze folderu.

2.106: przeglad kodu: linia pod zegarem (sepLine) jedna linia + bufor zamiast ~1400 drawPixel; usuniete nieuzywane funkcje custEnc, hostOf, lerp565.

2.107: przeglad kodu: cache swiat (holActive) 5 s; logoBuf w PSRAM; pumpAudio w przejsciu stron zamiast delay(8).
2.108: plynniejsze zdjecia i pokaz slajdow (ui.h): szybka sciezka 1:1 bez ditheringu, interpolacja staloprzecinkowa (poprawiony blad skali 5/6-bit +1 LSB), pomijanie SDF we wnetrzu i przycinanie poziome; custBlit/custPfSwap wysylaja pasami przez tb zamiast wiersz po wierszu; nieblokujacy prefetch porcjami po 4 KB (JPEG i surowe, rowniez pelnoekranowe gdy brak statycznych elementow nad zdjeciem); custServe aktualizuje takze korektor podczas dekodowania JPEG.

2.109: (1) przewijane napisy ida naprzemiennie (wlasny ekran i ekran standardowy): przesuwa sie tylko jeden, pozostale stoja na poczatku; tresc i szerokosc napisow sprawdzane co 250 ms zamiast co klatke; (2) okno 'Wlasne zdjecie': najwyzej 10 zdjec (bylo 12), licznik N / 10 w panelu i na telefonie; (3) strony 1-5 w obiegu galka; osobna strona 'Kreator' zawsze widoczna w panelu (galka jej nie pokazuje), przyciski 'Wstaw na strone' kopiuja gotowy uklad z kreatora na wybrana strone; (4) Kolory radia: napisy, pola danych, prostokaty, ksztalty, linie i paski z przejsciem kolorow maja pole takze dla drugiego koloru.

2.110: (1) do 6 zapamietanych sieci Wi-Fi (panel -> Wi-Fi): po utracie sieci radio wraca do ostatniej, potem szuka kolejnych z listy; w trybie RadioSetup co pol minuty samo probuje zapisanych sieci (np. po braku pradu); (2) po liscie stacji wraca biezaca strona wlasnego ekranu; (3) okladka albumu: dzwiek obsluguje tylko glowna petla; (4) NVS: kopia tylko ustawien i stacji, zapis plikow przez plik tymczasowy; (5) po zmianie kolejnosci stacji licznik i gałka ida za grajaca stacja; (6) wybor stacji przerywa czytanie przypomnienia; (7) przerwane wgrywanie programu nie wylacza radia; (8) poprawione README, szkic kompiluje sie tez ze starsza biblioteka audio.
2.111: pole "Przypomnienie (z listy)" na wlasnych stronach i dolne pola ekranu glownego: wybor "Gdy brak przypomnienia pokaz" (1, 2 lub 3 pozycje na zmiane, pelna lista danych, wlasny kolor)
oraz "Jak pokazywac": jak dotad, zapala sie, plynnie, przewija sie. Dotychczasowe strony i ustawienia dzialaja bez zmian.
2.112: "Napis przed" wartoscia, np. "Wschód: 07:46": w kazdej z 3 pozycji "Gdy brak przypomnienia pokaz" (podpowiada sie sam) i w zwyklym elemencie "Dane" (pole puste = jak dotad).
2.113: "Gdy brak przypomnienia pokaz": do 4 pozycji. Pokaz zdjec na wlasnej stronie: nastepne zdjecie razem z ramka i napisami na nim sklada sie w tle po kawalku,
a zmiana czeka na postoj przewijanych napisow (najdluzej 30 s); czas zmiany liczy sie od pokazania zdjecia.
2.114: "Wlasne zdjecie": kadr osobny dla kazdego zdjecia, przesuwanie zdjecia myszka lub palcem (lapka w srodku zdjecia albo kwadrat w prawej kolumnie), kolko = powiekszenie. Radio dostaje kadr raz, po skonczonym ruchu.
2.115: pola Wykonawca, Tytul i Wykonawca - Tytul na wlasnych stronach: "Gdy brak utworu pokaz" (do 4 pozycji); tekst zastepczy moze miec przejscie dwoch kolorow (takze w dolnych polach).
