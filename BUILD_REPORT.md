# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.20)
- Status: SUCCESS via `pio run -e lilygo-t-embed-cc1101` (~181s). Environment kept clean-built from v0.19; no board or display flags touched.
- RAM: 39.6% used (129776 bytes of 327680). Flash: 27.4% used (4598238 bytes of 16777216) — +260 bytes over v0.19.
- Firmware SHA-256: `dd22de81d4505cecfd0c6a7140b9b9d0b835d7bf3996f65e8c2a401f41756260`
- Flashed over `/dev/ttyACM0` at 921600: `Hash of data verified.` Boot log reaches `stage=first-mainMenu`; heap free 141035 bytes (minEver 140855), PSRAM free ~8.0 MB. Boot-time `ledcAttach`/`openThemeFile` lines stay benign framework notices.
- Radio changes: `disableWifiPowerSave()` (`WiFi.setSleep(false)` + `esp_wifi_set_ps(WIFI_PS_NONE)`) now runs after every Wi-Fi bring-up — `_connectToWifiNetwork`, `_setupAP`, `wifiConnectTask`. Locked channel support: `wifiLockedChannel` global, set from Channel Analyzer with SEL, applied as the channel argument of `WiFi.begin(...)` and pinned HT20 with `esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE)`; `Start WiFi AP` inherits it instead of hardcoded 6; default 0 keeps automatic selection. Boot-time antenna config in `src/main.cpp` (`wifi_ant_config_t`, AUTO for rx/tx, `rx_ant_default = WIFI_ANT_ANT0`) — `esp_wifi_set_ant` is marked deprecated in the installed header (`esp_wifi.h:1328`) but exists; `esp_phy_set_ant` is the non-deprecated alternative if it ever needs swapping. Jammer FULL POWER and FREQ SWEEP run a 150 ms TX / 50 ms idle window; INTERMITTENT and NOISE STORM unchanged.
- Unchanged: Clear UI marker `C19`, layout knobs (`CLEAR_UI_ROWS 3`, `CLEAR_UI_ROW_INSET_X 3`, `CLEAR_UI_ROW_GAP 2`, `CLEAR_UI_ROUND 3`, `CLEAR_UI_TIP_LINES 3`, `CLEAR_UI_IND_WIDTH 4`), palette, tooltip table (248 entries), `MAX_JAMMER_RUNTIME 300000`.
- Verified by construction, no code needed: NimBLE scans advert channels only (37/38/39 = 2402/2428/2480 MHz) with active scan interval 100 / window 99 (`ble_common.cpp:159-163`, `ble_common.h:20-21`); boot order is already display -> ESP32-S3 radio -> lazy CC1101 (`initRfModule` in `rf_utils.cpp:237`), PN532 only touched from RFID menus (`main.cpp:458-575`).
- Checks still owed on hardware (compile + boot success is not proof): after locking a channel, confirm `[WIFI] locked ch=N ht20` on serial and that throughput no longer dips between bursts on a far AP; confirm `Start WiFi AP` binds on the locked channel; confirm `BEST:` and `Lock CHn HT20 saved` render inside the analyzer's status line; confirm the FULL POWER pulse counter climbs steadily rather than saturating; ESC must still exit a jam within ~100 ms.

## Pin map and where pins live
There is no `brucePins.conf`. Assignments come from `-D` flags in `boards/lilygo-t-embed-cc1101/lilygo-t-embed-cc1101.ini` plus `_setup_gpio()` in `boards/lilygo-t-embed-cc1101/interface.cpp`, which fills `bruceConfigPins`. Fix those two files first when a module reports "not found"; do not change hardware assumptions before that.

| Function | Pin |
|---|---|
| TFT backlight / CS / DC / RST | 21 / 41 / 16 / 40 |
| TFT SPI sck / miso / mosi | 11 / 10 / 9 (80 MHz) |
| Power enable | 15 |
| CC1101 SPI: sck / miso / mosi / cs / gdo0 / gdo2 | 11 / 10 / 9 / 12 / 3 / 38 |
| CC1101 antenna band switch SW1 / SW0 | 47 / 48 |
| PN532 REST / IRQ | 45 / 17 |
| Gauge + Grove I2C sda / scl | 8 / 18 |
| UART and GPS rx / tx | 44 / 43 |
| IR tx / rx | 2 / 1 |
| Speaker bclk / ws / dout / mclk | 46 / 40 / 7 / 39 |
| Microphone (PDM) clk / data | 39 / 42 |
| SD card cs | 13 |
| WS2812 RGB LED data | 14 |
| Deep-sleep wakeup | 6 |
| Encoder A / B / key | 4 / 5 / 0 |

Notes: GPIO14 is the LED data line, not an antenna feed — antenna selection is handled by SW1/SW0 (GPIO47/48) in `src/modules/rf/rf_utils.cpp` (315 MHz = SW1 high/SW0 low, 868/915 MHz = SW1 low/SW0 high, 434 MHz = both high). Unused SPI chip-selects are held HIGH at boot (`interface.cpp:139-147`), and GDO2/GPIO38 is intentionally left unconnected. Panel: ST7789 170x320, `ROTATION=3`, BL on GPIO21 — this is the black-screen fix; `env:lilygo-t-embed` (BL GPIO15) gives a dark panel.

## Flash command
```
esptool --chip esp32s3 --port /dev/ttyACM0 --baud 921600 write_flash 0x0 Bruce-lilygo-t-embed-cc1101.bin
```

## Verification checklist (run on hardware after manual flash)
- Display startup and black-screen fix.
- Rotary navigation and selection; carousel wraparound; return from apps and nested menus.
- Theme persistence after reboot; palette fallback after a config reset.
- Tooltip accuracy on known entries vs blank unknown entries; exiting custom screens.
- Channel Analyzer: `BEST:` appears in the status line, SEL shows `Lock CHn HT20 saved`, later joins print `[WIFI] locked ch=n ht20`, `Start WiFi AP` binds on the same channel.
- Far-AP throughput stays even between bursts (no PS-mode idle gaps); Wi-Fi icon in the status bar stays lit.
- RF JAMMER: FULL POWER and FREQ SWEEP pulse in a visible 150 ms/50 ms rhythm; ESC exits within ~100 ms.

Always build fresh from source; never reuse an older binary as a new build. Documentation and packaging do not by themselves change firmware behavior.
