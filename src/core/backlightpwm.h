/*  Zapis jasności podświetlenia (PWM 0..255) na BRIGHTNESS_PIN.
    BRIGHTNESS_INVERTED true: podświetlenie aktywne niskim (np. Waveshare 3.49 V2, GPIO42) – zapisywane jest 255 - v,
    więc 0 nadal oznacza zgaszone, a 255 pełną jasność. */
#ifndef backlightpwm_h
#define backlightpwm_h
#include <Arduino.h>
#include "options.h"

inline void setBacklightPWM(uint8_t v) {
#if BRIGHTNESS_PIN != 255
    analogWrite(BRIGHTNESS_PIN, BRIGHTNESS_INVERTED ? 255 - v : v);
#endif
}

#endif
