/*  DspCore dla ekranu AXS15231B 640x172 (Waveshare ESP32-S3-Touch-LCD-3.49 V2).
    Rysowanie idzie do ramki w PSRAM (AXS15231B_Canvas), loop() wysyła ją na ekran po zmianach. */
#include "../core/options.h"
#if DSP_MODEL == DSP_AXS15231B_640
#    include "dspcore.h"
#    include "../core/config.h"
#    include "../boards/ws_s3_lcd349/ws_s3_lcd349.h"

#    define AXS_FLUSH_MS 40 // najczęściej co 40 ms (ok. 25 klatek/s), pełna ramka przez QSPI to kilkanaście ms

static uint32_t axs_lastFlush = 0;

static void axs_backlight(bool on) {
#    if BRIGHTNESS_PIN == 255
    digitalWrite(WS349_BL_PIN, on ? LOW : HIGH); // V2: aktywne niskim; przy BRIGHTNESS_PIN jasność ustawia PWM (config)
#    endif
    ws349_exioWrite(WS349_EXIO_BL_EN, on);
}

DspCore::DspCore() : AXS15231B_Canvas() {}

void DspCore::initDisplay() {
    if (!begin()) Serial.println("[AXS15231B] init FAILED");
    cp437(true);
    flip();
    setTextWrap(false);
    setTextSize(1);
    fillScreen(0x0000);
    flush();
    invert();
    axs_backlight(true); // dopiero po pierwszej (czarnej) ramce, bez śmieci na ekranie
}

void DspCore::clearDsp(bool black) { fillScreen(black ? 0 : config.theme.background); }
void DspCore::flip() { setRotation(config.store.flipscreen ? 3 : 1); }
void DspCore::invert() { invertDisplay(config.store.invertdisplay); }

void DspCore::sleep(void) {
    axs_backlight(false);
    enableDisplay(false);
    enableSleep(true);
}

void DspCore::wake(void) {
    enableSleep(false);
    enableDisplay(true);
    flush();
    axs_backlight(true);
}

void DspCore::loop(bool force) {
    if (!dirty()) return;
    if (!force && millis() - axs_lastFlush < AXS_FLUSH_MS) return;
    axs_lastFlush = millis();
    flush();
}

#endif // DSP_MODEL == DSP_AXS15231B_640
