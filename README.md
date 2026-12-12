# yoRadio on Waveshare ESP32-S3-Touch-LCD-1.54 and ESP32-S3-Touch-LCD-3.49

<p align="center">Radio</p>
<p align="center">
  <img src="doc/images/33868_1.jpg" alt="LCD Radio" width="300">
  <img src="doc/images/www_1.jpg" alt="Interfejs WWW" width="300">
</p>
<p align="center">Player SD</p>
<p align="center">
  <img src="doc/images/33868_2.jpg" alt="LCD SD" width="300">
  <img src="doc/images/www_2.jpg" alt="Interfejs WWW" width="300">
</p>
<p align="center">ESP32-S3-Touch-LCD-3.49 (640x172)</p>
<p align="center">
  <img src="doc/images/32327_1.jpg" alt="LCD 3.49" width="600">
</p>


**[English](#english) | [Polski](#polski)**

# English

This project is a fork of [VaraiTamas/yoRadio](https://github.com/VaraiTamas/yoRadio) (version 0.8.8)
adapted to two Waveshare boards, built from one source code:

- **Waveshare ESP32-S3-Touch-LCD-1.54** (SKU 33868), environments `ws154` / `ws154_ota`,
- **Waveshare ESP32-S3-Touch-LCD-3.49** (V2, kit 32327 / SKU 32373), environments `ws349` / `ws349_ota`.

The board pins and drivers come from the manufacturer's repositories and wiki:
[waveshareteam/ESP32-S3-Touch-LCD-1.54](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-1.54),
[ESP32-S3-Touch-LCD-3.49 wiki](https://docs.waveshare.com/ESP32-S3-Touch-LCD-3.49).


## Hardware

### ESP32-S3-Touch-LCD-1.54

| Component | Chip | Pins |
|---|---|---|
| 1.54" 240x240 display | ST7789 (SPI) | SCK 38, MOSI 39, DC 45, CS 21, RST 40, backlight 46 |
| Touch | CST816 (I2C 0x15) | SDA 42, SCL 41, INT 48, RST 47 |
| Audio codec | ES8311 (I2C 0x18) | SDA 42, SCL 41 (I2C bus shared with touch), MCLK 8, BCLK 9, LRC 10, DOUT 12 |
| Amplifier | PA_CTRL | GPIO 7 |
| Battery power hold | | GPIO 2 (HIGH) |
| Case buttons | | left GPIO 0 (BOOT), middle GPIO 5 (PWR), right GPIO 4 |
| microSD card | SDMMC 4-bit (SD_MMC) | CLK 16, CMD 15, D0 17, D1 18, D2 13, D3 14 |

Module: ESP32-S3, 16 MB flash, 8 MB PSRAM (OPI). The board definition `esp32-s3-devkitc1-n16r8` is shared by both
environments in `platformio.ini`.

The board also has a QMI8658 sensor and battery measurement (ADC GPIO 1, charging GPIO 3). yoRadio does not use them.

### ESP32-S3-Touch-LCD-3.49 (V2, kit 32327 / SKU 32373)

| Component | Chip | Pins |
|---|---|---|
| 3.49" 172x640 IPS display (used landscape, 640x172) | AXS15231B (QSPI, no DC line) | CS 9, CLK 10, D0–D3 11–14, reset via TCA9554 P5 |
| Backlight | PWM, active low + enable | GPIO 42 (PWM, inverted), BL_EN = TCA9554 P1 |
| Touch | built into AXS15231B (I2C 0x3B) | separate bus: SDA 17, SCL 18 (`Wire1`), INT = TCA9554 P0 (polled) |
| Audio codec | ES8311 (I2C 0x18) | SDA 47, SCL 48, MCLK 7, BCLK 15, LRC 46, DOUT 45 |
| Amplifier | no GPIO | mode NS_MODE = TCA9554 P7 (set to 1) |
| I/O expander | TCA9554 (I2C 0x20) | SDA 47, SCL 48 |
| Battery power hold | | SYS_EN = TCA9554 P6 (set to 1 right after start) |
| Case buttons | | BOOT GPIO 0, PWR GPIO 16 (both active low) |
| microSD card | SDMMC 1-bit (SD_MMC) | CLK 41, CMD 39, D0 40 (D1–D3 and card detect are not wired) |

Module: ESP32-S3R8, 16 MB flash, 8 MB PSRAM (OPI), the same partition table as the 1.54.
The board also has an ES7210 microphone ADC, a PCF85063 RTC and a QMI8658 sensor. yoRadio does not use them.

## Two boards from one code

The board is selected by the PlatformIO environment, not by editing `myoptions.h`:

| Environment | Board | Upload |
|---|---|---|
| `ws154` (default) | ESP32-S3-Touch-LCD-1.54 | USB |
| `ws154_ota` | ESP32-S3-Touch-LCD-1.54 | WiFi (ArduinoOTA) |
| `ws349` | ESP32-S3-Touch-LCD-3.49 | USB |
| `ws349_ota` | ESP32-S3-Touch-LCD-3.49 | WiFi (ArduinoOTA) |

- Each environment sets a flag (`-DBOARD_WS_S3_TOUCH_LCD_154` or `-DBOARD_WS_S3_TOUCH_LCD_349`). `myoptions.h` includes
  the matching `src/boards/<board>/board_config.h` with the pins, display, touch, codec, buttons and SD card.
  `myoptions.h` keeps only the settings shared by both boards (language, OTA, VU, weather...).
- Each environment has its own build directory, so there is a separate `firmware.bin` and `spiffs.bin` for each board:
  `.pio/build/ws154/` and `.pio/build/ws349/`.
- The ES8311 codec driver is shared: `src/boards/common/es8311.*`.
- The serial console (`Serial`) runs on the native USB-C port (`/dev/ttyACM*`) on both boards
  (`ARDUINO_USB_MODE=1`, `ARDUINO_USB_CDC_ON_BOOT=1`), so the full boot log (`##[BOOT]#`) is visible in the monitor.

## What was changed

Changes compared to the original [VaraiTamas/yoRadio](https://github.com/VaraiTamas/yoRadio) 0.8.8, in three groups:

- **A. Shared by both boards** – common code (`src/core`, `src/displays/widgets`, `src/audioI2S`, `locale`, `data/www`,
  `platformio.ini`); it works the same on the 1.54 and the 3.49,
- **B. Only ESP32-S3-Touch-LCD-1.54** – `src/boards/ws_s3_lcd154/`, the ST7789 display and the CST816 touch,
- **C. Only ESP32-S3-Touch-LCD-3.49** – `src/boards/ws_s3_lcd349/`, the AXS15231B display and touch, buttons, backlight.

Board-specific code is compiled only for its environment (`BOARD_WS_S3_TOUCH_LCD_154` / `_349`, the display and
touch model), so a change for one board does not affect the other.

### A. Shared by both boards

#### Settings (`myoptions.h`)

Board pins are now in `src/boards/<board>/board_config.h`; `myoptions.h` keeps the settings shared by both boards:

- Both encoders disabled, because their pins conflicted with the board.
- `ENCODERS_INDEPENDENT` commented out. This option blocked switching the station list by holding a button.
- Interface language, name days and time announcements changed from HU to PL.

#### SD card over SDMMC

- `src/core/sdmanager.h`, `src/core/sdmanager.cpp`: when `SD_SDMMC_PINS` is defined, `SDManager` inherits from
  `fs::SDMMCFS` (SD_MMC) instead of `fs::SDFS` (SD over SPI), and `start()` sets the pins and mounts the card through SD_MMC
  (20 MHz). Without this option it works as before over SPI.
- `SD_SDMMC_1BIT` (used by the 3.49) mounts the card directly in 1-bit mode, setting the pins before every attempt.

#### Audio

- `src/core/options.h`: new option `I2S_MCLK` (default -1, unused).
- `src/core/player.cpp` passes `I2S_MCLK` to `setPinout()`. The audio library generates MCLK = 256 x fs.
- `src/boards/common/es8311.cpp/.h`, `es8311_reg.h` (shared by both boards) are the Espressif ES8311 driver (Apache-2.0), copied from the Waveshare examples.
  In the header `driver/i2c.h` was replaced with `hal/i2c_types.h`.

#### Polish characters, station names, dates and ID3 tags

- Polish characters on screen: `copy_glcdfont.py` (in `platformio.ini` as `extra_scripts = pre:...`) copies the 5x7
  font from `locale/glcdfont/PL, SK, DE, RO, S, A/glcdfont.c` into the Adafruit GFX library in `.pio/libdeps` before
  every build. `utf8Pol.cpp` maps ą, ę, ł etc. to characters of this font, and the stock GFX font showed other symbols
  in their place. The original yoRadio says to copy this file by hand, and the copy disappears when the libraries are
  reinstalled.
- Station name without Polish diacritics while playing: many stations send the name without Polish letters in the
  stream metadata (`icy-name`, `StreamTitle`), e.g. "Radio PLONSK 93,6 FM", although the playlist says "Radio Płońsk".
  After STOP the screen went back to the playlist name, which is why the diacritics were visible then.
  `Config::setTitle()` and `Config::setStation()` in `src/core/config.cpp` now check whether the stream text starts
  with the playlist name written without diacritics (case-insensitive). If it does, that beginning is replaced with the
  playlist name and the rest is kept: "Radio Płońsk 93,6 FM". Other stream texts (e.g. a station description without
  diacritics) cannot be corrected.
- **ID3 tags in Windows-1250**: Polish tags saved as "ISO-8859-1" are decoded as CP1250 (`ID3_LATIN_AS_CP1250 true`
  in `myoptions.h`), e.g. "Fabryka Małp" instead of "Fabryka Ma³p". UTF-8 and UTF-16 tags and stream titles are unchanged.
- **Date in Polish**: months in the genitive case, e.g. "12 grudnia" instead of "12 grudzień" (`locale/displayL10n_pl.h`).

#### Web page

- `data/www/style.css.gz`: on a phone (width up to 480 px) the station list in the player has a fixed height
  (60 % of the screen, min. 260 px), and the whole page scrolls. Previously the list only got the remaining space
  and shrank, even to a single item, when the song title wrapped to another line.
- `data/www/player.html.gz`: the gap below the station search field reduced from 90 px to 8 px. The genre drop-down
  is shown over the station list, so it does not need reserved space.
- `data/www/script.js.gz`: when no station in `playlist.csv` has a genre (4th column), the genre drop-down is
  hidden, and the field's label and hint only mention searching by name. After genres are added the filter
  comes back automatically.
- `data/www/style.css.gz`: long names without spaces (e.g. a stream URL instead of a station name) wrap to the next
  line. Previously they stretched the page on a phone to about 800 px width, so the whole page was scaled down
  and the icons changed size. On touch screens buttons no longer stay highlighted after a tap.
- `data/www/style.css.gz`: on a phone (up to 480 px) the player's side margins reduced from 40 px to 16 px
  on each side, so the buttons and the station list are wider. The minimum page width reduced from 333 px to
  300 px, so on 320 px screens the page no longer scrolls sideways. The search field uses a 16 px font, and the
  genre drop-down is taller (up to half the screen instead of 80 px, i.e. about two items) and has larger
  tap targets.
- `data/www/style.css.gz`: on a phone (up to 600 px) the playlist editor opens full screen, and each station is
  a card: number, checkbox, name and preview in the first row, URL in the second, volume and genre in the third.
  Previously the editor was an 880 px wide table, scrolled sideways, with a hidden close button. The
  Import/Export/Add/Remove/Save buttons wrap to the next row.
- `data/www/player.html.gz`, `data/www/script.js.gz`: shorter hint in the search field ("Station name or
  genre"), because the longer one was cut off on a phone. After choosing a genre from the list its name appears in the
  field as a hint, so you can see which filter is active.
- `data/www/script.js.gz`: switching between radio and SD card works without reloading the page. After clicking the card
  icon the globe icon (back to radio) appears right away, whereas previously the same icon came back. When the
  connection to the page drops during a mode change, the page fetches the current state and list by itself after
  reconnecting.
- `data/www/script.js.gz`: the station list no longer disappears when changing stations. When the radio is busy
  (connecting to a station or reading the card) and fetching the list fails, the page keeps the previous list and
  retries every 2 s (up to 5 times). Previously the list stayed empty until the page was reloaded. The list is fetched
  again only after a radio/SD mode change, not on every reconnect.

#### Player

- `src/core/player.cpp`: when switching through several stations quickly, the player connects only to the last one
  selected. Previously every station-change command waited in a queue and the radio connected to each station in turn
  (up to about 6 s each), which could mean up to a minute of silence.
- `src/audioI2S/audiolib_structs.hpp`: I2S DMA buffer increased from 16x192 to 16x512 frames (~185 ms instead of ~70 ms
  of audio). This is meant to reduce audio dropouts when opening web pages (e.g. options), when reading files from SPIFFS
  briefly stalls the decoder loop.
- `src/core/config.cpp` (`initPlaylistMode`): when the radio boots in SD card mode and there is no card, it falls back
  to internet radio and loads the station list normally. Previously the function returned before setting `_bootDone`,
  so until the next restart every switch to the card only changed the mode. The card was then not indexed
  (empty list, "SD indexing" screen), and the page did not receive the new state.
- The SD card is browsed by folder (`src/core/sdmanager.cpp`, `config.cpp/.h`, `player.cpp`, `controls.cpp`,
  `options.h`). The list contains only the current folder: ".." at the top (go up, not shown in the root folder), then
  subfolders as `[name]` and audio files, each group in alphabetical order. The program reads only the names in that one
  folder, so the list loads immediately, even on a large card. Previously it scanned the whole card up to 3 levels
  deep, which with many files took about a minute and blocked the radio and the page.
  - Selecting a folder (on the page or with a button on the radio) loads its list and plays nothing. On the radio
    screen the list stays open, with the cursor on the first file.
  - Next, previous, automatic advance at the end of a track and shuffle work only on files in the current
    folder. After the last file playback starts again from the first. If the folder was changed during playback, the
    first file of the new folder plays after the current track.
  - After entering card mode (also after a restart) the root folder always starts: `/music` (option `SD_SCAN_DIR`), or,
    if it does not exist, the card's root folder. Hidden folders, `System Volume Information`, `/data` (where the radio
    stores its list) and folders containing a `.nomedia` file are skipped.
  - A file path can be at most 169 characters long (`BUFLEN`); the radio will not open a longer one.
- `src/displays/widgets/widgets.cpp/.h`, `src/core/display.cpp`: the list on the radio screen is re-read every time
  it is opened. With `PLAYLIST_SCROLL_MOVING_CURSOR` the widget remembered the list page and re-read it only
  when the page changed, so after switching radio/SD or the card folder it showed radio stations or the previous folder.
- `data/www/script.js.gz`, `data/www/style.css.gz`: in the SD card list folders have a folder icon and a bold name,
  and ".." has an arrow icon. After a folder change the page loads the new list by itself.
- a station whose server accepts the connection but sends nothing is retried 3 times and then stopped with an error
  on the screen (`src/audioI2S/Audio.cpp`). Previously the audio library reset its retry counter on every
  reconnect and connected forever;
- the player takes all waiting commands from its queue in one pass, and background commands (VU, SD check) are sent
  without waiting (`src/core/player.cpp`, `timekeeper.cpp`). Previously the queue filled up during a dead stream
  and station changes from the web page were silently lost.

#### Touch, boot log, OTA in SD mode

- **Touch**: a swipe switches to the volume or list screen only if it is not already shown, and touch requests to the
  display never wait for a full queue (`src/core/touchscreen.cpp`, `Display::putRequest(..., noWait)`). Previously
  every 20 ms of swiping redrew the whole page and could stall the radio for a few seconds.
- **Boot log**: no `Invalid IO 255` and `IO 7 is not set as GPIO` errors (unused buttons and `POWER_LED` are not
  configured, `MUTE_PIN` is set as output before its first write), no second `Wire.begin()` when the board already
  started I2C (`BOARD_INITS_I2C`). The log shows how much of SPIFFS is used and whether it had to be formatted
  (`SPIFFS mount failed -> formatting`).
- **OTA in SD mode**: in SD card mode WiFi connects in the background, so ArduinoOTA and mDNS start only after the
  connection (`src/main.cpp`, `src/core/network.cpp`). Previously `Failed starting MDNS` appeared and the
  `yoradio-XXXXXX.local` name did not work.

#### Uploading over WiFi (OTA)

Firmware and the file system can be uploaded wirelessly while the radio is on the network (`USE_OTA true` in `myoptions.h`):
- **From PlatformIO:** use `ws154_ota` or `ws349_ota` (`upload_protocol = espota`). The radio gets its IP from DHCP,
  so `upload_port` holds the mDNS name shown in the boot log (`OTA server at: yoradio-XXXXXX.local`). Enter your
  radio's name there, or give the IP on the command line with `--upload-port 192.168.x.x`.
  In VS Code select the environment in the bottom bar and use the usual Upload / Upload Filesystem Image buttons.
  If you set `OTA_PASS` in `myoptions.h`, uncomment `upload_flags = --auth=...`.
- **From the browser:** the radio's update page (form with a firmware / SPIFFS choice) accepts
  `.pio/build/ws154/firmware.bin` or `.pio/build/ws349/firmware.bin` (make sure it matches the board) and `spiffs.bin`.
- `src/main.cpp`: SPIFFS is unmounted before a file system upload over ArduinoOTA.

#### Uploading

- `platformio.ini`: `upload_speed = 460800`. At higher speeds uploading over native USB kept failing.
- If uploading fails, force download mode: unplug USB, hold the left button (BOOT), plug USB in
  and release the button.
- The web file system (`data/`) can also be uploaded through the browser while the radio is on the network.

Commands for both boards (the first upload of a board must be over USB):

```bash
~/.platformio/penv/bin/pio run -e ws154 -t upload        # 1.54 firmware over USB
~/.platformio/penv/bin/pio run -e ws154 -t uploadfs      # 1.54 web files (SPIFFS) over USB
~/.platformio/penv/bin/pio run -e ws349 -t upload        # 3.49 firmware over USB
~/.platformio/penv/bin/pio run -e ws349 -t uploadfs      # 3.49 web files (SPIFFS) over USB
~/.platformio/penv/bin/pio run -e ws349_ota -t upload    # 3.49 over WiFi (mDNS name from platformio.ini)
~/.platformio/penv/bin/pio run -e ws349_ota -t upload --upload-port 192.168.x.x   # over WiFi by IP
~/.platformio/penv/bin/pio device monitor -e ws349       # serial log over USB-C
```

> **Note:** if the web page is missing after `uploadfs`, check the boot log line `SPIFFS mounted (used/total bytes)`.
> The web page files can also be uploaded through the browser: open `http://<radio-IP>/` and select the files from
> `data/www/` and `data/data/playlist.csv`.

### B. Only ESP32-S3-Touch-LCD-1.54

#### Pins (`src/boards/ws_s3_lcd154/board_config.h`)

- Set the board, the `DSP_ST7789_240` display (instead of the `DSP_SSD1322` OLED) and the display, touch and I2S pins
  from the table above.
- Added `I2S_MCLK 8`, because the ES8311 codec needs an MCLK clock from the ESP32.
- `MUTE_PIN 7` / `MUTE_VAL LOW` turns the amplifier on during playback and off after stopping.
- Buttons arranged to match the case: `BTN_LEFT 0`, `BTN_CENTER 5`, `BTN_RIGHT 4`.
- microSD card enabled: `SDC_CS 14` and `SD_SDMMC_PINS 16, 15, 17, 18, 13, 14` (CLK, CMD, D0, D1, D2, D3, following
  the Waveshare `07_sd_card_test` example). The slot is wired to the native SDMMC interface, so the card works through
  the SD_MMC library in 4-bit mode. If that fails, the program tries 1-bit mode. `SDC_CS` is only used here to
  enable card support. The first version used SPI mode (`SD_SPIPINS`), but the card initialised with errors
  (`APP_OP_COND failed`, `f_mount failed`) and the radio froze after switching to the card. Because the radio remembers
  the selected mode, it then froze on every boot until the card was removed.

#### Board initialisation: `src/boards/ws_s3_lcd154/`

- `ws_s3_lcd154.cpp` implements `yoradio_on_setup()`, called at the start of `setup()`. The function:
  - sets GPIO 2 high (battery power hold; has no effect when powered from USB),
  - starts I2C on pins 42/41,
  - starts the display SPI on pins 38/39 before the Adafruit library does,
  - initialises the ES8311 codec: MCLK from the pin at a 256x ratio, 16-bit I2S, hardware volume 85 %
    (`WS154_CODEC_VOLUME`), microphone off.

#### ST7789 240x240 display

- `src/displays/dspcore.h` got a new branch for `DSP_ST7789_240`. This fork previously supported only the 320x240 ST7789.
- `src/displays/displayST7789.h` includes the 240x240 configuration.
- `src/displays/conf/displayST7789_240conf.h` (new file) is the screen layout for 240x240. It is based on
  `displayST7789conf.h` from the fork and `displayST7789_240conf.h` from [e2002/yoradio](https://github.com/e2002/yoradio).
- `src/displays/displayST7789.cpp`:
  - on this board colours are inverted by default, as in `DSP_ST7789_170`, so that they display correctly;
  - the screen is rotated 180° by default to match its position in the case. The "flip screen" option in the web settings
    restores 0° orientation.
  - The image offset in ST7789 memory stays at the Adafruit library default. A different setting shifted the image
    by 80 px.
- `platformio.ini`: added the `adafruit/Adafruit ST7735 and ST7789 Library` library.

#### CST816 touch

- `src/core/options.h`: new constant `TS_MODEL_CST816 4`.
- `src/core/touchscreen.cpp` has a new driver. After reset (pin 47) it disables the chip's auto-sleep and every 20 ms
  reads registers 0x02–0x06 (finger count, X, Y). Coordinates rotate together with the screen, so touch is also
  rotated 180° by default. The "flip touch" option restores it.
- `src/core/config.cpp`: for CST816, I2C is initialised and the bus is scanned. The boot log shows the addresses
  found, e.g. 0x15 and 0x18.

### C. Only ESP32-S3-Touch-LCD-3.49

- **Board initialisation** (`src/boards/ws_s3_lcd349/`): `yoradio_on_setup()` turns the backlight off, starts I2C on
  47/48, sets the TCA9554 expander (first the outputs: SYS_EN = 1 keeps battery power, NS_MODE = 1 enables the speaker
  amplifier, LCD_RST = 1, BL_EN = 0, then the pin directions) and initialises the ES8311 codec exactly as on the 1.54
  (standard I2S, MCLK = 256 x fs). The boot log shows `[WS349] TCA9554 init OK` and `[WS349] ES8311 init OK`.
- **Display** (`src/displays/axs15231b/`, `src/displays/displayAXS15231B.*`, new model `DSP_AXS15231B_640`):
  - the AXS15231B panel driver (esp_lcd, QSPI) is copied from the Waveshare example, without the touch part;
  - the whole picture is drawn into a 640x172 frame buffer in PSRAM (`AXS15231B_Canvas`, based on `GFXcanvas16`),
    so all yoRadio widgets work unchanged. The display thread sends the full frame to the panel in 32-row strips,
    at most every 40 ms and only after a change (in QSPI mode the panel accepts only full frames);
  - only the display thread talks to the panel. Sleep, wake and colour inversion requested from other threads
    (e.g. the player on every station change, the web page) are only recorded and executed by the display thread.
    Previously two threads using the QSPI bus at the same time froze the radio when changing stations;
  - the screen layout (`src/displays/conf/displayAXS15231B_640conf.h`) is the SSD1322 (256x64) layout scaled x2.5
    and in colour, with fonts x2 and a 70 px clock: station name across the full width, title, artist, name days and
    bitrate in the left column, the clock with seconds on the right, the date below it, then the footer, the VU meter
    under the name days and the volume bar at the bottom. The date clears only its own area (`DATE_CLEAR_OWN_WIDTH`)
    and the VU meter only the left column (`VU_CLEAR_WIDTH`), so they do not erase each other.
- **Backlight**: `BRIGHTNESS_PIN 42` with the new option `BRIGHTNESS_INVERTED` (`src/core/backlightpwm.h`), because the
  backlight is active low. 0 % turns it off, 100 % is full brightness. The backlight is switched on only after the
  first frame, so no garbage is visible at start. Brightness, screen off and the screensaver work from the web page.
- **SD card**: SDMMC in 1-bit mode only (`SD_SDMMC_1BIT`), pins 41/39/40. Card removal is detected by reading a
  sector every 2 s.
- **Touch**: new model `TS_MODEL_AXS15231B`, read over `Wire1` (SDA 17, SCL 18, 300 kHz), polled every 20 ms.
  The same gestures as on the 1.54 (see "Button controls"). The "flip touch" option rotates it by 180°.
  A tap in the bottom right corner (radio/SD icon next to WiFi) switches the mode, as on the 1.54.
- **Buttons**: two buttons with their own layout (`BTN_NAV_2KEYS`), see "Button controls".

## Button controls

### ESP32-S3-Touch-LCD-1.54

| Button | Click | Hold | Double click |
|---|---|---|---|
| Left (GPIO 0) | volume down / up the list | volume down continuously / scroll | previous station |
| Middle (GPIO 5) | start/stop, confirm station | opens and closes the station list | – |
| Right (GPIO 4) | volume up / down the list | volume up continuously / scroll | next station |

When the station list or the SD card's files and folders are on screen, the left and right buttons move the cursor up and down,
holding scrolls the list, and the middle button selects the item. A double click on left or right then moves the cursor
by two items, and on the volume screen changes the volume by two steps. Previously (`src/core/controls.cpp`, `onBtnDoubleClick`)
it was ignored outside the player screen, so the cursor lost steps when pressing quickly.

Touch: swiping left/right changes the volume, swiping up/down opens and scrolls the station list,
a tap is start/stop or confirm.

GPIO 5 is also the hardware power button. When running on battery, a long hold may
turn the board off.

### ESP32-S3-Touch-LCD-3.49

| Button | Click | Double click | Hold |
|---|---|---|---|
| PWR (GPIO 16) | previous station / file; on a list: cursor up | jump to the top of the station / file list | stop / play |
| BOOT (GPIO 0) | next station / file; on a list: cursor down | on the player screen: switch radio ↔ SD card; on a list: close it | on the player screen: open the station / file list; on a list: play the station / file or enter the folder (".." goes up) |

A single click reacts after about 0.3 s, because the program waits for a possible double click.
On the screensaver or another screen a click returns to the player screen.

Touch works the same on both boards: swiping left/right changes the volume, swiping up/down opens and scrolls the
station or file list, a tap is start/stop or confirm, holding for more than 1 s opens or closes the list,
and a tap on the radio/SD icon in the bottom right corner switches the mode.

## Build

```bash
~/.platformio/penv/bin/pio run -e ws154
~/.platformio/penv/bin/pio run -e ws349
```

Firmware: `.pio/build/ws154/firmware.bin` and `.pio/build/ws349/firmware.bin`. Web image (`-t buildfs`):
`.pio/build/<env>/spiffs.bin`.

---

# Polski

Ten projekt to fork [VaraiTamas/yoRadio](https://github.com/VaraiTamas/yoRadio) (wersja 0.8.8)
przystosowany do dwóch płytek Waveshare, budowanych z jednego kodu:

- **Waveshare ESP32-S3-Touch-LCD-1.54** (SKU 33868), środowiska `ws154` / `ws154_ota`,
- **Waveshare ESP32-S3-Touch-LCD-3.49** (V2, zestaw 32327 / SKU 32373), środowiska `ws349` / `ws349_ota`.

Piny i sterowniki płytek pochodzą z repozytoriów i wiki producenta:
[waveshareteam/ESP32-S3-Touch-LCD-1.54](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-1.54),
[wiki ESP32-S3-Touch-LCD-3.49](https://docs.waveshare.com/ESP32-S3-Touch-LCD-3.49).


## Sprzęt

### ESP32-S3-Touch-LCD-1.54

| Element | Układ | Piny |
|---|---|---|
| Wyświetlacz 1,54" 240x240 | ST7789 (SPI) | SCK 38, MOSI 39, DC 45, CS 21, RST 40, podświetlenie 46 |
| Dotyk | CST816 (I2C 0x15) | SDA 42, SCL 41, INT 48, RST 47 |
| Kodek audio | ES8311 (I2C 0x18) | SDA 42, SCL 41 (wspólna magistrala I2C z dotykiem), MCLK 8, BCLK 9, LRC 10, DOUT 12 |
| Wzmacniacz | PA_CTRL | GPIO 7 |
| Podtrzymanie zasilania z akumulatora | | GPIO 2 (HIGH) |
| Przyciski na obudowie | | lewy GPIO 0 (BOOT), środkowy GPIO 5 (PWR), prawy GPIO 4 |
| Karta microSD | SDMMC 4-bit (SD_MMC) | CLK 16, CMD 15, D0 17, D1 18, D2 13, D3 14 |

Moduł: ESP32-S3, 16 MB flash, 8 MB PSRAM (OPI). Definicja płytki `esp32-s3-devkitc1-n16r8` jest wspólna dla obu
środowisk w `platformio.ini`.

Na płytce są też czujnik QMI8658 oraz pomiar baterii (ADC GPIO 1, ładowanie GPIO 3). yoRadio ich nie używa.

### ESP32-S3-Touch-LCD-3.49 (V2, zestaw 32327 / SKU 32373)

| Element | Układ | Piny |
|---|---|---|
| Wyświetlacz IPS 3,49" 172x640 (używany poziomo, 640x172) | AXS15231B (QSPI, bez linii DC) | CS 9, CLK 10, D0–D3 11–14, reset przez TCA9554 P5 |
| Podświetlenie | PWM aktywne niskim + włącznik | GPIO 42 (PWM odwrócony), BL_EN = TCA9554 P1 |
| Dotyk | wbudowany w AXS15231B (I2C 0x3B) | osobna magistrala: SDA 17, SCL 18 (`Wire1`), INT = TCA9554 P0 (odpytywanie) |
| Kodek audio | ES8311 (I2C 0x18) | SDA 47, SCL 48, MCLK 7, BCLK 15, LRC 46, DOUT 45 |
| Wzmacniacz | bez GPIO | tryb NS_MODE = TCA9554 P7 (ustawiony na 1) |
| Ekspander | TCA9554 (I2C 0x20) | SDA 47, SCL 48 |
| Podtrzymanie zasilania z akumulatora | | SYS_EN = TCA9554 P6 (ustawiany na 1 zaraz po starcie) |
| Przyciski na obudowie | | BOOT GPIO 0, PWR GPIO 16 (oba aktywne niskim) |
| Karta microSD | SDMMC 1-bit (SD_MMC) | CLK 41, CMD 39, D0 40 (D1–D3 i wykrywanie karty nie są podłączone) |

Moduł: ESP32-S3R8, 16 MB flash, 8 MB PSRAM (OPI), ta sama tablica partycji co w 1.54.
Na płytce są też przetwornik mikrofonów ES7210, zegar RTC PCF85063 i czujnik QMI8658. yoRadio ich nie używa.

## Dwie płytki z jednego kodu

Płytkę wybiera środowisko PlatformIO, a nie edycja `myoptions.h`:

| Środowisko | Płytka | Wgrywanie |
|---|---|---|
| `ws154` (domyślne) | ESP32-S3-Touch-LCD-1.54 | USB |
| `ws154_ota` | ESP32-S3-Touch-LCD-1.54 | WiFi (ArduinoOTA) |
| `ws349` | ESP32-S3-Touch-LCD-3.49 | USB |
| `ws349_ota` | ESP32-S3-Touch-LCD-3.49 | WiFi (ArduinoOTA) |

- Każde środowisko ustawia flagę (`-DBOARD_WS_S3_TOUCH_LCD_154` albo `-DBOARD_WS_S3_TOUCH_LCD_349`). `myoptions.h`
  dołącza odpowiedni `src/boards/<płytka>/board_config.h` z pinami, ekranem, dotykiem, kodekiem, przyciskami i kartą SD.
  W `myoptions.h` zostają tylko ustawienia wspólne dla obu płytek (język, OTA, VU, pogoda...).
- Każde środowisko ma własny katalog budowania, więc dla każdej płytki jest osobny `firmware.bin` i `spiffs.bin`:
  `.pio/build/ws154/` i `.pio/build/ws349/`.
- Sterownik kodeka ES8311 jest wspólny: `src/boards/common/es8311.*`.
- Konsola (`Serial`) działa na obu płytkach przez natywne USB-C (`/dev/ttyACM*`)
  (`ARDUINO_USB_MODE=1`, `ARDUINO_USB_CDC_ON_BOOT=1`), więc w monitorze widać cały log startowy (`##[BOOT]#`).

## Co zmieniono

Zmiany względem oryginału [VaraiTamas/yoRadio](https://github.com/VaraiTamas/yoRadio) 0.8.8, w trzech grupach:

- **A. Wspólne dla obu płytek** – wspólny kod (`src/core`, `src/displays/widgets`, `src/audioI2S`, `locale`, `data/www`,
  `platformio.ini`); działa tak samo na 1.54 i na 3.49,
- **B. Tylko ESP32-S3-Touch-LCD-1.54** – `src/boards/ws_s3_lcd154/`, wyświetlacz ST7789 i dotyk CST816,
- **C. Tylko ESP32-S3-Touch-LCD-3.49** – `src/boards/ws_s3_lcd349/`, wyświetlacz i dotyk AXS15231B, przyciski, podświetlenie.

Kod konkretnej płytki kompiluje się tylko w jej środowisku (`BOARD_WS_S3_TOUCH_LCD_154` / `_349`, model ekranu
i dotyku), więc zmiana dla jednej płytki nie wpływa na drugą.

### A. Wspólne dla obu płytek

#### Ustawienia (`myoptions.h`)

Piny płytek są teraz w `src/boards/<płytka>/board_config.h`; w `myoptions.h` zostały ustawienia wspólne dla obu płytek:

- Wyłączono oba enkodery, bo ich piny kolidowały z płytką.
- Zakomentowano `ENCODERS_INDEPENDENT`. Ta opcja blokowała przełączanie listy stacji przytrzymaniem przycisku.
- Język interfejsu, imieniny i zapowiedzi czasu zmieniono z HU na PL.

#### Karta SD przez SDMMC

- `src/core/sdmanager.h`, `src/core/sdmanager.cpp`: gdy zdefiniowane jest `SD_SDMMC_PINS`, `SDManager` dziedziczy po
  `fs::SDMMCFS` (SD_MMC) zamiast `fs::SDFS` (SD przez SPI), a `start()` ustawia piny i montuje kartę przez SD_MMC
  (20 MHz). Bez tej opcji działa po staremu przez SPI.
- `SD_SDMMC_1BIT` (używane przez 3.49) montuje kartę od razu w trybie 1-bitowym, ustawiając piny przed każdą próbą.

#### Audio

- `src/core/options.h`: nowa opcja `I2S_MCLK` (domyślnie -1, nieużywana).
- `src/core/player.cpp` przekazuje `I2S_MCLK` do `setPinout()`. Biblioteka audio generuje MCLK = 256 x fs.
- `src/boards/common/es8311.cpp/.h`, `es8311_reg.h` (wspólne dla obu płytek) to sterownik ES8311 firmy Espressif (Apache-2.0), skopiowany z przykładów Waveshare.
  W nagłówku zamieniono `driver/i2c.h` na `hal/i2c_types.h`.

#### Polskie znaki, nazwy stacji, daty i tagi ID3

- Polskie znaki na ekranie: `copy_glcdfont.py` (w `platformio.ini` jako `extra_scripts = pre:...`) przed każdą
  kompilacją kopiuje czcionkę 5x7 z `locale/glcdfont/PL, SK, DE, RO, S, A/glcdfont.c` do biblioteki Adafruit GFX
  w `.pio/libdeps`. `utf8Pol.cpp` zamienia ą, ę, ł itd. na znaki z tej czcionki, a zwykła czcionka GFX pokazywała
  w ich miejscu inne symbole. Oryginalny yoRadio każe skopiować ten plik ręcznie, a kopia znika przy ponownej
  instalacji bibliotek.
- Nazwa stacji bez ogonków podczas grania: wiele stacji wysyła w metadanych strumienia (`icy-name`, `StreamTitle`)
  nazwę bez polskich liter, np. „Radio PLONSK 93,6 FM”, choć w playliście jest „Radio Płońsk”. Po STOP ekran wracał
  do nazwy z playlisty, dlatego wtedy ogonki były widoczne. `Config::setTitle()` i `Config::setStation()` w
  `src/core/config.cpp` sprawdzają teraz, czy tekst ze strumienia zaczyna się od nazwy z playlisty zapisanej bez
  ogonków (bez rozróżniania wielkości liter). Jeśli tak, ten początek jest zastępowany nazwą z playlisty, a reszta
  zostaje: „Radio Płońsk 93,6 FM”. Innych tekstów ze strumienia (np. opisu stacji bez ogonków) nie da się poprawić.
- **Tagi ID3 w Windows-1250**: polskie tagi zapisane jako „ISO-8859-1” są dekodowane jako CP1250
  (`ID3_LATIN_AS_CP1250 true` w `myoptions.h`), np. „Fabryka Małp” zamiast „Fabryka Ma³p”. Tagi UTF-8 i UTF-16 oraz
  tytuły ze strumieni bez zmian.
- **Data po polsku**: miesiące w dopełniaczu, np. „12 grudnia” zamiast „12 grudzień” (`locale/displayL10n_pl.h`).

#### Strona WWW

- `data/www/style.css.gz`: na telefonie (szerokość do 480 px) lista stacji w odtwarzaczu ma stałą wysokość
  (60 % ekranu, min. 260 px), a strona przewija się w całości. Wcześniej lista dostawała tylko resztę ekranu
  i kurczyła się, nawet do jednej pozycji, gdy tytuł utworu zawijał się do kolejnej linii.
- `data/www/player.html.gz`: odstęp pod polem wyszukiwania stacji zmniejszony z 90 px do 8 px. Rozwijana lista
  gatunków wyświetla się nad listą stacji, więc nie potrzebuje zarezerwowanego miejsca.
- `data/www/script.js.gz`: gdy żadna stacja w `playlist.csv` nie ma gatunku (4. kolumna), rozwijana lista gatunków
  się nie pokazuje, a opis i podpowiedź pola mówią tylko o wyszukiwaniu po nazwie. Po dopisaniu gatunków filtr
  wraca automatycznie.
- `data/www/style.css.gz`: długie nazwy bez spacji (np. adres strumienia zamiast nazwy stacji) łamią się do kolejnej
  linii. Wcześniej rozpychały stronę na telefonie do ok. 800 px szerokości, przez co cała strona się
  pomniejszała, a ikony zmieniały rozmiar. Na ekranach dotykowych przyciski nie zostają podświetlone po stuknięciu.
- `data/www/style.css.gz`: na telefonie (do 480 px) boczne marginesy odtwarzacza zmniejszone z 40 px do 16 px
  z każdej strony, więc przyciski i lista stacji są szersze. Minimalna szerokość strony zmniejszona z 333 px do
  300 px, przez co na ekranach 320 px strona nie przewija się już w bok. Pole wyszukiwania ma czcionkę 16 px, a
  rozwijana lista gatunków jest wyższa (do połowy ekranu zamiast 80 px, czyli ok. dwóch pozycji) i ma większe
  pozycje do stukania.
- `data/www/style.css.gz`: na telefonie (do 600 px) edytor playlisty otwiera się na cały ekran, a każda stacja jest
  kartą: numer, zaznaczenie, nazwa i odsłuch w pierwszym wierszu, adres w drugim, głośność i gatunek w trzecim.
  Wcześniej edytor był tabelą o szerokości 880 px, przewijaną w bok, z ukrytym przyciskiem zamknięcia. Przyciski
  Import/Export/Add/Remove/Save zawijają się do kolejnego wiersza.
- `data/www/player.html.gz`, `data/www/script.js.gz`: krótsza podpowiedź w polu wyszukiwania („Station name or
  genre”), bo dłuższa była obcięta na telefonie. Po wybraniu gatunku z listy jego nazwa pojawia się w polu jako
  podpowiedź, więc widać, który filtr jest włączony.
- `data/www/script.js.gz`: przełączanie radio/karta SD działa bez odświeżania strony. Po kliknięciu ikony karty
  od razu pojawia się ikona globusa (powrót do radia), a wcześniej pokazywała się z powrotem ta sama ikona. Gdy
  połączenie ze stroną zerwie się w trakcie zmiany trybu, strona po ponownym połączeniu sama pobiera aktualny stan
  i listę.
- `data/www/script.js.gz`: lista stacji nie znika przy zmianie stacji. Gdy radio jest zajęte (łączy się ze stacją
  albo czyta kartę) i pobranie listy się nie uda, strona zostawia poprzednią listę i ponawia próbę co 2 s (do 5 razy).
  Wcześniej lista zostawała pusta do odświeżenia strony. Lista jest pobierana ponownie tylko po zmianie trybu
  radio/SD, a nie przy każdym ponownym połączeniu.

#### Odtwarzacz

- `src/core/player.cpp`: przy szybkim przełączaniu kilku stacji odtwarzacz łączy się tylko z ostatnią wybraną.
  Wcześniej każde polecenie zmiany stacji czekało w kolejce i radio łączyło się po kolei z każdą stacją
  (do ok. 6 s na każdą), co dawało nawet minutę ciszy.
- `src/audioI2S/audiolib_structs.hpp`: bufor DMA I2S zwiększony z 16x192 do 16x512 ramek (~185 ms zamiast ~70 ms
  dźwięku). Ma to ograniczyć przerwy w dźwięku przy otwieraniu stron WWW (np. opcji), gdy odczyt plików z SPIFFS
  chwilowo wstrzymuje pętlę dekodera.
- `src/core/config.cpp` (`initPlaylistMode`): gdy radio startuje w trybie karty SD, a karty nie ma, wraca do radia
  internetowego i normalnie wczytuje listę stacji. Wcześniej funkcja kończyła się przed ustawieniem `_bootDone`,
  więc do następnego restartu każde przełączenie na kartę tylko zmieniało tryb. Karta nie była wtedy indeksowana
  (pusta lista, ekran „indeksowanie SD”), a strona nie dostawała nowego stanu.
- Karta SD jest przeglądana folderami (`src/core/sdmanager.cpp`, `config.cpp/.h`, `player.cpp`, `controls.cpp`,
  `options.h`). Lista zawiera tylko bieżący folder: na górze „..” (powrót wyżej, nie ma go w folderze głównym), potem
  podfoldery jako `[nazwa]` i pliki audio, każda grupa alfabetycznie. Program czyta tylko nazwy w tym jednym
  folderze, więc lista wczytuje się od razu, nawet na dużej karcie. Wcześniej przeglądał całą kartę do 3 poziomów
  w głąb, co przy wielu plikach trwało około minuty i blokowało radio oraz stronę.
  - Wybranie folderu (na stronie albo przyciskiem na radiu) wczytuje jego listę i niczego nie odtwarza. Na ekranie
    radia lista zostaje otwarta, z kursorem na pierwszym pliku.
  - Następny, poprzedni, automatyczne przejście po końcu utworu i losowanie działają tylko na plikach bieżącego
    folderu. Po ostatnim pliku odtwarzanie zaczyna się od pierwszego. Jeśli folder zmieniono w trakcie grania, po
    bieżącym utworze gra pierwszy plik nowego folderu.
  - Po wejściu w tryb karty (także po restarcie) zawsze startuje folder główny: `/music` (opcja `SD_SCAN_DIR`), a gdy
    go nie ma, główny folder karty. Pomijane są foldery ukryte, `System Volume Information`, `/data` (tu radio
    zapisuje swoją listę) i foldery z plikiem `.nomedia`.
  - Ścieżka pliku może mieć najwyżej 169 znaków (`BUFLEN`), dłuższej radio nie otworzy.
- `src/displays/widgets/widgets.cpp/.h`, `src/core/display.cpp`: lista na ekranie radia jest czytana od nowa przy
  każdym otwarciu. Przy `PLAYLIST_SCROLL_MOVING_CURSOR` widżet zapamiętywał stronę listy i czytał ją ponownie tylko
  przy zmianie strony, więc po przełączeniu radio/SD albo folderu karty pokazywał stacje radiowe lub poprzedni folder.
- `data/www/script.js.gz`, `data/www/style.css.gz`: na liście karty SD foldery mają ikonę folderu i pogrubioną nazwę,
  a „..” ikonę strzałki. Po zmianie folderu strona sama wczytuje nową listę.
- stacja, której serwer przyjmuje połączenie, ale nic nie wysyła, jest próbowana 3 razy, a potem zatrzymywana
  z błędem na ekranie (`src/audioI2S/Audio.cpp`). Wcześniej biblioteka audio zerowała licznik prób przy każdym
  ponownym połączeniu i łączyła się w nieskończoność;
- odtwarzacz odbiera w jednym obiegu wszystkie czekające polecenia, a polecenia tła (VU, sprawdzanie karty) są
  wysyłane bez czekania (`src/core/player.cpp`, `timekeeper.cpp`). Wcześniej przy martwym strumieniu kolejka się
  zapychała, a zmiany stacji ze strony WWW po cichu przepadały.

#### Dotyk, log startowy, OTA w trybie SD

- **Dotyk**: gest przełącza na ekran głośności albo listy tylko wtedy, gdy nie jest już włączony, a żądania dotyku
  do ekranu nigdy nie czekają na pełną kolejkę (`src/core/touchscreen.cpp`, `Display::putRequest(..., noWait)`).
  Wcześniej każde 20 ms przesuwania palcem przerysowywało całą stronę i mogło na kilka sekund zatrzymać radio.
- **Log startowy**: bez błędów `Invalid IO 255` i `IO 7 is not set as GPIO` (nieużywane przyciski i `POWER_LED`
  nie są konfigurowane, `MUTE_PIN` jest ustawiany jako wyjście przed pierwszym zapisem), bez drugiego `Wire.begin()`,
  gdy płytka już uruchomiła I2C (`BOARD_INITS_I2C`). Log pokazuje zajętość SPIFFS i to, czy musiał zostać
  sformatowany (`SPIFFS mount failed -> formatting`).
- **OTA w trybie SD**: w trybie karty SD WiFi łączy się w tle, więc ArduinoOTA i mDNS startują dopiero po połączeniu
  (`src/main.cpp`, `src/core/network.cpp`). Wcześniej pojawiał się błąd `Failed starting MDNS` i nazwa
  `yoradio-XXXXXX.local` nie działała.

#### Wgrywanie przez WiFi (OTA)

Program i system plików można wgrywać bez kabla, gdy radio działa w sieci (`USE_OTA true` w `myoptions.h`):
- **Z PlatformIO:** użyj `ws154_ota` albo `ws349_ota` (`upload_protocol = espota`). Radio dostaje IP z DHCP, więc
  w `upload_port` jest nazwa mDNS widoczna w logu startowym (`OTA server at: yoradio-XXXXXX.local`). Wpisz tam nazwę
  swojego radia albo podaj IP przy wywołaniu: `--upload-port 192.168.x.x`.
  W VS Code wybierz środowisko na dolnym pasku i użyj zwykłych przycisków Upload / Upload Filesystem Image.
  Jeśli w `myoptions.h` ustawisz `OTA_PASS`, odkomentuj `upload_flags = --auth=...`.
- **Z przeglądarki:** strona aktualizacji radia (formularz z wyborem firmware / SPIFFS) przyjmuje
  `.pio/build/ws154/firmware.bin` albo `.pio/build/ws349/firmware.bin` (sprawdź, czy pasuje do płytki) oraz `spiffs.bin`.
- `src/main.cpp`: przed wgraniem systemu plików przez ArduinoOTA SPIFFS jest odmontowywany.

#### Wgrywanie

- `platformio.ini`: `upload_speed = 460800`. Przy wyższej prędkości wgrywanie przez natywne USB zrywało się.
- Jeśli wgrywanie się nie udaje, wymuś tryb pobierania: odłącz USB, przytrzymaj lewy przycisk (BOOT), podłącz USB
  i puść przycisk.
- System plików WWW (`data/`) można też wgrać przez przeglądarkę, gdy radio działa w sieci.

Polecenia dla obu płytek (pierwsze wgranie na płytkę musi być przez USB):

```bash
~/.platformio/penv/bin/pio run -e ws154 -t upload        # 1.54: program przez USB
~/.platformio/penv/bin/pio run -e ws154 -t uploadfs      # 1.54: pliki WWW (SPIFFS) przez USB
~/.platformio/penv/bin/pio run -e ws349 -t upload        # 3.49: program przez USB
~/.platformio/penv/bin/pio run -e ws349 -t uploadfs      # 3.49: pliki WWW (SPIFFS) przez USB
~/.platformio/penv/bin/pio run -e ws349_ota -t upload    # 3.49 przez WiFi (nazwa mDNS z platformio.ini)
~/.platformio/penv/bin/pio run -e ws349_ota -t upload --upload-port 192.168.x.x   # przez WiFi po IP
~/.platformio/penv/bin/pio device monitor -e ws349       # log przez USB-C
```

> **Uwaga:** jeśli po `uploadfs` brakuje strony WWW, sprawdź w logu startowym linię `SPIFFS mounted (used/total bytes)`.
> Pliki strony WWW można też wgrać przez przeglądarkę: wejdź na `http://<IP-radia>/` i wskaż pliki z `data/www/`
> oraz `data/data/playlist.csv`.

### B. Tylko ESP32-S3-Touch-LCD-1.54

#### Piny (`src/boards/ws_s3_lcd154/board_config.h`)

- Ustawiono płytkę, wyświetlacz `DSP_ST7789_240` (zamiast OLED `DSP_SSD1322`) oraz piny ekranu, dotyku i I2S
  z tabeli powyżej.
- Dodano `I2S_MCLK 8`, bo kodek ES8311 potrzebuje zegara MCLK z ESP32.
- `MUTE_PIN 7` / `MUTE_VAL LOW` włącza wzmacniacz podczas odtwarzania i wyłącza go po zatrzymaniu.
- Przyciski ułożone zgodnie z obudową: `BTN_LEFT 0`, `BTN_CENTER 5`, `BTN_RIGHT 4`.
- Włączono kartę microSD: `SDC_CS 14` i `SD_SDMMC_PINS 16, 15, 17, 18, 13, 14` (CLK, CMD, D0, D1, D2, D3, według
  przykładu `07_sd_card_test` Waveshare). Slot jest podłączony pod natywny interfejs SDMMC, więc karta działa przez
  bibliotekę SD_MMC w trybie 4-bitowym. Jeśli w nim nie ruszy, program próbuje trybu 1-bitowego. `SDC_CS` służy tu tylko do
  włączenia obsługi karty. Pierwsza wersja używała trybu SPI (`SD_SPIPINS`), ale karta inicjowała się z błędami
  (`APP_OP_COND failed`, `f_mount failed`), a radio wieszało się po przełączeniu na kartę. Ponieważ radio pamięta
  wybrany tryb, wieszało się potem przy każdym starcie, dopóki nie wyjęto karty.

#### Inicjalizacja płytki: `src/boards/ws_s3_lcd154/`

- `ws_s3_lcd154.cpp` implementuje `yoradio_on_setup()`, wywoływane na początku `setup()`. Funkcja:
  - ustawia GPIO 2 w stan wysoki (podtrzymanie zasilania z akumulatora; przy zasilaniu z USB nie ma to wpływu),
  - uruchamia I2C na pinach 42/41,
  - uruchamia SPI ekranu na pinach 38/39, zanim zrobi to biblioteka Adafruit,
  - inicjalizuje kodek ES8311: MCLK z pinu w stosunku 256x, I2S 16 bit, głośność sprzętowa 85 %
    (`WS154_CODEC_VOLUME`), mikrofon wyłączony.

#### Wyświetlacz ST7789 240x240

- `src/displays/dspcore.h` dostał nową gałąź dla `DSP_ST7789_240`. Ten fork obsługiwał wcześniej tylko ST7789 320x240.
- `src/displays/displayST7789.h` dołącza konfigurację 240x240.
- `src/displays/conf/displayST7789_240conf.h` (nowy plik) to układ elementów ekranu 240x240. Powstał na bazie
  `displayST7789conf.h` z forka i `displayST7789_240conf.h` z [e2002/yoradio](https://github.com/e2002/yoradio).
- `src/displays/displayST7789.cpp`:
  - na tej płytce kolory są domyślnie odwrócone, tak jak w `DSP_ST7789_170`, żeby barwy były poprawne;
  - ekran jest domyślnie obrócony o 180°, zgodnie z ułożeniem w obudowie. Opcja „flip screen” w ustawieniach WWW
    przywraca orientację 0°.
  - Przesunięcie obrazu w pamięci ST7789 zostaje domyślne z biblioteki Adafruit. Inne ustawienie przesuwało obraz
    o 80 px.
- `platformio.ini`: dodano bibliotekę `adafruit/Adafruit ST7735 and ST7789 Library`.

#### Dotyk CST816

- `src/core/options.h`: nowa stała `TS_MODEL_CST816 4`.
- `src/core/touchscreen.cpp` ma nowy sterownik. Po resecie (pin 47) wyłącza autousypianie układu i co 20 ms
  odczytuje rejestry 0x02–0x06 (liczba palców, X, Y). Współrzędne obracają się razem z ekranem, więc dotyk też jest
  domyślnie obrócony o 180°. Opcja „flip touch” go przywraca.
- `src/core/config.cpp`: dla CST816 inicjalizowane jest I2C i skan magistrali. W logu startowym widać znalezione
  adresy, np. 0x15 i 0x18.

### C. Tylko ESP32-S3-Touch-LCD-3.49

- **Inicjalizacja płytki** (`src/boards/ws_s3_lcd349/`): `yoradio_on_setup()` gasi podświetlenie, uruchamia I2C na
  47/48, ustawia ekspander TCA9554 (najpierw wyjścia: SYS_EN = 1 podtrzymuje zasilanie z akumulatora, NS_MODE = 1
  włącza wzmacniacz głośnika, LCD_RST = 1, BL_EN = 0, potem kierunki pinów) i inicjalizuje kodek ES8311 tak samo jak
  na 1.54 (zwykły I2S, MCLK = 256 x fs). W logu startowym widać `[WS349] TCA9554 init OK` i `[WS349] ES8311 init OK`.
- **Wyświetlacz** (`src/displays/axs15231b/`, `src/displays/displayAXS15231B.*`, nowy model `DSP_AXS15231B_640`):
  - sterownik panelu AXS15231B (esp_lcd, QSPI) skopiowano z przykładu Waveshare, bez części dotyku;
  - cały obraz jest rysowany do bufora ramki 640x172 w PSRAM (`AXS15231B_Canvas`, na bazie `GFXcanvas16`), więc
    wszystkie widżety yoRadio działają bez zmian. Wątek ekranu wysyła całą ramkę na panel paskami po 32 wiersze,
    najczęściej co 40 ms i tylko po zmianie (w trybie QSPI panel przyjmuje wyłącznie pełne ramki);
  - z panelem rozmawia wyłącznie wątek ekranu. Uśpienie, wybudzenie i odwrócenie kolorów zlecone z innych wątków
    (np. przez odtwarzacz przy każdej zmianie stacji, przez stronę WWW) są tylko zapisywane i wykonuje je wątek
    ekranu. Wcześniej dwa wątki używające jednocześnie magistrali QSPI zawieszały radio przy zmianie stacji;
  - układ ekranu (`src/displays/conf/displayAXS15231B_640conf.h`) to układ SSD1322 (256x64) przeskalowany x2,5
    i w kolorze, z czcionkami x2 i zegarem 70 px: nazwa stacji na całą szerokość, w lewej kolumnie tytuł,
    wykonawca, imieniny i bitrate, po prawej zegar z sekundami, pod nim data, niżej stopka, VU-metr pod imieninami
    i pasek głośności na dole. Data czyści tylko swój obszar (`DATE_CLEAR_OWN_WIDTH`), a VU-metr tylko lewą kolumnę
    (`VU_CLEAR_WIDTH`), więc nie kasują się nawzajem.
- **Podświetlenie**: `BRIGHTNESS_PIN 42` z nową opcją `BRIGHTNESS_INVERTED` (`src/core/backlightpwm.h`), bo podświetlenie
  jest aktywne niskim. 0 % gasi je, 100 % to pełna jasność. Podświetlenie włącza się dopiero po pierwszej ramce,
  więc przy starcie nie widać śmieci. Jasność, wyłączanie ekranu i wygaszacz działają ze strony WWW.
- **Karta SD**: SDMMC tylko w trybie 1-bit (`SD_SDMMC_1BIT`), piny 41/39/40. Wyjęcie karty jest wykrywane odczytem
  sektora co 2 s.
- **Dotyk**: nowy model `TS_MODEL_AXS15231B`, odczyt przez `Wire1` (SDA 17, SCL 18, 300 kHz), odpytywanie co 20 ms.
  Gesty takie same jak na 1.54 (zob. „Obsługa przycisków”). Opcja „flip touch” obraca go o 180°.
  Stuknięcie w prawy dolny róg (ikona radio/SD obok WiFi) przełącza tryb, jak na 1.54.
- **Przyciski**: dwa przyciski z własnym układem funkcji (`BTN_NAV_2KEYS`), zob. „Obsługa przycisków”.

## Obsługa przycisków

### ESP32-S3-Touch-LCD-1.54

| Przycisk | Klik | Przytrzymanie | Podwójny klik |
|---|---|---|---|
| Lewy (GPIO 0) | ciszej / w górę listy | ciszej ciągle / przewijanie | poprzednia stacja |
| Środkowy (GPIO 5) | start/stop, zatwierdzenie stacji | otwiera i zamyka listę stacji | – |
| Prawy (GPIO 4) | głośniej / w dół listy | głośniej ciągle / przewijanie | następna stacja |

Gdy na ekranie jest lista stacji albo plików i folderów karty SD, lewy i prawy przycisk przesuwają kursor w górę i w dół,
przytrzymanie przewija listę, a środkowy wybiera pozycję. Podwójne kliknięcie lewym lub prawym przesuwa wtedy kursor
o dwie pozycje, a na ekranie głośności zmienia ją o dwa kroki. Wcześniej (`src/core/controls.cpp`, `onBtnDoubleClick`)
było poza ekranem odtwarzacza ignorowane, więc przy szybkim naciskaniu kursor gubił kroki.

Dotyk: przesunięcie w lewo/prawo zmienia głośność, przesunięcie w górę/dół otwiera i przewija listę stacji,
stuknięcie to start/stop lub zatwierdzenie.

GPIO 5 to jednocześnie sprzętowy przycisk zasilania. Przy zasilaniu z akumulatora długie przytrzymanie może
wyłączyć płytkę.

### ESP32-S3-Touch-LCD-3.49

| Przycisk | Klik | Podwójny klik | Przytrzymanie |
|---|---|---|---|
| PWR (GPIO 16) | poprzednia stacja / plik; na liście: kursor w górę | skok na początek listy stacji / plików | stop / play |
| BOOT (GPIO 0) | następna stacja / plik; na liście: kursor w dół | na ekranie radia: zmiana trybu radio ↔ karta SD; na liście: zamknięcie listy | na ekranie radia: otwarcie listy stacji / plików; na liście: uruchomienie stacji / pliku albo wejście do folderu („..” = wyżej) |

Pojedynczy klik reaguje po ok. 0,3 s, bo program czeka, czy nie będzie dwukliku.
Na wygaszaczu i innych ekranach klik wraca do ekranu radia.

Dotyk działa tak samo na obu płytkach: przesunięcie w lewo/prawo zmienia głośność, przesunięcie w górę/dół otwiera
i przewija listę stacji albo plików, stuknięcie to start/stop lub zatwierdzenie, przytrzymanie ponad 1 s otwiera
lub zamyka listę, a stuknięcie w ikonę radio/SD w prawym dolnym rogu przełącza tryb.

## Kompilacja

```bash
~/.platformio/penv/bin/pio run -e ws154
~/.platformio/penv/bin/pio run -e ws349
```

Firmware: `.pio/build/ws154/firmware.bin` i `.pio/build/ws349/firmware.bin`. Obraz WWW (`-t buildfs`):
`.pio/build/<środowisko>/spiffs.bin`.
