// clang-format off
/*  Konfiguracja sprzętowa: Waveshare ESP32-S3-Touch-LCD-3.49 V2 (SKU 32373, zestaw 32327)
    Dołączana z myoptions.h, gdy środowisko PlatformIO ustawia -DBOARD_WS_S3_TOUCH_LCD_349 (env: ws349, ws349_ota).
    Inicjalizacja płytki (I2C 47/48, ekspander TCA9554, kodek ES8311): ws_s3_lcd349.cpp
    Opis sprzętu: pliki .md w doc/32327/, projekt: doc/32327/projekt-32327-v2.md
    Wspólne ustawienia programu (język, OTA, VU, pogoda...) zostają w myoptions.h. */
#ifndef board_config_ws_s3_lcd349_h
#define board_config_ws_s3_lcd349_h

#define BOARD_NAME "Waveshare ESP32-S3-Touch-LCD-3.49 V2"
#define BOARD_TAG  "ws349"   /* znacznik płytki w nazwie pliku firmware (OTA) */

/* Kodek ES8311 – sterownik wspólny: src/boards/common/es8311.* */
#define USE_ES8311
/* I2C (SDA 47, SCL 48) uruchamia ws_s3_lcd349.cpp przed config.init() – config.cpp nie robi drugiego Wire.begin() */
#define BOARD_INITS_I2C

/*----- LCD DISPLAY -----*/
/* AXS15231B 172x640 (pracuje poziomo 640x172), QSPI bez linii DC, reset przez TCA9554 P5.
   Sterownik: src/displays/axs15231b/, ramka w PSRAM wysyłana w DspCore::loop() */
#define DSP_MODEL DSP_AXS15231B_640
#define WS349_LCD_CS   9
#define WS349_LCD_CLK  10
#define WS349_LCD_D0   11
#define WS349_LCD_D1   12
#define WS349_LCD_D2   13
#define WS349_LCD_D3   14
/* Podświetlenie: PWM na GPIO42, aktywne niskim (V2) + włącznik BL_EN na TCA9554 P1.
   BL_EN włącza dopiero initDisplay() po pierwszej ramce, więc PWM ustawiony wcześniej przez config nie pokaże śmieci. */
#define BRIGHTNESS_PIN      42
#define BRIGHTNESS_INVERTED true

/*----- Dotyk wbudowany w AXS15231B: I2C 0x3B na osobnej magistrali Wire1 (SDA 17, SCL 18), INT na TCA9554 P0 (odpytywanie) -----*/
/* Gesty jak na 1.54 (touchscreen.cpp): przesunięcie w poziomie = głośność, w pionie = lista stacji/plików,
   stuknięcie = start/stop lub wybór z listy, przytrzymanie > 1 s = lista / powrót, ikona trybu w stopce = radio/SD */
#define TS_MODEL TS_MODEL_AXS15231B
#define TS_SDA   17
#define TS_SCL   18

/*----- Kodek ES8311, MCLK z ESP32 -----*/
#define I2S_MCLK 7
#define I2S_BCLK 15
#define I2S_LRC  46
#define I2S_DOUT 45
/* MUTE_PIN nie jest zdefiniowany: wzmacniacz nie ma GPIO, tryb pracy ustawia TCA9554 P7 (NS_MODE) */

/*----- Przyciski: PWR (GPIO16) i BOOT (GPIO0), oba aktywne niskim -----*/
/* BTN_NAV_2KEYS (controls.cpp): PWR klik = poprzednia stacja/plik (na liście kursor w górę), BOOT klik = następna (w dół),
   długie BOOT = na liście uruchom stację/plik lub wejdź do folderu, na ekranie radia otwórz listę stacji/plików,
   podwójne BOOT = zmiana trybu stacje ↔ karta SD (na liście: zamknij listę), podwójne PWR = początek listy, długie PWR = start/stop */
#define BTN_LEFT   16  /* PWR */
#define BTN_RIGHT  0   /* BOOT */
#define BTN_NAV_2KEYS

/*----- SD CARD -----*/
/* Slot TF na natywnym SDMMC, tylko 1 linia danych (D1–D3 i wykrywanie karty nie są podłączone na V2), doc/32327/32327_sd.md.
   SDC_CS (= D3, GPIO38, w trybie 1-bit nieużywany) służy tylko do włączenia obsługi karty (USE_SD). */
#define SDC_CS         38
#define SD_SDMMC_PINS  41, 39, 40  /* CLK, CMD, D0 */
#define SD_SDMMC_1BIT              /* sdmanager.cpp: od razu tryb 1-bit, bez próby 4-bit */

/*----- Stałe płytki (ws_s3_lcd349.cpp) -----*/
#define WS349_I2C_SDA      47
#define WS349_I2C_SCL      48
#define WS349_TCA9554_ADDR 0x20
#define WS349_BL_PIN       42      /* podświetlenie, V2: aktywne niskim */

/* Bity ekspandera TCA9554 */
#define WS349_EXIO_TP_INT  (1 << 0) /* P0 przerwanie dotyku (wejście) */
#define WS349_EXIO_BL_EN   (1 << 1) /* P1 włączenie podświetlenia */
#define WS349_EXIO_LCD_RST (1 << 5) /* P5 reset ekranu */
#define WS349_EXIO_SYS_EN  (1 << 6) /* P6 podtrzymanie zasilania z akumulatora */
#define WS349_EXIO_NS_MODE (1 << 7) /* P7 tryb pracy wzmacniacza głośnika */

#endif // board_config_ws_s3_lcd349_h
