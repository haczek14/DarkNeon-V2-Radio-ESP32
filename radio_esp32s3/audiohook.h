// DarkNeon V2 by Haczek - (c) 2026 Haczek. Wszelkie prawa zastrzezone. Patrz LICENSE.txt.
// audiohook.h - podpiecie komunikatow z biblioteki ESP32-audioI2S (dziala ze starsza i nowsza wersja)
// Nowsze wersje (3.1+/3.4) nie wywoluja juz globalnych funkcji audio_info() i audio_showstreamtitle(),
// zamiast tego trzeba ustawic Audio::audio_info_callback. Szablony sprawdzaja, ktora wersja jest zainstalowana.
#pragma once

template <class M> auto msgText(const M &m, int) -> decltype((void)m.msg, (const char *)nullptr) { return m.msg ? m.msg : ""; }
template <class M> const char *msgText(const M &, long) { return ""; }

template <class T> auto isTitle(const typename T::msg_t &m, int) -> decltype((void)T::evt_streamtitle, bool()) { return m.e == T::evt_streamtitle; }
template <class T> bool isTitle(const typename T::msg_t &, long) { return false; }

template <class T> auto isSpectrum(const typename T::msg_t &m, int) -> decltype((void)T::evt_spectrum, bool()) { return m.e == T::evt_spectrum; }
template <class T> bool isSpectrum(const typename T::msg_t &, long) { return false; }
template <class T> auto isVuEvt(const typename T::msg_t &m, int) -> decltype((void)T::evt_vu, bool()) { return m.e == T::evt_vu; }
template <class T> bool isVuEvt(const typename T::msg_t &, long) { return false; }

template <class M> auto specCopy(const M &m, int) -> decltype((void)m.vec1, void()) { for (size_t i = 0; i < 15 && i < m.vec1.size(); i++) spBand[i] = (uint8_t)(m.vec1[i] > 255 ? 255 : m.vec1[i]); spAt = millis(); }
template <class M> void specCopy(const M &, long) {}

template <class T> auto hookAudio(int) -> decltype((void)T::audio_info_callback, void()) {
  T::audio_info_callback = [](typename T::msg_t m) {
    if (isSpectrum<T>(m, 0)) {   // widmo z biblioteki: 15 pasm
      specCopy(m, 0); return;
    }
    if (isVuEvt<T>(m, 0)) return;
    const char *t = msgText(m, 0);
    if (isTitle<T>(m, 0)) { strlcpy(icyBuf, t, sizeof(icyBuf)); icyDirty = true; }
    else { strlcpy(audioMsg, t, sizeof(audioMsg)); logAudio(t); Serial.printf("audio: %s\n", t); }
  };
  audioHookMode = 1;
  Serial.println("audio: komunikaty przez Audio::audio_info_callback (nowa biblioteka)");
}
template <class T> void hookAudio(long) { audioHookMode = 2; Serial.println("audio: komunikaty przez funkcje globalne (starsza biblioteka)"); }

// wywoluje audio.loop() tylko jesli biblioteka ma taka publiczna funkcje (uzywane w tescie audio)
template <class T> auto callLoop(T &a, int) -> decltype(a.loop(), void()) { a.loop(); }
template <class T> void callLoop(T &, long) {}
