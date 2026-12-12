/*  DspCore dla ekranu AXS15231B 640x172 (Waveshare ESP32-S3-Touch-LCD-3.49 V2).
    Rysowanie idzie do ramki w PSRAM (AXS15231B_Canvas), loop() wysyła ją na ekran po zmianach.
    Z panelem (QSPI) rozmawia wyłącznie wątek ekranu (loop()): sleep()/wake()/invert() bywają wołane z innych wątków
    (np. odtwarzacz przy każdej zmianie stacji, WWW), więc tylko zapisują zlecenie, a loop() je wykonuje.
    Równoległe transmisje z dwóch wątków kończyły się błędem "acquire spi bus failed" i zawieszeniem. */
#include "../core/options.h"
#if DSP_MODEL == DSP_AXS15231B_640
#    include "dspcore.h"
#    include "../core/config.h"
#    include "../boards/ws_s3_lcd349/ws_s3_lcd349.h"

#    define AXS_FLUSH_MS 40 // najczęściej co 40 ms (ok. 25 klatek/s), pełna ramka przez QSPI to kilkanaście ms

static uint32_t      axs_lastFlush = 0;
static volatile bool axs_reqSleep = false;  // zlecenia dla loop()
static volatile bool axs_reqWake = false;
static volatile bool axs_reqInvert = false;
static bool          axs_sleeping = false;  // stan panelu, zmieniany tylko w loop()
static volatile bool axs_blOn = false;

static void axs_backlight(bool on) {
    if (axs_blOn == on) return; // wake() przy każdej zmianie stacji – bez zbędnych zapisów I2C
    axs_blOn = on;
#    if BRIGHTNESS_PIN == 255
    digitalWrite(WS349_BL_PIN, on ? LOW : HIGH); // V2: aktywne niskim; przy BRIGHTNESS_PIN jasność ustawia PWM (config)
#    endif
    ws349_exioWrite(WS349_EXIO_BL_EN, on);
}

DspCore::DspCore() : AXS15231B_Canvas() {}

void DspCore::initDisplay() {
    // wywoływane z setup(), zanim ruszy wątek ekranu – tu można rozmawiać z panelem bezpośrednio
    if (!begin()) Serial.println("[AXS15231B] init FAILED");
    cp437(true);
    flip();
    setTextWrap(false);
    setTextSize(1);
    fillScreen(0x0000);
    flush();
    invertDisplay(config.store.invertdisplay);
    axs_backlight(true); // dopiero po pierwszej (czarnej) ramce, bez śmieci na ekranie
}

void DspCore::clearDsp(bool black) { fillScreen(black ? 0 : config.theme.background); }
void DspCore::flip() { setRotation(config.store.flipscreen ? 3 : 1); }
void DspCore::invert() { axs_reqInvert = true; }

void DspCore::sleep(void) {
    axs_backlight(false);
    axs_reqWake = false;
    axs_reqSleep = true;
}

void DspCore::wake(void) {
    axs_reqSleep = false;
    if (axs_sleeping) {
        axs_reqWake = true; // podświetlenie włączy loop() po pierwszej ramce
    } else {
        axs_backlight(true);
    }
}

void DspCore::loop(bool force) {
    if (axs_reqInvert) {
        axs_reqInvert = false;
        invertDisplay(config.store.invertdisplay);
    }
    if (axs_reqSleep) {
        axs_reqSleep = false;
        if (!axs_sleeping) {
            enableDisplay(false);
            enableSleep(true);
            axs_sleeping = true;
        }
        return;
    }
    if (axs_reqWake) {
        axs_reqWake = false;
        if (axs_sleeping) {
            enableSleep(false);
            enableDisplay(true);
            axs_sleeping = false;
            flush();
            axs_lastFlush = millis();
            axs_backlight(true);
        }
        return;
    }
    if (axs_sleeping || !dirty()) return;
    if (!force && millis() - axs_lastFlush < AXS_FLUSH_MS) return;
    axs_lastFlush = millis();
    flush();
}

#endif // DSP_MODEL == DSP_AXS15231B_640
