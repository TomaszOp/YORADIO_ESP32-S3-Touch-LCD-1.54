/*  Waveshare ESP32-S3-Touch-LCD-3.49 V2 – funkcje płytki używane poza ws_s3_lcd349.cpp (ekran, wyłączanie) */
#ifndef ws_s3_lcd349_h
#define ws_s3_lcd349_h
#include "../../core/options.h"
#ifdef BOARD_WS_S3_TOUCH_LCD_349
#    include <Arduino.h>

/* Ekspander TCA9554: konfiguracja pinów i stan startowy wyjść; true = układ odpowiada */
bool ws349_exioInit();
/* Ustawia bity WS349_EXIO_* (maska) na level; pozostałe wyjścia bez zmian */
bool ws349_exioWrite(uint8_t mask, bool level);

#endif // BOARD_WS_S3_TOUCH_LCD_349
#endif // ws_s3_lcd349_h
