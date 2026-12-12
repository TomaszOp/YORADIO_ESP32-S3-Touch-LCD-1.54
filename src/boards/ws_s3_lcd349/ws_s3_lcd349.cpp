/*  Waveshare ESP32-S3-Touch-LCD-3.49 V2 (SKU 32373)
    Inicjalizacja specyficzna dla płytki, wywoływana z setup() przez yoradio_on_setup():
    - podświetlenie zgaszone (GPIO42, aktywne niskim),
    - magistrala I2C 47/48 (ekspander TCA9554, kodek ES8311, RTC, IMU),
    - TCA9554: SYS_EN (podtrzymanie zasilania), NS_MODE (wzmacniacz), LCD_RST,
    - kodek audio ES8311 (MCLK z ESP32, I2S slave).
    Opis sprzętu: pliki .md w doc/32327/ */
#include "../../core/options.h"
#ifdef BOARD_WS_S3_TOUCH_LCD_349
#    include <Arduino.h>
#    include <Wire.h>
#    include "../common/es8311.h"
#    include "ws_s3_lcd349.h"

#    ifndef WS349_CODEC_VOLUME
#        define WS349_CODEC_VOLUME 85 // 0..100, głośność sprzętowa kodeka; głośność radia reguluje yoRadio
#    endif

#    define TCA9554_REG_OUTPUT 0x01
#    define TCA9554_REG_CONFIG 0x03 // bit 1 = wejście

/* Stan startowy wyjść: LCD_RST=1, SYS_EN=1, NS_MODE=1, BL_EN=0 */
static uint8_t ws349_exioOut = WS349_EXIO_LCD_RST | WS349_EXIO_SYS_EN | WS349_EXIO_NS_MODE;

static bool ws349_exioReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(WS349_TCA9554_ADDR);
    Wire.write(reg);
    Wire.write(val);
    return Wire.endTransmission() == 0;
}

bool ws349_exioInit() {
    // Najpierw rejestr wyjść, potem konfiguracja – piny przechodzą na wyjście od razu z właściwym stanem
    bool ok = ws349_exioReg(TCA9554_REG_OUTPUT, ws349_exioOut);
    uint8_t outputs = WS349_EXIO_BL_EN | WS349_EXIO_LCD_RST | WS349_EXIO_SYS_EN | WS349_EXIO_NS_MODE;
    ok = ws349_exioReg(TCA9554_REG_CONFIG, (uint8_t)~outputs) && ok; // 0x1D: P1, P5, P6, P7 wyjścia
    return ok;
}

bool ws349_exioWrite(uint8_t mask, bool level) {
    if (level) ws349_exioOut |= mask;
    else ws349_exioOut &= ~mask;
    return ws349_exioReg(TCA9554_REG_OUTPUT, ws349_exioOut);
}

static void ws349_codecInit() {
    es8311_handle_t es = es8311_create(I2C_NUM_0, ES8311_ADDRRES_0);
    if (!es) {
        Serial.println("[WS349] ES8311 create failed");
        return;
    }
    // Audio.cpp generuje MCLK = 256 * fs, więc wystarczy ustawić stosunek 256x
    const es8311_clock_config_t clk = {
        .mclk_inverted = false,
        .sclk_inverted = false,
        .mclk_from_mclk_pin = true,
        .mclk_frequency = 16000 * 256,
        .sample_frequency = 16000,
    };
    esp_err_t err = es8311_init(es, &clk, ES8311_RESOLUTION_16, ES8311_RESOLUTION_16);
    if (err == ESP_OK) err = es8311_voice_volume_set(es, WS349_CODEC_VOLUME, NULL);
    if (err == ESP_OK) err = es8311_microphone_config(es, false);
    Serial.printf("[WS349] ES8311 init %s\n", err == ESP_OK ? "OK" : "FAILED");
}

void yoradio_on_setup() {
    // Podświetlenie zgaszone, zanim ekran dostanie obraz (V2: aktywne niskim)
    pinMode(WS349_BL_PIN, OUTPUT);
    digitalWrite(WS349_BL_PIN, HIGH);

    Wire.begin(WS349_I2C_SDA, WS349_I2C_SCL);
    Wire.setClock(400000);

    // SYS_EN jak najszybciej – bez tego płytka zasilana z akumulatora gaśnie po puszczeniu PWR
    Serial.printf("[WS349] TCA9554 init %s\n", ws349_exioInit() ? "OK" : "FAILED");

    ws349_codecInit();
}

#endif // BOARD_WS_S3_TOUCH_LCD_349
