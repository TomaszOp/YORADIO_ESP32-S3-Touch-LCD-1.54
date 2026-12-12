# Projekt: yoRadio na Waveshare ESP32-S3-Touch-LCD-3.49 (V2, zestaw 32327 / SKU 32373) – wersja v2

Data: 2026-12-12 · Status: **projekt do akceptacji, kod nie był zmieniany**

Zmiany względem v1: folder projektu ustalony; układ ekranu oparty na istniejącym modelu yoRadio (SSD1322 256×64) zamiast nowego projektu;
nazwy env `ws154`/`ws349` zatwierdzone; sterownik QSPI z Waveshare32373PlayerSd i kontrola nazwy pliku przy OTA zatwierdzone;
OTA bez stałego IP (radio dostaje adres z DHCP) – adresowanie po nazwie mDNS.

Cel: jeden kod źródłowy yoRadio, dwa środowiska w `platformio.ini`:
- **Waveshare ESP32-S3-Touch-LCD-1.54** (SKU 33868) – obecny, działający port,
- **Waveshare ESP32-S3-Touch-LCD-3.49 V2** (SKU 32373) – nowy,

z osobnymi binarkami i działającym OTA dla obu. Etap 1: **radio + ekran**.

Oznaczenia: ✅ potwierdzone (działający kod / producent), ⚠️ do sprawdzenia na płytce.

Źródła:
- `doc/32327/*.md` (lcd, dac, touch, sd, buttons) – w folderze projektu `YORADIO_ESP32-S3-Touch-LCD-1.54/doc/32327`,
- działający odtwarzacz `Waveshare32373PlayerSd` (LVGL, esp_lcd, esp_codec_dev),
- wiki producenta: https://docs.waveshare.com/ESP32-S3-Touch-LCD-3.49,
- obecny kod `YORADIO_ESP32-S3-Touch-LCD-1.54` (src/core, src/displays, src/boards/ws_s3_lcd154, myoptions.h, platformio.ini).

---

## 1. Co potrafi płytka 3.49 (V2)

| Element | Układ / parametry | Interfejs i piny |
|---|---|---|
| SoC | ESP32-S3R8, 240 MHz, Wi-Fi + BLE ✅ | – |
| Flash / PSRAM | **16 MB** (W25Q128) / **8 MB OPI** (w układzie) ✅ | jak w 1.54 → ten sam `partitions.csv` |
| Ekran | 3,49" IPS **172×640** (natywnie pion), sterownik **AXS15231B** ✅ | **QSPI** (4 linie), SPI3_HOST, tryb 3, 40 MHz: CS 9, CLK 10, D0–D3 11–14, TE 21 (V2), **brak DC**, RST = **TCA9554 P5** |
| Podświetlenie | **GPIO42, aktywne stanem niskim** + **BL_EN = TCA9554 P1** ✅ | PWM możliwy z odwróconym wypełnieniem ⚠️ |
| Dotyk | w AXS15231B (TDDI), I2C **0x3B**, 300 kHz ✅ | **osobna magistrala**: SDA 17, SCL 18; INT = TCA9554 P0 (odpytywanie) |
| Audio wyjście | **ES8311** (I2C 0x18) ✅ | I2S: MCLK 7, BCLK 15, WS 46, DOUT 45 |
| Audio wejście | ES7210 (0x40) + 2 mikrofony | DIN 6 – nieużywane w yoRadio |
| Wzmacniacz | bez pinu GPIO; tryb przez **TCA9554 P7 (NS_MODE) = 1** ✅ | złącze głośnika MX1.25 |
| Ekspander | **TCA9554** (0x20) ✅ | P0 TP_INT, P1 BL_EN, P5 LCD_RST, **P6 SYS_EN**, P7 NS_MODE |
| Magistrala I2C „systemowa” | TCA9554, ES8311, ES7210, RTC **PCF85063** (0x51), IMU **QMI8658** (0x6B) | SDA 47, SCL 48 |
| Karta SD | slot TF, **SDMMC 1-bit** ✅ (D1–D3 nie podłączone), brak pinu CD | CLK 41, CMD 39, D0 40 (GPIO38 = D3/CS, w 1-bit nieużywany) |
| Przyciski | **BOOT = GPIO0**, **PWR = GPIO16** (oba aktywne niskim) ✅, RESET sprzętowy | PWR włącza zasilanie z akumulatora |
| Zasilanie | akumulator (w 32373: ogniwo 18650), ładowanie; **SYS_EN (P6) = 1 trzeba ustawić szybko po starcie**, inaczej płytka gaśnie po puszczeniu PWR ✅ | pomiar baterii ADC GPIO4 ⚠️ |
| USB | jedno USB-C, natywne USB ESP32-S3 (wgrywanie + log) ✅ | – |
| UART | TX 43, RX 44 (pady) | – |

### 1.1 Porównanie z 1.54 (to, co dotyka kodu)

| | 1.54 (obecny port) | 3.49 V2 |
|---|---|---|
| Ekran | ST7789 240×240, **SPI 4-wire** (SCK 38, MOSI 39, DC 45, CS 21, RST 40) | AXS15231B 172×640, **QSPI bez DC**, RST przez ekspander |
| Biblioteka ekranu | Adafruit_ST7789 (Adafruit_SPITFT) – rysowanie bezpośrednio do ekranu | **brak sterownika w Adafruit** – potrzebny nowy (rozdz. 3) |
| Odświeżanie | częściowe (okna adresowe) | **tylko pełna ramka** (QSPI nie wysyła RASET; `full_refresh` obowiązkowe) |
| Podświetlenie | GPIO46, aktywne wysokim | GPIO42 **aktywne niskim** + BL_EN na ekspanderze |
| Kodek | ES8311, I2C 41/42, PA_CTRL GPIO7 | ES8311, I2C **47/48**, wzmacniacz przez **NS_MODE (ekspander)**, GPIO7 = **MCLK** |
| Dotyk | CST816 (0x15) na tej samej magistrali co kodek | AXS15231B (0x3B) na **drugiej** magistrali (17/18) |
| SD | SDMMC 4-bit (16,15,17,18,13,14) | SDMMC **1-bit** (41,39,40) |
| Przyciski | 3 (GPIO0, 5, 4) | 2 (GPIO0, 16) |
| Podtrzymanie zasilania | GPIO2 = 1 | **TCA9554 P6 = 1** |

Wniosek: procesor, pamięć, partycje, kodek audio i cała część sieciowa/radiowa są wspólne.
Różne są: **sterownik ekranu (największa praca)**, mapa pinów, ekspander TCA9554 i dotyk.

---

## 2. Jak teraz zbudowany jest kod (to, na czym opieramy zmiany)

- `myoptions.h` (katalog główny) – **na sztywno** konfiguracja 1.54: `#define BOARD_WS_S3_TOUCH_LCD_154`,
  `DSP_MODEL DSP_ST7789_240`, piny TFT, CST816, I2S, przyciski, SDMMC.
- `src/boards/ws_s3_lcd154/` – `yoradio_on_setup()` (wywoływany z `setup()` w `main.cpp` jako słaba funkcja):
  GPIO2 = 1, `Wire.begin(42,41)`, `SPI.begin(38,-1,39,21)`, inicjalizacja ES8311 (sterownik `es8311.cpp` używa `Wire`).
- Ekran: `src/displays/dspcore.h` wybiera plik wg `DSP_MODEL`; klasa `DspCore` (`tools/commongfx.h`) **dziedziczy po
  `yoDisplay`** (= `Adafruit_ST7789`). Widżety rysują przez API Adafruit_GFX, a dodatkowo wołają
  `startWrite/setAddrWindow/writePixels/endWrite` (`widgets.cpp`: VU, zegar; `psframebuffer.h`).
  `display.cpp` w swoim wątku (rdzeń 0, co 10 ms) woła na końcu pętli `dsp.loop()` – **idealne miejsce na wysłanie ramki**.
- Układ ekranu: `src/displays/conf/displayST7789_240conf.h` (pozycje w pikselach dla 240×240).
- Audio: `Player` (biblioteka audioI2S) – `setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT, I2S_MCLK)`, tryb I2S standard, MCLK = 256·fs.
- Podświetlenie: `BRIGHTNESS_PIN` + `analogWrite()` w `config.cpp`, `display.cpp`, plugin `backlight` – zakłada logikę aktywną wysokim.
- I2C: `config.cpp` robi `Wire.begin(TS_SDA, TS_SCL)` dla dotyku/RTC.
- SD: `sdmanager.cpp` przy `SD_SDMMC_PINS` próbuje 4-bit, a potem 1-bit.
- OTA: `ArduinoOTA` (`main.cpp`, `USE_OTA true`) + webowe `/update` (`netserver.cpp`, firmware i SPIFFS);
  `platformio.ini`: env `esp32-s3-devkitc1-n16r8` + env `ota` (espota, stałe IP).
- Partycje `partitions.csv`: app0/app1 po 6 MB, SPIFFS ~3,8 MB, coredump – **pasuje 1:1 do 3.49** (też 16 MB flash).

Folder projektu (decyzja użytkownika): **`/home/tomek/Documents/PlatformIO/Projects/YORADIO_ESP32-S3-Touch-LCD-1.54/`**.

---

## 3. Ekran – proponowane rozwiązanie (najważniejsza część)

### 3.1 Wybór podejścia

| Wariant | Opis | Ocena |
|---|---|---|
| **A. Własna klasa „ekran z ramką w PSRAM”** (rekomendowany) | `yoDisplay` = klasa dziedzicząca po `GFXcanvas16(172, 640)` z Adafruit_GFX; cały yoRadio rysuje do bufora w PSRAM jak dotąd; `dsp.loop()` wysyła ramkę przez QSPI (esp_lcd + sterownik `axs15231b` z działającego projektu Waveshare32373PlayerSd), gdy coś się zmieniło | minimalne zmiany w widżetach, ten sam Adafruit_GFX i czcionki; sprawdzona część niskopoziomowa |
| B. Biblioteka Arduino_GFX (moononournation) – ma AXS15231B + QSPI | inna hierarchia klas niż Adafruit_GFX, konflikt `gfxfont.h`, trzeba by przepisać `DspCore`/widżety | odrzucam – za duża ingerencja |
| C. LVGL jak w odtwarzaczu Waveshare | inny model UI | odrzucam – to byłby nowy program |

### 3.2 Szczegóły wariantu A

**Nowy model ekranu**: `DSP_AXS15231B_640` (np. numer 29 w `options.h`), wpis w `dspcore.h`:
`TIME_SIZE 70` ⚠️ (do dobrania w układzie), `PSFBUFFER` może zostać (działa przez `writePixels`).

**Nowe pliki**:
- `src/displays/displayAXS15231B.h/.cpp` – `DspCore` dla tego ekranu (`initDisplay`, `flip`, `invert`, `sleep`, `wake`, `loop`),
- `src/displays/axs15231b/` – klasa `AXS15231B_Canvas` + kopia `esp_lcd_axs15231b.c/.h` (z `Waveshare32373PlayerSd/lib/axs15231b`;
  nagłówek `esp_lcd_touch.h` wymagany przez ten plik – lub wycięcie zależności),
- `src/displays/conf/displayAXS15231B_640conf.h` – układ ekranu 640×172 (rozdz. 3.4).

**Klasa `AXS15231B_Canvas : public GFXcanvas16`** (typedef `yoDisplay`):
- bufor **172×640 w układzie natywnym** (220 160 B w PSRAM); obrót robi sam Adafruit_GFX: `setRotation(1)` → `width()=640, height()=172`,
  odwrócenie ekranu (flip) = `setRotation(3)`. Dzięki temu **nie potrzeba bufora obrotu** (projekt Waveshare miał drugi 220 KB) i
  wysyłanie ramki to zwykłe kopiowanie pasków.
- metody z API Adafruit_SPITFT, których używa yoRadio: `startWrite()`, `endWrite()`, `setAddrWindow(x,y,w,h)`,
  `writePixels(uint16_t*, len)` – kopiują blok do bufora (z uwzględnieniem obrotu), `invertDisplay()`, `enableDisplay()`, `enableSleep()`.
- flaga **„brudna ramka”** ustawiana w `drawPixel/fillScreen/drawFastH/VLine/writePixels/endWrite`.
- `flush()`: dzieli ramkę na paski po 32 wiersze natywne (172·32·2 = 11 KB bufor **DMA w RAM wewnętrznym**), przy kopiowaniu
  **zamienia bajty** (panel oczekuje big-endian), wysyła `esp_lcd_panel_draw_bitmap()`; pierwszy pasek od y=0 (RAMWR 0x2C), kolejne
  RAMWRC 0x3C – robi to sterownik. Czeka na semafor `on_color_trans_done` przed kolejnym paskiem.
- `DspCore::loop()`: jeśli ramka brudna i minęło ≥ 40 ms od ostatniej wysyłki → `flush()` (≈ 25 kl/s; pełna ramka przez QSPI 40 MHz to
  ok. 12–15 ms ⚠️ do zmierzenia). Rysowanie i wysyłanie są w tym samym wątku wyświetlacza → brak wyścigów.

**Inicjalizacja (kolejność wg `32327_lcd.md`)**, w `yoradio_on_setup()` płytki + `DspCore::initDisplay()`:
1. GPIO42 = 1 (zgaszone, V2 aktywne niskim) jak najwcześniej,
2. TCA9554: P1 BL_EN = 0, P5 LCD_RST = 1 (wyjścia), P0 wejście,
3. `spi_bus_initialize(SPI3_HOST, …quad…)`, `esp_lcd_new_panel_io_spi()` (cmd 32 bit, param 8 bit, `quad_mode`, tryb 3, 40 MHz),
4. `esp_lcd_new_panel_axs15231b()` z listą tylko `0x11` (100 ms) i `0x29` (100 ms),
5. reset przez P5: 1 → 30 ms → 0 → 250 ms → 1 → 30 ms, `esp_lcd_panel_init()`,
6. wyczyszczenie ramki, pierwszy `flush()`, dopiero potem podświetlenie (GPIO42 = 0 / PWM, P1 = 1).

**Odwrócenie kolorów (`invert`)**: komenda 0x21/0x20 przez `esp_lcd_panel_invert_color()` ⚠️ (do sprawdzenia, czy panel w QSPI ją
honoruje; w razie czego XOR przy kopiowaniu paska – koszt pomijalny).

**Uśpienie**: 0x28 + 0x10 i zgaszenie podświetlenia; budzenie odwrotnie + pełny `flush()`.

**Pamięć**: +220 KB PSRAM (ramka) + 11 KB RAM wewnętrznego (DMA). PSRAM 8 MB – bez problemu. RAM wewnętrzny jest
ciasny (Wi-Fi + audio), dlatego pasek 32 wiersze zamiast 64 z projektu Waveshare.

### 3.3 Podświetlenie
- `BRIGHTNESS_PIN 42` + nowa opcja `BRIGHTNESS_INVERTED true` → w trzech miejscach (`config.cpp`, `display.cpp`, plugin `backlight`)
  zamiast `analogWrite(pin, v)` jedna funkcja pomocnicza `setBacklightPWM(v)` zapisująca `255 - v` przy odwróceniu.
- BL_EN (P1) ustawiane raz w inicjalizacji płytki (i zdejmowane przy uśpieniu).

### 3.4 Układ ekranu 640×172 – na bazie istniejącego modelu yoRadio

Decyzja: ekran ma pokazywać obraz generowany przez yoRadio, bierzemy **najbardziej podobny istniejący model**, bez projektowania
własnego układu od zera.

Porównanie modeli dostępnych w kodzie (proporcje 640×172 = **3,72 : 1**):

| Model w yoRadio | Rozdzielczość | Proporcje | Plik układu w tym forku | Uwagi |
|---|---|---|---|---|
| **SSD1322** | 256×64 | **4,0 : 1** | ✅ `displaySSD1322conf.h` | najbliższe proporcje; OLED mono (`DSP_OLED`, `GFXcanvas1`), małe czcionki, pogoda ukryta |
| ST7789_76 | 284×76 | 3,74 : 1 | ❌ brak (tylko numer w `options.h`) | proporcje idealne, ale pliku układu nie ma |
| ST7789_170 | 320×170 | 1,88 : 1 | ❌ brak | ta sama wysokość, połowa szerokości |
| ST7789_240 (1.54) | 240×240 | 1 : 1 | ✅ | zupełnie inny kształt |

Dwa sposoby użycia SSD1322:

**Wariant 1 (rekomendowany): kolorowy układ „SSD1322 ×2,5”.** Nowy plik `displayAXS15231B_640conf.h` powstaje mechanicznie z
`displaySSD1322conf.h`: wszystkie pozycje i szerokości × 2,5 (256×64 → 640×160, 12 px zapasu na pasek głośności), rozmiary czcionek
× 2 (1 → 2, 2 → 4), zegar z czcionki 7-segmentowej 70 px zamiast 35 px. Rozmieszczenie elementów takie samo jak na SSD1322, ale
w kolorze (zwykła ścieżka TFT, `GFXcanvas16`, motywy kolorów jak na 1.54) i można włączyć pogodę. Kod widżetów bez zmian.

**Wariant 2: dokładny obraz SSD1322 powiększony ×2.** Sterownik udaje SSD1322 (256×64, mono) i przy wysyłaniu powiększa każdy
piksel do 2×2 → 512×128 na środku, czarne marginesy 64 px po bokach i 22 px u góry i u dołu. Identyczny obraz jak na OLED,
ale tylko biało-czarny, wykorzystane ~60% ekranu, i trzeba przejść na ścieżki `DSP_OLED`/`DSP_MODEL == DSP_SSD1322` w widżetach.
Powiększenie ×2,5 nie wchodzi w grę: niecałkowita skala rozmywa czcionki (piksele na przemian 2 i 3 px).

Wspólne dla obu wariantów: lista stacji wg `playlistConf`/`playlBGConf` (po przeskalowaniu ok. 5 wierszy), ikona trybu radio/SD
w stopce, obrót 180° przez `setRotation(1/3)`.

---

## 4. Audio (radio) – 3.49

- Ten sam sterownik `es8311.cpp` (używa `Wire`), ten sam adres 0x18 → przenieść `es8311.*` z `boards/ws_s3_lcd154/` do
  wspólnego `src/boards/common/` i kompilować dla obu płytek.
- Piny: `I2S_MCLK 7`, `I2S_BCLK 15`, `I2S_LRC 46`, `I2S_DOUT 45`.
- `Wire.begin(47, 48)` (magistrala systemowa), potem TCA9554: **P6 SYS_EN = 1, P7 NS_MODE = 1**, potem `es8311_init()` jak w 1.54
  (MCLK z ESP32, ×256).
- `MUTE_PIN 255` (brak GPIO wzmacniacza). Opcjonalnie w kolejnym etapie: wyciszanie wzmacniacza przez NS_MODE ⚠️ (znaczenie P7 = 0 nie
  jest sprawdzone).
- ⚠️ **Ryzyko**: odtwarzacz Waveshare używał I2S w trybie **TDM** (bo `codec_board` konfiguruje też ES7210). yoRadio używa I2S
  **standard** i samego ES8311 (jak na 1.54) – powinno działać, bo ES7210 nie jest inicjalizowany i nie steruje zegarami, ale to pierwsza
  rzecz do sprawdzenia. Plan B: ES8311 w trybie TDM slot 0 (rejestr formatu SDP) – nie zmienia biblioteki audioI2S.
- GPIO45 i GPIO46 to piny „strapping” – Waveshare używa ich do I2S, więc po starcie są bezpieczne ✅.

---

## 5. Konfiguracja płytek: `platformio.ini` + `myoptions.h`

### 5.1 platformio.ini (propozycja)

```ini
[platformio]
default_envs = ws154

; ---- wspólne ----
[env]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.37/platform-espressif32.zip
board = esp32-s3-devkitc1-n16r8
framework = arduino
upload_speed = 460800
board_build.arduino.memory_type = qio_opi
board_build.flash_mode = qio
board_build.psram_type = opi
board_upload.flash_size = 16MB
board_upload.maximum_size = 16777216
board_build.partitions = partitions.csv        ; wspólne – OTA działa tak samo na obu
board_build.filesystem = spiffs
board_build.f_cpu = 240000000L
board_build.extra_flags = -DBOARD_HAS_PSRAM
build_unflags = -std=gnu++11
build_flags = -std=gnu++20 -fno-exceptions -Wall -Wextra -O2 -fdiagnostics-color=always -DCORE_DEBUG_LEVEL=3
extra_scripts =
    pre:copy_glcdfont.py
    post:name_firmware.py                       ; NOWY: kopiuje binarki do bin/ z nazwą płytki
lib_deps = adafruit/Adafruit GFX Library@^1.12.3, adafruit/Adafruit ILI9341@^1.6.2,
           adafruit/Adafruit ST7735 and ST7789 Library@^1.11.0, adafruit/RTClib@^2.1.4
monitor_speed = 115200
monitor_rts = 0
monitor_dtr = 0

; ---- Waveshare 1.54 ----
[env:ws154]
build_flags = ${env.build_flags} -DBOARD_WS_S3_TOUCH_LCD_154

[env:ws154_ota]
extends = env:ws154
upload_protocol = espota
upload_port = yoradio-154.local            ; nazwa mDNS; można nadpisać: --upload-port <IP>

; ---- Waveshare 3.49 V2 ----
[env:ws349]
build_flags = ${env.build_flags} -DBOARD_WS_S3_TOUCH_LCD_349
    -DARDUINO_USB_MODE=1 -DARDUINO_USB_CDC_ON_BOOT=1   ; ⚠️ konsola po natywnym USB-C (do sprawdzenia)

[env:ws349_ota]
extends = env:ws349
upload_protocol = espota
upload_port = yoradio-349.local            ; radio dostaje IP z DHCP, adresujemy po nazwie mDNS
```

- Zmiana nazwy `esp32-s3-devkitc1-n16r8` → `ws154` (zatwierdzone) oznacza jednorazowy pełny build (nowy katalog `.pio/build/ws154`).
- **OTA bez stałego IP**: ArduinoOTA ogłasza się w mDNS pod `config.store.mdnsname`. Domyślna nazwa zależna od płytki (`yoradio-154`,
  `yoradio-349`), w env `upload_port = <nazwa>.local`. Gdy mDNS w sieci nie działa: `pio run -e ws349_ota -t upload --upload-port <IP z ekranu>`
  (IP jest na ekranie radia i w routerze).
- Każde środowisko ma własny katalog `.pio/build/<env>/` → **osobne `firmware.bin` i `spiffs.bin`** automatycznie.
- Skrypt `name_firmware.py` (post) kopiuje `firmware.bin` → `bin/yoradio_ws154.bin` / `bin/yoradio_ws349.bin` (do wgrywania przez WWW).
- ⚠️ Konsola szeregowa: `board_build.extra_flags` nadpisuje flagi USB z definicji płytki; dla 3.49 trzeba sprawdzić, czy `Serial` idzie po
  USB-C (CDC). Nie zmieniam niczego dla 1.54.

### 5.2 Wybór płytki w kodzie

- Makro płytki przychodzi **tylko z `platformio.ini`** (`-DBOARD_WS_S3_TOUCH_LCD_154` / `_349`); usunąć `#define BOARD_…` z `myoptions.h`.
- Sekcje pinów przenieść do plików płytek:
  - `src/boards/ws_s3_lcd154/board_config.h` – obecne definicje z `myoptions.h` (bez zmian wartości),
  - `src/boards/ws_s3_lcd349/board_config.h` – nowe:

```c
#define DSP_MODEL       DSP_AXS15231B_640
#define BRIGHTNESS_PIN  42
#define BRIGHTNESS_INVERTED true
#define TS_MODEL        TS_MODEL_UNDEFINED     // etap 1: dotyk wyłączony; etap 2: TS_MODEL_AXS15231B (Wire1 17/18)
#define I2S_MCLK 7
#define I2S_BCLK 15
#define I2S_LRC  46
#define I2S_DOUT 45
#define BTN_LEFT   255                         // etap 2: GPIO0 (BOOT), GPIO16 (PWR)
#define BTN_CENTER 255
#define BTN_RIGHT  255
// SDC_CS 255 w etapie 1 (SD wyłączone); etap 2: SD_SDMMC_PINS 41, 39, 40 + SD_SDMMC_1BIT
```

- `myoptions.h`: zostają ustawienia wspólne (język, OTA, VU, pogoda…), a na górze:

```c
#if defined(BOARD_WS_S3_TOUCH_LCD_349)
  #include "src/boards/ws_s3_lcd349/board_config.h"
#elif defined(BOARD_WS_S3_TOUCH_LCD_154)
  #include "src/boards/ws_s3_lcd154/board_config.h"
#else
  #error "Wybierz środowisko ws154 lub ws349 w platformio.ini"
#endif
```

- `src/boards/ws_s3_lcd349/ws_s3_lcd349.cpp` – `yoradio_on_setup()` dla 3.49: GPIO42 = 1, `Wire.begin(47,48)`, TCA9554 (P6 SYS_EN = 1,
  P7 NS_MODE = 1, P1 = 0, P5 = 1), ES8311. Sterownik TCA9554: 4 rejestry przez `Wire` (wejście 0x00, wyjście 0x01, konfiguracja 0x03) –
  małe `tca9554.h/.cpp`, bez biblioteki `esp_io_expander` (prościej i jedna magistrala `Wire` dla wszystkiego).
- `config.cpp` (`Wire.begin(TS_SDA, TS_SCL)`): dla 3.49 nie wolno przestawić `Wire` na piny dotyku – dotyk dostanie `Wire1` (etap 2).
  Warunek do poprawienia, żeby na 3.49 nie ruszać `Wire`.
- Miejsca z `#ifdef BOARD_WS_S3_TOUCH_LCD_154` (`displayST7789.cpp` – obrót/inwersja, `touchscreen.cpp` – kierunek dotyku) – bez zmian,
  dotyczą tylko 1.54.

---

## 6. OTA dla dwóch płytek

| Mechanizm | Co trzeba zrobić |
|---|---|
| Partycje | **bez zmian** – `partitions.csv` wspólny (2×6 MB app + SPIFFS). Pierwsze wgranie 3.49 przez USB (w tym SPIFFS), później OTA. |
| ArduinoOTA (`espota`) | osobne env `ws154_ota` / `ws349_ota` adresowane nazwą mDNS (`yoradio-154.local` / `yoradio-349.local`), IP z DHCP. Nazwa mDNS domyślnie różna (np. `yoradio-154` / `yoradio-349`), żeby w sieci było widać, które jest które. |
| WWW `/update` | wgrywasz plik `bin/yoradio_ws154.bin` lub `bin/yoradio_ws349.bin`. **Zabezpieczenie**: w `netserver.cpp` przy pierwszym fragmencie sprawdzamy nazwę pliku – musi zawierać znacznik płytki (`ws349` / `ws154`), inaczej odmowa z komunikatem „to firmware dla innej płytki”. |
| SPIFFS (`/update` z `updatetarget=spiffs`, `uploadfs`) | zawartość `data/` wspólna dla obu – bez zmian. |
| Wyświetlanie | nazwa płytki (`BOARD_NAME`) w logu startowym i na stronie ustawień/stopce WWW – łatwo sprawdzić, co jest wgrane. |

Ryzyko bez zabezpieczenia: wgranie firmware 1.54 na 3.49 (lub odwrotnie) przez WWW/espota → czarny ekran, płytka bez SYS_EN może
gasnąć na akumulatorze. Naprawa zawsze możliwa przez USB (BOOT + RESET). Dla espota znacznika pliku nie da się sprawdzić – chronią
osobne env z osobną nazwą mDNS.

Opcja mocniejsza (później): znacznik płytki w samej binarce (stała `"YORADIO_BOARD=ws349"`) wyszukiwany w strumieniu podczas `/update`.

---

## 7. Plan pracy (etapy i kolejność)

| Krok | Zakres | Sprawdzenie |
|---|---|---|
| **0** | Refaktor bez zmiany działania 1.54: `platformio.ini` (env `ws154`, `ws154_ota`), `board_config.h` dla 1.54, `myoptions.h` z `#include`, `es8311` do `boards/common` | build `ws154`, wgranie, 1.54 działa identycznie |
| **1a** | `ws349` + `ws_s3_lcd349.cpp` (Wire 47/48, TCA9554, SYS_EN, NS_MODE, ES8311), `DSP_MODEL DSP_DUMMY` | radio gra z głośnika, Wi-Fi/WWW działa, płytka nie gaśnie na akumulatorze |
| **1b** | sterownik ekranu `AXS15231B_Canvas` + `DspCore` + inicjalizacja QSPI | test: wypełnienie kolorami, tekst, obrót 180° |
| **1c** | układ `displayAXS15231B_640conf.h` wg wariantu z rozdz. 3.4, podświetlenie PWM odwrócone | pełny ekran radia, regulacja jasności z WWW |
| **1d** | OTA: `ws349_ota`, `name_firmware.py`, kontrola nazwy pliku w `/update`, nazwa płytki w logu/WWW | OTA na obu płytkach, odmowa złej binarki |
| 2 | dotyk AXS15231B (`TS_MODEL_AXS15231B`, `Wire1` 17/18, 11-bajtowa komenda), przyciski BOOT/PWR (OneButton) + wyłączanie (SYS_EN = 0), SD 1-bit | |
| 3 (opcja) | RTC PCF85063, pomiar baterii (GPIO4), IMU (auto-obrót?), wyciszanie wzmacniacza przez NS_MODE | |

Proponuję, żeby po każdym kroku 0–1d był build obu env (`pio run -e ws154 -e ws349`) – zmiana dla 3.49 nie może zepsuć 1.54.

---

## 8. Ryzyka

| Ryzyko | Skutek | Jak ograniczyć |
|---|---|---|
| ES8311 w I2S standard zamiast TDM | brak dźwięku / szum | krok 1a z samym audio; plan B TDM slot 0 |
| `esp_lcd_axs15231b.c` z Arduino 3.3.0 vs obecne 3.3.7 | błędy kompilacji | ten sam ESP-IDF 5.5 – małe ryzyko; w razie czego własne ~150 linii wysyłania QSPI (`spi_master`) |
| Czas wysyłania pełnej ramki | przycinanie VU-metra / przewijania | limit 25 kl/s, wysyłka tylko gdy zmiana; pomiar w kroku 1b |
| RAM wewnętrzny (Wi-Fi + audio + DMA 11 KB) | brak pamięci przy streamach AAC/FLAC | pasek 32 wiersze, `HEAP_DBG` w testach |
| Konsola USB na 3.49 | brak logów | flagi `ARDUINO_USB_MODE/CDC_ON_BOOT` w env `ws349` |
| Wgranie złej binarki przez OTA | czarny ekran | rozdz. 6 |

---

## 9. Decyzje

| # | Temat | Decyzja |
|---|---|---|
| 1 | Folder projektu | `YORADIO_ESP32-S3-Touch-LCD-1.54` ✅ |
| 2 | Orientacja i układ | poziomo 640×172, obraz yoRadio na bazie najbardziej podobnego modelu (SSD1322) ✅; **wariant 1 czy 2 z rozdz. 3.4 – do decyzji** |
| 3 | Nazwy env | `ws154`, `ws154_ota`, `ws349`, `ws349_ota` ✅ |
| 4 | Sterownik QSPI | kopia `esp_lcd_axs15231b` z Waveshare32373PlayerSd ✅ |
| 5 | Zabezpieczenie OTA | kontrola nazwy pliku w `/update` ✅ |
| 6 | Adres radia 3.49 | DHCP; OTA po nazwie mDNS `yoradio-349.local` (lub `--upload-port`) ✅ |
