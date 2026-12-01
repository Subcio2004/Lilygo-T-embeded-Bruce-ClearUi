# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.15)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build). ~194s.
- RAM: 39.6% used (129768 bytes of 327680). Flash: 27.3% used (4586702 bytes of 16777216).
- Firmware SHA-256: `d9b71a7904b7112cde913eb287d128b3ae19689bc3d199e9dbb7a290d667658a`
- Verified in compiled image: added descriptions present (Wifi, Connect to Wifi, Start WiFi AP, SSH, Bluetooth); `[CLEAR_UI]` debug format present.
- Verified in source: centralized knobs `CLEAR_UI_ROWS 5`, `CLEAR_UI_ROW_TARGET 21`, `CLEAR_UI_BOTTOM_MARGIN 4`, `CLEAR_UI_ROW_INSET_X 3`, `CLEAR_UI_ROW_GAP 2`; measured heights via `tft.fontHeight` for title, footer and label sizes; `drawStatusBar()` invoked inside the renderer to restore battery/clock/icons; marker `C15` drawn in the header band; footer clamps to `innerBottom`.
- Geometry on CC1101 Plus landscape (tftWidth=320, tftHeight=170): left=5, header(=STATUS_BAR_HEIGHT)=30, area=170-30-4=136; rowsHeight=5*21=105, footer=31 (>= minFooter 20), rowH stays 21. Rows span y=30..135, description band fy=135..164, bottom margin at 166. Five rows plus wrapped tooltip fit with no overlap; backgrounds clamp inside `[left, tftWidth-left] × [header, innerBottom]`.
- Combined header: status info drawn on upper half of the STATUS_BAR_HEIGHT band, menu title on lower half, counter + marker right-aligned on the same lower-half line. Removes the previous separate title strip.
- Warnings from Clear UI edits: none in edited files. Remaining `[-Wodr]`/`[-Wlto-type-mismatch]` notices come from `lib/TFT_eSPI` headers and pre-date this work.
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
