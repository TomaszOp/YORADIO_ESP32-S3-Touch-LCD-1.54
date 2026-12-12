// clang-format off
/*  Konfiguracja sprzętowa: Waveshare ESP32-S3-Touch-LCD-1.54 (SKU 33868)
    Dołączana z myoptions.h, gdy środowisko PlatformIO ustawia -DBOARD_WS_S3_TOUCH_LCD_154 (env: ws154, ws154_ota).
    Inicjalizacja płytki (zasilanie GPIO2, I2C, SPI ekranu, kodek ES8311): ws_s3_lcd154.cpp
    Wspólne ustawienia programu (język, OTA, VU, pogoda...) zostają w myoptions.h. */
#ifndef board_config_ws_s3_lcd154_h
#define board_config_ws_s3_lcd154_h

#define BOARD_NAME "Waveshare ESP32-S3-Touch-LCD-1.54"
#define BOARD_TAG  "ws154"   /* znacznik płytki w nazwie pliku firmware (OTA) */

/* Kodek ES8311 – sterownik wspólny: src/boards/common/es8311.* */
#define USE_ES8311
/* I2C (SDA 42, SCL 41) uruchamia ws_s3_lcd154.cpp przed config.init() – config.cpp nie robi drugiego Wire.begin() */
#define BOARD_INITS_I2C

/*----- LCD DISPLAY -----*/
#define DSP_MODEL DSP_ST7789_240   /* ST7789 240x240 1.54' */

/*----- DISPLAY PIN SETS -----*/
#define TFT_SCK        38
#define TFT_MOSI       39
#define TFT_DC         45
#define TFT_CS         21
#define TFT_RST        40
#define BRIGHTNESS_PIN 46

/*----- Touch I2C: CST816 -----*/
#define TS_MODEL TS_MODEL_CST816
#define TS_SDA      42
#define TS_SCL      41
#define TS_INT      48
#define TS_RST      47

/*----- Touch corrections -----*/
// #define X_TOUCH_MIRRORING
// #define Y_TOUCH_MIRRORING

/*----- Kodek ES8311, MCLK z ESP32 -----*/
#define I2S_DOUT 12
#define I2S_BCLK 9
#define I2S_LRC  10
#define I2S_MCLK 8
/* Wzmacniacz (PA_CTRL) GPIO7: włączony podczas odtwarzania, wyłączony po zatrzymaniu */
#define MUTE_PIN 7
#define MUTE_VAL LOW

/*----- Przyciski na obudowie: lewy=GPIO0 (BOOT), środkowy=GPIO5 (PWR), prawy=GPIO4 -----*/
#define BTN_LEFT   0
#define BTN_CENTER 5
#define BTN_RIGHT  4

/*----- SD CARD -----*/
/* Slot podłączony pod natywny SDMMC, obsługiwany biblioteką SD_MMC.
   W trybie SPI karta nie inicjowała się poprawnie (APP_OP_COND failed) i radio wieszało się przy indeksowaniu.
   SDC_CS (= D3) służy tu tylko do włączenia obsługi karty (USE_SD). */
#define SDC_CS         14
#define SD_SDMMC_PINS  16, 15, 17, 18, 13, 14  /* CLK, CMD, D0, D1, D2, D3 */
// #define SDSPISPEED 4000000 /* 4MHz - Slower speed to prevent display flicker on shared SPI bus */

#endif // board_config_ws_s3_lcd154_h
