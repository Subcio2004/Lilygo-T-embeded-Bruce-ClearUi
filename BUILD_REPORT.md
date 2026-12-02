# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.21)
- Status: SUCCESS via `pio run -e lilygo-t-embed-cc1101` (~180s). Board and display flags untouched.
- RAM: 39.6% used (129776 bytes of 327680). Flash: 27.4% used (4598314 bytes of 16777216) — +76 bytes over v0.20.
- Firmware SHA-256: `13e43ab6cba21307111329ab99caab9c781701c3e5ef5a6c9a7c7654962ff89a`
- Flashed over `/dev/ttyACM0` at 921600: `Hash of data verified.` Boot log reaches `stage=first-mainMenu`; heap free 141035 bytes (minEver 140855), PSRAM free ~8.0 MB.
- Changed this version, all in `src/modules/NRF24/nrf_jammer.cpp` plus one tooltip line: the nRF jammer drops its 30 s cutoff entirely (`NRF_SAFETY_TIMEOUT_MS` and its check removed; ESC remains the only exit and is polled every loop iteration), and gains a third hop state `Hold` — SEL cycles Sequential -> FHSS -> Hold, and entering Hold (or changing band-set while in Hold) re-arms the constant carrier on the first channel of the active set via `setChannel()` + `startConstCarrier(RF24_PA_MAX, ch)`, after which the retuning block is skipped so the carrier parks on one frequency. Status line now prints `HOP : Sequential / FHSS / Hold`. Tooltip for `NRF Jammer` updated in `src/core/clear_ui_help_entries.inc`.
- Unchanged: CC1101 jammer window and its `MAX_JAMMER_RUNTIME 300000`, Clear UI marker `C19`, layout knobs, palette, tooltip count, Wi-Fi PS-off and locked-channel behaviour from v0.20.
- Checks still owed on hardware (compile + boot success is not proof): jam session keeps running past 30 s until ESC; in Hold the noise stays on one frequency (a phone Wi-Fi list should keep showing the same channel instead of flickering); SEL cycles all three hop states with the label updating; Next/Prev still change band-set while in Hold and the carrier follows; ESC exits promptly and the menu redraws afterwards.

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

Always build fresh from source; never reuse an older binary as a new build. Documentation and packaging do not by themselves change firmware behavior.
