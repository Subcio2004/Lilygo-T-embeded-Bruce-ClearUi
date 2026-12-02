# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.22)
- Status: SUCCESS via `pio run -e lilygo-t-embed-cc1101` (~181s cold, ~51s incremental). Board and display flags untouched.
- RAM: 39.6% used (129784 bytes of 327680, +8 over v0.21). Flash: 27.4% used (4599790 bytes of 16777216, +1476 bytes over v0.21).
- Firmware SHA-256: `8b16125f72fba5538583930473489cff8b9713d62a3ea2231bffabb8d02025c4`
- Flashed over `/dev/ttyACM0` at 921600: `Hash of data verified.` Boot log reaches `stage=first-mainMenu`; heap free 141027 bytes (minEver 140847), PSRAM free ~8.0 MB. Boot-time `ledcAttach`/`openThemeFile`/`Preferences begin NOT_FOUND` lines stay benign framework notices.
- Changed this version, in `src/core/wifi/wifi_common.cpp` plus one tooltip line: `_setupAP()` now calls `boostApProfile()` (densest legal beacons `beacon_interval = 100` TU, `dtim_period = 1`, `esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_BW_HT20)`, `esp_wifi_set_max_tx_power(80)` = 20 dBm, applied through `esp_wifi_get_config`/`esp_wifi_set_config` so existing SSID/password/auth survive) and `startApNoise()`, which creates the 3072-byte `apNoiseTask`. That task fires a broadcast management burst via `send_raw_frame()` every ~20 ms and hops `{1..11}` with `esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE)` every ~200 ms; with `wifiLockedChannel` set it stops hopping and concentrates on that channel. The loop re-reads `WiFi.getMode()` so it stops itself when the AP goes down. Serial now prints `[WIFI] AP boosted ch=N ht20 beacon=100tu dtim=1 tx=20dBm sweep=on|off` after the existing `IP:` line. Tooltip for `Start WiFi AP` updated.
- Why 20 dBm matters: `RF24_PA_MAX` tops out at 0 / 7 / 4 dBm depending on module variant (`RF24/RF24.h` PA table), so the on-board ESP32-S3 radio is ~+13 dB (≈20x power) louder than the nRF carrier. Occupancy is burst-shaped (~2-8% of time on air) while the nRF constant carrier is on air continuously; use `Hold` in the nRF jammer when one channel needs an unbroken carrier.
- Unchanged: nRF jammer from v0.21 (uncapped, Sequential/FHSS/Hold), CC1101 jammer window and its `MAX_JAMMER_RUNTIME 300000`, Clear UI marker `C19`, layout knobs, palette, STA lock behaviour from v0.20.
- Checks still owed on hardware (compile + boot success is not proof): after `Start WiFi AP`, serial shows the boosted line with the expected channel and `sweep=on`; a phone nearby sees the AP SSID on multiple channels as the sweep runs, and a locked channel shows `sweep=off` with the AP staying put; joining the AP still works with dense beacons and DTIM 1; `Turn Off WiFi` stops the bursts within ~20 ms (task exits when the AP mode drops); AP restart does not stack a second noise task; nRF `Hold` still parks one carrier on a single frequency alongside the AP.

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
- RF JAMMER (CC1101): FULL POWER and FREQ SWEEP pulse in a visible 150 ms/50 ms rhythm; ESC exits within ~100 ms.
- NRF JAMMER (2.4 GHz): session survives past 30 s until ESC; SEL cycles Sequential -> FHSS -> Hold; in Hold the carrier stays on one channel; Next/Prev change band-set and the carrier follows.
- Boosted AP (Start WiFi AP): serial prints `[WIFI] AP boosted ch=N ht20 beacon=100tu dtim=1 tx=20dBm sweep=on|off`; unlocked runs show the AP on several channels as the sweep cycles, a locked channel shows `sweep=off` and stays put; joining the AP still works; `Turn Off WiFi` stops the bursts within ~20 ms; restarting the AP does not stack a second noise task.

Always build fresh from source; never reuse an older binary as a new build. Documentation and packaging do not by themselves change firmware behavior.
