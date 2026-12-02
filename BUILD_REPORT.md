# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.23)
- Status: SUCCESS via `pio run -e lilygo-t-embed-cc1101` (~183s). Board and display flags untouched. Library ODR/LTO warnings (`TFT_eSPI`, `ESP8266Audio`, `ESP Chameleon Ultra`) are pre-existing and benign.
- RAM: 39.6% used (129784 bytes of 327680, unchanged from v0.22). Flash: 27.4% used (4599998 bytes of 16777216, +208 bytes over v0.22).
- Firmware SHA-256: `32ddea2b1adc6387011fbd618288e2fddd20e60cea2875d14e1a7b48a4ccb593`
- Flashed over `/dev/ttyACM0` at 921600: `Hash of data verified.` Boot log reaches `stage=first-mainMenu`; heap free 141027 bytes (minEver 140847), PSRAM free ~8.0 MB. Boot-time `ledcAttach`/`openThemeFile`/`Preferences begin NOT_FOUND` lines stay benign framework notices.
- Changed this version, all in `src/modules/NRF24/nrf_jammer.cpp`: `wifi_channels` becomes `{12,17,22,27,32,37,42,47,52,57,62}` so both Sequential and Hold sit on true Wi-Fi centres (NRF channel n = 2400 + n MHz, `RF24.h:1398-1409`); `rearmHold` takes an index and a new `holdChannel` helper clamps it; while `HOP` is `Hold`, Next/Prev step the parked channel through the active list (re-arming the carrier each step) instead of switching band sets, and the status line prints the parked channel (`HOP  : Hold37`); hint line now `> Next/Prev: Mode / Aim`.
- Why it helps: the old list began at ch 2 = 2402 MHz, 10 MHz below the centre of every 20 MHz channel, and Hold parks on the first entry of the set. With an external nRF24 on a 3-element antenna array the off-centre parking is what made the jam read thin. Continuous emission is already correct: CE goes HIGH inside `startConstCarrier()` (`RF24.cpp:1988`), hopping writes only `RF_CH` (`RF24.cpp:618-622`), PA writes keep `CONT_WAVE|PLL_LOCK` (`RF24.cpp:1843-1848`).
- Unchanged: no runtime cutoff and ESC-only exit for the nRF jammer, CC1101 jammer window and its `MAX_JAMMER_RUNTIME 300000`, Clear UI marker `C19`, layout knobs, palette, tooltip table (249 entries), boosted AP from v0.22. Board is SPI-only for nRF because CE/CS (GPIO44/43) collide with UART (`interface.cpp:66,80-82`, resolved in `nrf_common.cpp:75-105`).
- Checks still owed on hardware (compile + boot success is not proof): in `Hold` the status line shows a parked channel number and Next/Prev walk it through the list while the noise follows; `MODE : WiFi` parking lands on 2412/2437/2462 for ch1/ch6/ch11 (a phone should report the same channel and stronger RSSI on it); in Sequential/FHSS Next/Prev still switch band sets; jam survives past 30 s until ESC; ESC exits promptly and the menu redraws.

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
- NRF JAMMER (2.4 GHz): session survives past 30 s until ESC; SEL cycles Sequential -> FHSS -> Hold; in Hold the status line shows a parked channel number and Next/Prev walk it through the active set while the noise follows; in Sequential/FHSS Next/Prev still switch band sets; Next/Prev change band-set and the carrier follows.
- Hold alignment: with `MODE : WiFi`, parking on ch 1 / 6 / 11 should read as 2412 / 2437 / 2462 MHz — a phone on the same channel keeps showing that channel with a raised RSSI instead of the value dipping between hops.
- Boosted AP (Start WiFi AP): serial prints `[WIFI] AP boosted ch=N ht20 beacon=100tu dtim=1 tx=20dBm sweep=on|off`; unlocked runs show the AP on several channels as the sweep cycles, a locked channel shows `sweep=off` and stays put; joining the AP still works; `Turn Off WiFi` stops the bursts within ~20 ms; restarting the AP does not stack a second noise task.

Always build fresh from source; never reuse an older binary as a new build. Documentation and packaging do not by themselves change firmware behavior.
