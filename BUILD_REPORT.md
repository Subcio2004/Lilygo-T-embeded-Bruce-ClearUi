# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.12)
- Status: SUCCESS.
- RAM: 39.6% used (129768 bytes of 327680).
- Flash: 27.3% used (4584886 bytes of 16777216).
- Merged image: `Bruce-lilygo-t-embed-cc1101.bin`, ~4.65 MB, written at `0x0`.
- Warnings in edited files (`display.cpp`, `settingsColor.h`, `main_menu.cpp`): none.
- Clean build ~190s; incremental ~70s.
- Boot verified over serial: reaches `stage=first-mainMenu`; heap free ~141 KB, PSRAM free ~8 MB. Boot-time `ledcAttach`/`openThemeFile` lines are benign ESP32 framework notices (theme falls back to default), not errors.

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
