# Przyciski i zasilanie – Waveshare ESP32-S3-Touch-LCD-3.49 (V2, zestaw 32327 / SKU 32373)

Wiedza zebrana podczas pracy nad odtwarzaczem audio (projekt `TestWaveshare32373`).
Źródło: `src/io/buttons.cpp`, `src/board/board.cpp`, `src/ui/ui_nav.cpp` (`powerOff()`), `src/app_config.h`, `src/user_config.h`.

Oznaczenia: ✅ sprawdzone w działającym programie, ⚠️ nie zweryfikowane.

---

## 1. Skrót

| Przycisk | Pin | Stan aktywny | Uwagi |
|---|---|---|---|
| **BOOT** | **GPIO0** | niski (0 = wciśnięty) ✅ | pin „strapping” – trzymany przy resecie = tryb wgrywania |
| **PWR** | **GPIO16** (`EXAMPLE_PIN_NUM_SYS_OUT`) | niski ✅ | ten sam przycisk włącza zasilanie z akumulatora |
| RESET | – (linia EN) | – | sprzętowy, niedostępny dla programu |

| Sygnał zasilania | Gdzie | Funkcja |
|---|---|---|
| **SYS_EN** | **TCA9554 P6** | 1 = podtrzymanie zasilania z akumulatora, 0 = odcięcie (wyłączenie) ✅ |
| Pomiar baterii | GPIO4 (`EXAMPLE_PIN_NUM_BAT_ADC`) | ⚠️ zdefiniowany, nieużywany (dzielnik napięcia nie sprawdzany) |

Ekspander TCA9554: I2C_NUM_0 (SDA 47, SCL 48), adres 0x20.

## 2. Konfiguracja pinów (✅ działa)

```cpp
gpio_config_t io = {};
io.pin_bit_mask = (1ULL << GPIO_NUM_0) | (1ULL << GPIO_NUM_16);
io.mode = GPIO_MODE_INPUT;
io.pull_up_en = GPIO_PULLUP_ENABLE;      // oba aktywne stanem niskim
gpio_config(&io);

bool bootPressed = gpio_get_level(GPIO_NUM_0)  == 0;
bool pwrPressed  = gpio_get_level(GPIO_NUM_16) == 0;
```

Przyciski są **odpytywane** co 5 ms w osobnym wątku (rdzeń 1, priorytet 3), bez przerwań.

## 3. Rozpoznawanie kliknięć (✅ działa)

Stałe z `app_config.h`:

| Stała | Wartość | Znaczenie |
|---|---|---|
| `BTN_POLL_MS` | 5 ms | okres odczytu |
| `BTN_DEBOUNCE_MS` | 20 ms | eliminacja drgań styków |
| `BTN_DOUBLE_MS` | 300 ms | maks. przerwa między klikami dwukliku |
| `BTN_BOOT_LONG_MS` | 700 ms | BOOT: przytrzymanie – zdarzenie **od razu** po upływie czasu |
| `BTN_PWR_LONG_MS` | 1000 ms | PWR: przytrzymanie 1–3 s – zdarzenie **przy puszczeniu** |
| `BTN_PWR_VERYLONG_MS` | 3000 ms | PWR: > 3 s – wyłączenie, zdarzenie od razu |

Zdarzenia: `BOOT_CLICK`, `BOOT_DOUBLE`, `BOOT_LONG`, `PWR_CLICK`, `PWR_DOUBLE`, `PWR_LONG`, `PWR_VERYLONG`.
Pojedynczy klik jest wysyłany dopiero po 300 ms bez drugiego kliknięcia (koszt rozróżnienia dwukliku).

Automat na przycisk (skrót z `buttons.cpp`):

```cpp
static void btnPoll(BtnState &b, uint32_t now)
{
  bool r = gpio_get_level(b.pin) == 0;
  if (r != b.raw) { b.raw = r; b.rawSince = now; }
  if (r != b.stable && now - b.rawSince >= BTN_DEBOUNCE_MS) {   // stan stabilny
    b.stable = r;
    if (r) { b.pressedAt = now; b.longSent = false; }            // wciśnięcie
    else {                                                        // puszczenie
      uint32_t d = now - b.pressedAt;
      if (b.longSent) b.clicks = 0;
      else if (b.veryLongMs && d >= b.longMs) { send(b.evLong); b.clicks = 0; } // PWR 1-3 s
      else if (++b.clicks >= 2) { send(b.evDouble); b.clicks = 0; }
      else b.releasedAt = now;
    }
  }
  if (b.stable && !b.longSent) {
    uint32_t d = now - b.pressedAt;
    if (b.veryLongMs ? d >= b.veryLongMs : d >= b.longMs) {
      send(b.veryLongMs ? b.evVeryLong : b.evLong);
      b.longSent = true; b.clicks = 0;
    }
  }
  if (!b.stable && b.clicks == 1 && now - b.releasedAt > BTN_DOUBLE_MS) {
    send(b.evClick); b.clicks = 0;
  }
}
```

**Przycisk trzymany w chwili startu** (np. PWR, którym właśnie włączono płytkę) jest oznaczany jako „już obsłużony”
(`longSent = stable`), więc jego puszczenie nie generuje zdarzenia:

```cpp
pwr.stable = pwr.raw = gpio_get_level(pwr.pin) == 0;
pwr.longSent = pwr.stable;
```

## 4. Zasilanie: włączanie, podtrzymanie, wyłączanie (✅ działa)

- **Włączenie z akumulatora**: naciśnięcie PWR załącza zasilanie sprzętowo. Program musi szybko ustawić
  **SYS_EN (TCA9554 P6) = 1**, inaczej po puszczeniu PWR płytka zgaśnie. W projekcie robi to `board_init()`
  na początku `setup()`. ⚠️ Jak długo trzeba trzymać PWR przy starcie, nie mierzono (rzędu czasu startu programu do `board_init()`).
- **Wyłączenie**: SYS_EN = 0 odcina zasilanie z akumulatora (tak robi firmware Waveshare).
- **Zasilanie z USB**: SYS_EN = 0 nic nie daje – płytka działa dalej. Program wykrywa to tak: zdejmuje SYS_EN,
  czeka 1,5 s i jeśli nadal działa, przywraca SYS_EN = 1 i pokazuje komunikat „zasilanie z USB”.

```cpp
// board.cpp
void board_init()
{
  i2c_master_Init();                                   // I2C_NUM_0 (47/48) i I2C_NUM_1 (17/18)
  i2c_master_bus_handle_t bus = NULL;
  ESP_ERROR_CHECK(i2c_master_get_bus_handle(0, &bus));
  ESP_ERROR_CHECK(esp_io_expander_new_i2c_tca9554(bus, ESP_IO_EXPANDER_I2C_TCA9554_ADDRESS_000, &io_expander));
  // P7 NS_MODE (wzmacniacz) i P6 SYS_EN (podtrzymanie zasilania) = 1
  esp_io_expander_set_dir(io_expander, EXAMPLE_EXIO_PIN_NS_MODE | EXAMPLE_EXIO_PIN_SYS_EN, IO_EXPANDER_OUTPUT);
  esp_io_expander_set_level(io_expander, EXAMPLE_EXIO_PIN_NS_MODE | EXAMPLE_EXIO_PIN_SYS_EN, 1);
}

void board_setPowerHold(bool on)
{
  esp_io_expander_set_level(io_expander, EXAMPLE_EXIO_PIN_SYS_EN, on ? 1 : 0);
}

// ui_nav.cpp – wyłączenie po PWR > 3 s
static void powerOff()
{
  ui_toast("Wyłączanie");
  lv_refr_now(NULL);                 // komunikat widoczny przed zgaszeniem
  player_command(PCMD_STOP);
  vTaskDelay(pdMS_TO_TICKS(800));
  board_setPowerHold(false);         // na akumulatorze płytka gaśnie tutaj
  vTaskDelay(pdMS_TO_TICKS(1500));
  board_setPowerHold(true);          // nadal działamy -> zasilanie z USB
  ui_toast("Zasilanie z USB");
}
```

## 5. Pułapki i wnioski z pracy

1. **GPIO0 (BOOT) to pin strapping** – trzymanie przy resecie/włączeniu wchodzi w tryb wgrywania ROM. Normalnie
   w programie można go używać jako zwykłego przycisku ✅.
2. Ręczne wgrywanie przy zawieszonym programie (TinyUSB, port realizowany przez program): **trzymaj BOOT, naciśnij
   i puść RESET, puść BOOT**, wgraj, potem RESET ✅.
3. **PWR = GPIO16** w kodzie Waveshare nazywa się `EXAMPLE_PIN_NUM_SYS_OUT` – to ten sam przycisk, który włącza zasilanie.
4. Bez zignorowania przycisku trzymanego przy starcie puszczenie PWR po włączeniu dałoby fałszywe zdarzenie
   (klik albo „długie”) – stąd `longSent = stable` w chwili startu.
5. PWR „długie” jest liczone przy **puszczeniu**, żeby przytrzymanie > 3 s (wyłączenie) nie wywołało po drodze
   akcji „długie 1–3 s”. BOOT „długie” jest liczone od razu, bo BOOT nie ma poziomu „bardzo długie”.
6. SYS_EN i NS_MODE są na tym samym ekspanderze – zmieniając jeden bit używaj maski tylko tego bitu
   (`esp_io_expander_set_level` z maską jednego pinu), żeby nie wyłączyć wzmacniacza ani zasilania przypadkiem.
7. Ekspander musi działać przed wszystkim, co zależy od zasilania – `board_init()` jako jedna z pierwszych funkcji `setup()`.
8. Dwa przyciski wystarczą do pełnej obsługi interfejsu: klik = następny / poprzedni, dwuklik BOOT = zmiana strefy
   (lista ↔ kontrolki), przytrzymanie = akcja (szczegóły w README projektu).

---

## English summary

- **BOOT = GPIO0**, **PWR = GPIO16** (`EXAMPLE_PIN_NUM_SYS_OUT`), both **active low**, input with internal pull-up, polled every 5 ms.
- Debounce 20 ms, double click 300 ms, BOOT long 700 ms (fires immediately), PWR long 1–3 s (on release), PWR > 3 s = power off.
- Ignore a button that is held at start (the PWR press that powered the board on).
- Power hold: **TCA9554 P6 (SYS_EN) = 1** early in `setup()`; SYS_EN = 0 cuts battery power. On USB power the board keeps running – restore SYS_EN and show a message.
- Battery ADC on GPIO4 (unused).
