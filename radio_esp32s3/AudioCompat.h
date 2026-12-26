// DarkNeon V2 by Haczek - (c) 2026 Haczek. Wszelkie prawa zastrzezone. Patrz LICENSE.txt.
// AudioCompat.h - dopasowanie do roznych wersji biblioteki ESP32-audioI2S (funkcje opcjonalne: jesli ich nie ma, program sie kompiluje i pomija je)
#pragma once
#include <stdint.h>

// 100 stopni glosnosci (jesli biblioteka ma setVolumeSteps)
template <class T> auto trySteps(T &a, int n, int) -> decltype(a.setVolumeSteps(n), bool()) { a.setVolumeSteps(n); return true; }
template <class T> bool trySteps(T &, int, long) { return false; }

// wlasny analizator widma biblioteki (15 pasm) i wolniejsze, plynne wyciszanie/narastanie (nowa biblioteka: Audio::settings)
template <class T> auto enableSpectrum(T &a, int) -> decltype((void)a.settings.SPECTRUM, void()) { a.settings.SPECTRUM = true; a.settings.VOL_FADING_SPEED = 75.0f; }
template <class T> void enableSpectrum(T &, long) {}

volatile uint8_t spBand[15];      // pasma widma z biblioteki (0..255)
volatile uint32_t spAt = 0;       // kiedy ostatnio przyszly
