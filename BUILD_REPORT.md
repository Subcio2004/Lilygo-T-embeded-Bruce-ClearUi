# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.13)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build).
- RAM: 39.6% used (129768 bytes of 327680).
- Flash: 27.3% used (4585990 bytes of 16777216).
- Merged image: `Bruce-lilygo-t-embed-cc1101.bin`, ~4.65 MB, written at `0x0`.
- Firmware SHA-256: `4b79bcdf4210e0aab4ef17e44620e948b67b9ab3584223c28756f4f47078080e`
- Verified in compiled image: `C13` marker present; added utility descriptions (e.g. "Scan and connect to Wi-Fi networks.") present.
- Verified in source: header 14 / rowH 17 / footer 24 layout, five-row guard, case-insensitive description matching, palette defaults 07FF / 4228 / 2945.
- Row-count math at CC1101 Plus landscape (tftWidth=320, tftHeight=170): x=8, y=STATUS_BAR_HEIGHT(30)+2=32, w=304, h=130; rows=(130-14-24)/17 = 5 visible rows. Confirmed five rows fit.
- Warnings from edited files (`display.cpp`, `theme.h`, `config.h`, `config.cpp` Clear UI changes): none. The lone `-Wtype-limits` warning at config.cpp:835 is pre-existing in `validateBadUSBBLEKeyDelay` and unrelated to Clear UI.
- Clean build ~246s; incremental ~70s.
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
