# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.17)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build). ~201s.
- RAM: 39.6% used (129768 bytes of 327680). Flash: 27.3% used (4587370 bytes of 16777216).
- Firmware SHA-256: `44f4031093dfff129d1d310fe5fb5b6649bdd256f4a2d11eda9fc2656a1d1522`
- Verified in compiled image: marker `C17` present; updated `[CLEAR_UI]` debug format with visible-row / scroll fields present; tooltip descriptions present (Wifi, Connect to Wifi, Start WiFi AP, SSH, Bluetooth).
- Changed functions: `clearUiRender` in `src/core/display.cpp`. Layout knobs at the top of the file: `CLEAR_UI_ROWS 3`, `CLEAR_UI_ROW_INSET_X 3`, `CLEAR_UI_ROW_GAP 2`, `CLEAR_UI_ROW_ROUND 3`, `CLEAR_UI_TIP_LINES 3`, `CLEAR_UI_IND_WIDTH 4`. Bands derived proportionally from runtime `tftWidth`/`tftHeight` against the reference 320x170 panel. Display state saved/restored at entry/exit. Backgrounds painted before text. Status band untouched during redraws so battery/clock/icons persist. `displayScrollingText` still skipped whenever `renderedClearUi=true`.
- Font metrics in code (GLCD font id FP=1): measured via `tft.fontHeight(FP)` ≈ 8 px height, `tft.textWidth("Ag", FP)` ≈ 12 px; medium `FM=2` roughly doubles both. Queried at runtime; labels fall back to FP when medium size does not fit `labelArea`. Selected row ink dark on cyan; unselected white on gray; disabled dimmed gray via `clearUiBlend`.
- Geometry on CC1101 Plus landscape (tftWidth=320, tftHeight=170): left=7 right=313 rowsWidth=306; borderTop=2 borderBottom=168; statusBottom=18; titleTop=21 titleBottom=34; rowsTop=38 rowPitch=28 rowHeight=25 → rows span y=38, 66, 94 each height 25 ending y=119 ≤ tooltipTop=125 ✓ no overlap. Tooltip panel x≈9 width≈302 y=125 height≈35 ending y=160 ≤ borderBottom=168 ✓. Scroll indicator column drawn at right edge inside rows area x≈306 width=4; labels clipped to leave that column clear. Title/count/marker `C17` inside y=21..34, marker hugs counter on its left and never touches status. `CLEAR_UI_ROWS` reduced from 5 to 3 so visible count matches reserved area exactly.
- Checks still owed on hardware (compile success is not proof): labels actually visible on selected/unselected/disabled rows; three visible rows on the CC1101 Plus panel; scroll indicator tracks selection at start / middle / end; short menus (≤3 options) show every row with full-height indicator column; long labels clip without bleeding outside their row; tooltip wraps inside its rectangle and updates on each rotary step; status battery/clock survive redraws. Do not flash until eyeballed.
- Boot verified over serial on the previous build: reaches `stage=first-mainMenu`; heap free ~141 KB, PSRAM free ~8 MB. Boot-time `ledcAttach`/`openThemeFile` lines are benign ESP32 framework notices, not errors.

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
