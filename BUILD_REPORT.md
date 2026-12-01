# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.14)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build). ~198s.
- RAM: 39.6% used (129768 bytes of 327680). Flash: 27.3% used (4586514 bytes of 16777216).
- Firmware SHA-256: `68825d23cdfbbfb3caa4020f3bd9f054ff528d2742e876f5a3c95d6a4a2f7366`
- Verified in compiled image: `C14` marker present; added descriptions present (Wifi, Connect to Wifi, Start WiFi AP, SSH, TelNet); `[CLEAR_UI]` debug format present.
- Verified in source: `top = STATUS_BAR_HEIGHT`, `footer = 40`, `rows = 5`, `C14`, `[CLEAR_UI]` log line; MENU_TYPE_REGULAR path no longer gated on `border`.
- Geometry on CC1101 Plus landscape (tftWidth=320, tftHeight=170): left=8, top=STATUS_BAR_HEIGHT=30, bottom=4, w=304, h=136; header=14, footer=40, rowsArea=82, rows=5, rowH=16. Rows span y=44..124, description band fy=126..164, bottom margin to 166. Five rows and the tooltip area fit with no overlap.
- Tooltip root cause found and fixed: bordered=false utility lists previously bypassed the Clear UI renderer and the legacy scroll repainted the footer. Now handled by the common renderer, with the scroll guard and serial logging.
- Warnings from Clear UI edits: none. Only a pre-existing `-Wtype-limits` notice remains in `validateBadUSBBLEKeyDelay`.
- Compilation success is not treated as proof of the fix; on-panel confirmation (five readable rows, tooltips, wrap, selection scroll, marker in status bar) is still owed on hardware.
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
