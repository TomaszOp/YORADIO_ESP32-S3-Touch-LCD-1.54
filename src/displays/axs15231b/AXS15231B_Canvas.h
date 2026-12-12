/*  Ekran AXS15231B (QSPI, 172x640) jako płótno Adafruit_GFX z ramką w PSRAM.
    yoRadio rysuje do bufora jak do zwykłego ekranu (API Adafruit_GFX + startWrite/setAddrWindow/writePixels
    z Adafruit_SPITFT), a flush() wysyła całą ramkę przez QSPI. Panel w trybie QSPI nie przyjmuje okna
    wierszy (RASET), dlatego zawsze wysyłana jest pełna ramka paskami od góry.
    Bufor ma układ natywny 172x640; obrót na 640x172 robi Adafruit_GFX (setRotation). */
#ifndef AXS15231B_Canvas_h
#define AXS15231B_Canvas_h

#include <Adafruit_GFX.h>
#include "esp_lcd_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

class AXS15231B_Canvas : public GFXcanvas16 {
  public:
    AXS15231B_Canvas() : GFXcanvas16(172, 640, false) {}
    bool begin();               // QSPI, panel, bufory; false = błąd
    void flush();               // wysyła całą ramkę na ekran
    bool dirty() const { return _dirty; }

    void drawPixel(int16_t x, int16_t y, uint16_t color) override;
    void fillScreen(uint16_t color) override;
    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override;
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override;

    // Zgodność z Adafruit_SPITFT (VU-metr, zegar przez psFrameBuffer, presety)
    void startWrite(void) override {}
    void endWrite(void) override { _dirty = true; }
    void setAddrWindow(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
    void writePixels(uint16_t* colors, uint32_t len, bool block = true, bool bigEndian = false);

    void invertDisplay(bool i) override;
    void enableDisplay(bool enable);
    void enableSleep(bool enable);

  private:
    void _sendCmd(uint8_t cmd);

    esp_lcd_panel_io_handle_t _io = nullptr;
    esp_lcd_panel_handle_t    _panel = nullptr;
    SemaphoreHandle_t         _done = nullptr;
    uint16_t*                 _dma = nullptr; // pasek ramki w RAM wewnętrznym (DMA)
    volatile bool             _dirty = false;
    int16_t                   _wx = 0, _wy = 0, _ww = 0, _wh = 0; // okno setAddrWindow
    uint32_t                  _wpos = 0;                          // pozycja zapisu w oknie
};

#endif
