/*************************************************************************************
    AXS15231B 640x172 (Waveshare ESP32-S3-Touch-LCD-3.49 V2) – układ ekranu.
    Pochodzenie: conf/displaySSD1322conf.h (256x64) przeskalowany ×2,5 w poziomie i pionie
    (256x64 → 640x160, 12 px zapasu na pasek głośności), czcionki ×2 (1→2, 2→4), w kolorze (ścieżka TFT).
    Zmiany względem prostego skalowania (zegar 70 px jak w displayST7796conf.h jest wyższy i szerszy niż
    zegar SSD1322):
    - nazwa stacji (meta) na całą szerokość, zegar zaczyna się pod nią (y 42..112) po prawej,
    - tytuły w lewej kolumnie o szerokości 320 px (bufor zegara z sekundami: 309 px, od x 327),
    - data w osobnym wierszu pod zegarem (widżet czyści cały wiersz), stopka niżej, pasek głośności na dole,
    - pozycje poza ekranem w SSD1322 (playlBGConf top 66, namedayConf top 175) ustawione w obrębie 172 px.
    Własne zmiany: skopiuj do conf/displayAXS15231B_640conf_custom.h
*************************************************************************************/

#ifndef displayAXS15231B_640conf_h
#define displayAXS15231B_640conf_h

#define DSP_WIDTH    640
#define DSP_HEIGHT   172
#define TFT_FRAMEWDT 2
#define MAX_WIDTH    DSP_WIDTH - TFT_FRAMEWDT * 2
#define LEFT_COL     320 // szerokość lewej kolumny (tytuły): kończy się na x 322, bufor zegara zaczyna się na x 327

#define HIDE_HEAPBAR
//#define HIDE_VOL
#define HIDE_WEATHER
//#define HIDE_TITLE2
#define TITLE_FIX 0
#define bootLogoTop 20
// clang-format off
/* SROLLS  */                            /* {{ left, top, fontsize, align }, buffsize, uppercase, width, scrolldelay, scrolldelta, scrolltime } */
const ScrollConfig metaConf       PROGMEM = {{ TFT_FRAMEWDT, TFT_FRAMEWDT, 4, WA_LEFT }, 140, true, MAX_WIDTH, 5000, 5, 25 };
const ScrollConfig title1Conf     PROGMEM = {{ TFT_FRAMEWDT, 42, 2, WA_LEFT }, 140, true, LEFT_COL, 5000, 5, 25 };
const ScrollConfig title2Conf     PROGMEM = {{ TFT_FRAMEWDT, 62, 2, WA_LEFT }, 140, true, LEFT_COL, 5000, 5, 25 };
const ScrollConfig playlistConf   PROGMEM = {{ TFT_FRAMEWDT, 75, 2, WA_LEFT }, 140, true, MAX_WIDTH, 500, 5, 25 };
const ScrollConfig apTitleConf    PROGMEM = {{ TFT_FRAMEWDT+1, TFT_FRAMEWDT+1, 2, WA_CENTER }, 140, false, MAX_WIDTH-2, 0, 5, 25 };
const ScrollConfig apSettConf     PROGMEM = {{ TFT_FRAMEWDT, DSP_HEIGHT-TFT_FRAMEWDT-16, 2, WA_LEFT }, 140, false, MAX_WIDTH, 0, 5, 25 };
const ScrollConfig weatherConf    PROGMEM = {{ 50, 140, 2, WA_LEFT }, 140, true, 420, 0, 5, 25 };

/* BACKGROUNDS  */                       /* {{ left, top, fontsize, align }, width, height, outlined } */
const FillConfig   metaBGConf     PROGMEM = {{ 0, 0, 0, WA_LEFT }, 0, 0, false };
const FillConfig   volbarConf     PROGMEM = {{ TFT_FRAMEWDT, DSP_HEIGHT-TFT_FRAMEWDT-6, 0, WA_LEFT }, MAX_WIDTH, 5, true }; // pasek głośności na dole
const FillConfig  playlBGConf     PROGMEM = {{ 0, 70, 0, WA_LEFT }, DSP_WIDTH, 26, false };
//const FillConfig  heapbarConf     PROGMEM = {{ 0, DSP_HEIGHT-2, 0, WA_LEFT }, DSP_WIDTH, 2, false };

/* WIDGETS  */                           /* { left, top, fontsize, align } */
const WidgetConfig bootstrConf    PROGMEM = { 0, 140, 2, WA_CENTER };

/* FOOTER */
const WidgetConfig iptxtConf      PROGMEM = { TFT_FRAMEWDT, 142, 2, WA_LEFT };
const WidgetConfig voltxtConf     PROGMEM = { 0, 142, 2, WA_CENTER };
const WidgetConfig chtxtConf      PROGMEM = { 400, 142, 2, WA_LEFT };
const WidgetConfig rssiConf       PROGMEM = { TFT_FRAMEWDT, 142, 2, WA_RIGHT };
/* IKONA TRYBU RADIO / KARTA SD (na lewo od ikony WiFi); stuknięcie w prawy dolny róg przełącza tryb */
#define MODEICON_ENABLED
const WidgetConfig modeIconConf   PROGMEM = { 596, 146, 1, WA_LEFT }; /* lewy górny róg ikony 8x8 */
#define MODEICON_TOUCH_X 560
#define MODEICON_TOUCH_Y 132
const WidgetConfig bitrateConf    PROGMEM = { DSP_WIDTH-320, 80, 2, WA_RIGHT };    // prawy brzeg x 320 – prostokąt bufora zegara zaczyna się ok. 25 px przed cyframi

const WidgetConfig numConf        PROGMEM = { 0, 125, 70, WA_CENTER };   // duża liczba (głośność), czcionka zegara
const WidgetConfig apNameConf     PROGMEM = { 0, 45, 2, WA_CENTER };
const WidgetConfig apName2Conf    PROGMEM = { 0, 65, 2, WA_CENTER };
const WidgetConfig apPassConf     PROGMEM = { 0, 92, 2, WA_CENTER };
const WidgetConfig apPass2Conf    PROGMEM = { 0, 112, 2, WA_CENTER };
const WidgetConfig clockConf      PROGMEM = { 4, 112, 2, WA_RIGHT };    // { odstęp od prawej, linia bazowa, -, align }
const WidgetConfig namedayConf    PROGMEM = { TFT_FRAMEWDT, 80, 2, WA_LEFT };  // etykieta y 80..96, imiona 22 px niżej (102..118), nad wierszem daty
const WidgetConfig dateConf       PROGMEM = { 4, 118, 1, WA_RIGHT };    // { odstęp od prawej, top }, cały wiersz czyszczony

const WidgetConfig   bootWdtConf  PROGMEM = { 0, 112, 2, WA_CENTER };
const ProgressConfig bootPrgConf  PROGMEM = { 90, 10, 4 };
                                           //{{ left, top, fontsize, align }dimension}
const BitrateConfig fullbitrateConf PROGMEM = {{ DSP_WIDTH-320, 80, 2, WA_RIGHT }, 60 };

/* BANDS  */  /* { onebandwidth, onebandheight, bandsHspace, bandsVspace, numofbands, fadespeed } */
/* VU pod imieninami, w lewej kolumnie: dwa paski 7 px + 2 px odstępu (y 121..137), etykiety L/R od x 2 (y 117..140).
   Prawy koniec x 248: najdłuższa data ("niedziela - 30 października 2026", 384 px) zaczyna się od x 252. */
const VUBandsConfig bandsConf     PROGMEM = { 220, 7, 2, 2, 22, 6 };
/* WIDGETS  */                           /* { left, top, fontsize, align } */
const WidgetConfig vuConf         PROGMEM = { 28, 121, 1, WA_CENTER };
#define VU_CLEAR_WIDTH        250 // widgets.cpp: czyszczenie VU tylko lewej kolumny (bez daty i zegara)
#define DATE_CLEAR_OWN_WIDTH      // widgets.cpp: data czyści tylko swój obszar, nie cały wiersz (VU po lewej)

/* STRINGS  */
const char         numtxtFmt[]    PROGMEM = "%d";
const char           rssiFmt[]    PROGMEM = "WiFi %d";
const char          iptxtFmt[]    PROGMEM = "%s";
const char         voltxtFmt[]    PROGMEM = "\023\025%d%%";
const char        bitrateFmt[]    PROGMEM = "%dkBs";

/* MOVES  */                             /* { left, top, width } */
const MoveConfig    clockMove     PROGMEM = { 0, 0, -1 };
const MoveConfig   weatherMove    PROGMEM = { 0, 0, -1 };
const MoveConfig   weatherMoveVU  PROGMEM = { 0, 0, -1 };

#endif
// clang-format on
