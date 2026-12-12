/*  Ekran AXS15231B (QSPI) – Waveshare ESP32-S3-Touch-LCD-3.49 V2.
    Niskopoziomowa część (magistrala, komendy startowe, reset) wg działającego projektu Waveshare32373PlayerSd
    (src/lvgl_port.c) i doc/32327/32327_lcd.md. */
#include "../../core/options.h"
#if DSP_MODEL == DSP_AXS15231B_640
#    include "AXS15231B_Canvas.h"
#    include <Arduino.h>
#    include "driver/spi_master.h"
#    include "esp_heap_caps.h"
#    include "esp_lcd_panel_io.h"
#    include "esp_lcd_panel_ops.h"
#    include "esp_lcd_axs15231b.h"
#    include "../../boards/ws_s3_lcd349/ws_s3_lcd349.h"

#    define AXS_HOST       SPI3_HOST
#    define AXS_STRIP_ROWS 32 // wiersze natywne na jeden pasek DMA (172*32*2 = 11 KB)

static const axs15231b_lcd_init_cmd_t axs_init_cmds[] = {
    {0x11, (uint8_t[]){0x00}, 0, 100}, // wyjście z uśpienia
    {0x29, (uint8_t[]){0x00}, 0, 100}, // ekran włączony
};

static bool axs_onColorDone(esp_lcd_panel_io_handle_t io, esp_lcd_panel_io_event_data_t* edata, void* ctx) {
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR((SemaphoreHandle_t)ctx, &woken);
    return woken == pdTRUE;
}

bool AXS15231B_Canvas::begin() {
    buffer = (uint16_t*)heap_caps_malloc(WIDTH * HEIGHT * 2, MALLOC_CAP_SPIRAM);
    _dma = (uint16_t*)heap_caps_malloc(WIDTH * AXS_STRIP_ROWS * 2, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    _done = xSemaphoreCreateBinary();
    if (!buffer || !_dma || !_done) {
        Serial.println("[AXS15231B] brak pamięci na bufory");
        return false;
    }
    memset(buffer, 0, WIDTH * HEIGHT * 2);

    spi_bus_config_t buscfg = {};
    buscfg.sclk_io_num = WS349_LCD_CLK;
    buscfg.data0_io_num = WS349_LCD_D0;
    buscfg.data1_io_num = WS349_LCD_D1;
    buscfg.data2_io_num = WS349_LCD_D2;
    buscfg.data3_io_num = WS349_LCD_D3;
    buscfg.max_transfer_sz = WIDTH * AXS_STRIP_ROWS * 2;
    if (spi_bus_initialize(AXS_HOST, &buscfg, SPI_DMA_CH_AUTO) != ESP_OK) return false;

    esp_lcd_panel_io_spi_config_t io_config = {};
    io_config.cs_gpio_num = WS349_LCD_CS;
    io_config.dc_gpio_num = -1;
    io_config.spi_mode = 3;
    io_config.pclk_hz = 40 * 1000 * 1000;
    io_config.trans_queue_depth = 10;
    io_config.on_color_trans_done = axs_onColorDone;
    io_config.user_ctx = _done;
    io_config.lcd_cmd_bits = 32;
    io_config.lcd_param_bits = 8;
    io_config.flags.quad_mode = true;
    if (esp_lcd_new_panel_io_spi(AXS_HOST, &io_config, &_io) != ESP_OK) return false;

    axs15231b_vendor_config_t vendor_config = {};
    vendor_config.flags.use_qspi_interface = 1;
    vendor_config.init_cmds = axs_init_cmds;
    vendor_config.init_cmds_size = sizeof(axs_init_cmds) / sizeof(axs_init_cmds[0]);

    esp_lcd_panel_dev_config_t panel_config = {};
    panel_config.reset_gpio_num = -1; // reset przez ekspander TCA9554 (P5)
    panel_config.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB;
    panel_config.bits_per_pixel = 16;
    panel_config.vendor_config = &vendor_config;
    if (esp_lcd_new_panel_axs15231b(_io, &panel_config, &_panel) != ESP_OK) return false;

    ws349_exioWrite(WS349_EXIO_LCD_RST, true);
    delay(30);
    ws349_exioWrite(WS349_EXIO_LCD_RST, false);
    delay(250);
    ws349_exioWrite(WS349_EXIO_LCD_RST, true);
    delay(30);
    return esp_lcd_panel_init(_panel) == ESP_OK;
}

void AXS15231B_Canvas::flush() {
    if (!_panel || !buffer) return;
    _dirty = false;
    for (uint16_t y = 0; y < HEIGHT; y += AXS_STRIP_ROWS) {
        uint16_t        rows = min((uint16_t)AXS_STRIP_ROWS, (uint16_t)(HEIGHT - y));
        const uint16_t* src = buffer + (uint32_t)y * WIDTH;
        uint32_t        n = (uint32_t)rows * WIDTH;
        for (uint32_t i = 0; i < n; i++) {
            uint16_t c = src[i];
            _dma[i] = (c >> 8) | (c << 8); // panel oczekuje big-endian
        }
        // pierwszy pasek (y = 0) idzie jako RAMWR, kolejne jako RAMWRC – robi to sterownik
        esp_lcd_panel_draw_bitmap(_panel, 0, y, WIDTH, y + rows, _dma);
        xSemaphoreTake(_done, pdMS_TO_TICKS(100)); // bufor DMA wolny dopiero po wysłaniu
    }
}

void AXS15231B_Canvas::drawPixel(int16_t x, int16_t y, uint16_t color) {
    GFXcanvas16::drawPixel(x, y, color);
    _dirty = true;
}

void AXS15231B_Canvas::fillScreen(uint16_t color) {
    GFXcanvas16::fillScreen(color);
    _dirty = true;
}

void AXS15231B_Canvas::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    GFXcanvas16::drawFastVLine(x, y, h, color);
    _dirty = true;
}

void AXS15231B_Canvas::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    GFXcanvas16::drawFastHLine(x, y, w, color);
    _dirty = true;
}

void AXS15231B_Canvas::setAddrWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    _wx = x;
    _wy = y;
    _ww = w;
    _wh = h;
    _wpos = 0;
}

void AXS15231B_Canvas::writePixels(uint16_t* colors, uint32_t len, bool block, bool bigEndian) {
    if (_ww <= 0 || _wh <= 0) return;
    uint32_t total = (uint32_t)_ww * _wh;
    for (uint32_t i = 0; i < len && _wpos < total; i++, _wpos++) {
        uint16_t c = colors[i];
        if (bigEndian) c = (c >> 8) | (c << 8);
        GFXcanvas16::drawPixel(_wx + _wpos % _ww, _wy + _wpos / _ww, c);
    }
    _dirty = true;
}

void AXS15231B_Canvas::invertDisplay(bool i) {
    if (_panel) esp_lcd_panel_invert_color(_panel, i);
}

void AXS15231B_Canvas::enableDisplay(bool enable) {
    if (_panel) esp_lcd_panel_disp_on_off(_panel, enable);
}

void AXS15231B_Canvas::enableSleep(bool enable) {
    _sendCmd(enable ? 0x10 : 0x11); // SLPIN / SLPOUT
    delay(120);
}

void AXS15231B_Canvas::_sendCmd(uint8_t cmd) {
    if (!_io) return;
    // QSPI: 0x02 (zapis komendy) w najstarszym bajcie, komenda w bitach 8..15 – jak tx_param w sterowniku
    esp_lcd_panel_io_tx_param(_io, (0x02 << 24) | ((int)cmd << 8), NULL, 0);
}

#endif // DSP_MODEL == DSP_AXS15231B_640
