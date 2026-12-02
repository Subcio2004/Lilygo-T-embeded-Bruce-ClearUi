# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.19)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build). Clean build ~198s, incremental rebuild ~65s.
- RAM: 39.6% used (129768 bytes of 327680). Flash: 27.4% used (4597978 bytes of 16777216). Flash grew ~1 KB from v0.18 because of the expanded help table.
- Firmware SHA-256: `2c02272af801cac89db05a15bde9b4515b1c4be771ba93f302f1002cc3e6b3c8`
- Verified in compiled image: marker `C19` present; `[CLEAR_UI]` debug format unchanged from v0.18; tooltip descriptions preserved (Wifi, Connect to Wifi, Start WiFi AP, SSH, Bluetooth).
- Changed areas: `src/core/clear_ui_help_entries.inc` expanded to 248 verified entries (Bluetooth / Wi-Fi / Ethernet / Clock / Others+BadUSB & HID+Microphone / Scripts / GPS / IR / LoRa / NRF24 / FM / Wire Tools / RF / RFID / Connect / Pins Setup / Dev Mode / Hide-Show Apps submenu labels, plus shared settings picker values). `clearUiDescription` in `src/core/display.cpp` gains two dynamic-prefix handlers: `Hidden Networks:` and `Daylight Savings`. Marker string bumped C18 -> C19. `src/modules/rf/rf_jammer.cpp` safety cutoff raised from 30 s to 5 min (`MAX_JAMMER_RUNTIME 30000`, checked in the four jam loops). Layout knobs untouched (`CLEAR_UI_ROWS 3`, `CLEAR_UI_ROW_INSET_X 3`, `CLEAR_UI_ROW_GAP 2`, `CLEAR_UI_ROW_ROUND 3`, `CLEAR_UI_TIP_LINES 3`, `CLEAR_UI_IND_WIDTH 4`). Bands, ML_DATUM row centering, measured width+height fit rule, palette, scroll indicator, status band persistence and `renderedClearUi` scroll gate all carried over from v0.18 unchanged.
- Dispatch survey (Task 1): every menu in `src/core/menu_items/*.cpp` calls `loopOptions` with MENU_TYPE_SUBMENU or default MENU_TYPE_REGULAR, so ordinary utility lists at any nesting depth already route through `clearUiRender`. Dedicated paths intentionally remain for: compact radio lists (`rf_scan.cpp`, `rf_protopirate.cpp` pass compact=true), interpreter menus (`bjs_interpreter/menu_js.cpp` passes interpreter=true), the main-menu hover carousel (`main_menu.cpp`, hover lambdas by design), and specialized single-purpose screens (`setBrightnessMenu` slider, `Timer` setup/countdown, reverse shell page, spectrum/waterfall plots, `scrollableTextArea`, `spectrum_plot`). No behavioral change beyond the added prefix handlers.
- Context overrides shipped: `Microphone > Spectrum` = audio spectrum, `NRF24 > Spectrum` = 2.4 GHz band, generic `Spectrum` for RF lists. Context matching is exact and case-insensitive (`equalsIgnoreCase`), so it only fires for the stable fixed titles above; menus with dynamic titles (`GPS (9600 bps)`, `Infrared Tx: x Rx: y`, `Radio Frequency (...)`, RFID module suffix, Connect via `getName()`) rely on unique labels or generic entries instead.
- Remaining intentionally-blank labels (coverage report): timezone rows (`UTC±h (City...)`), keyboard language names, hour/minute digit pickers, board SPI pin preset names from `boards.h`, and script filenames in Load... dialogs. These are value pickers where the label already states the value.
- Checks still owed on hardware (compile success is not proof): C19 marker visible in the title band; tooltips resolve in Bluetooth / Wi-Fi / Ethernet / Clock / Others / Scripts / GPS / IR / LoRa / NRF24 / FM / Wire Tools / RF / RFID / Connect menus and their nested submenus; `Hidden Networks:` and `Daylight Savings` toggles show their help; nested lists still center vertically; scroll indicator tracks selection; battery/clock survive redraws. Do not flash until eyeballed.
- Boot verified over serial on this build: reaches `stage=first-mainMenu`; heap free 141043 bytes (minEver 140863), PSRAM free ~8.0 MB. Boot-time `ledcAttach`/`openThemeFile` lines are benign ESP32 framework notices, not errors.

## Flash command
```
esptool --chip esp32s3 --port /dev/ttyACM0 --baud 921600 write-flash 0x0 Bruce-lilygo-t-embed-cc1101.bin
```

## Verification checklist (run on hardware after manual flash)
- Display startup and black-screen fix.
- Rotary navigation and selection; carousel wraparound; return from apps and nested menus.
- Theme persistence after reboot; palette fallback after a config reset.
- Tooltip accuracy on known entries vs blank unknown entries; exiting custom screens.

Always build fresh from source; never reuse an older binary as a new build. Documentation and packaging do not by themselves change firmware behavior.
