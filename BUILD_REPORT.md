# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.18)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build). ~197s.
- RAM: 39.6% used (129768 bytes of 327680). Flash: 27.3% used (4587398 bytes of 16777216).
- Firmware SHA-256: `9117cba0e10c22747aef6c975b262de6f12bd6eb0b6ccadddf36b2f5630c2166`
- Verified in compiled image: marker `C18` present; `[CLEAR_UI]` debug format unchanged from v0.17 (still logs visible-row / scroll fields); tooltip descriptions preserved (Wifi, Connect to Wifi, Start WiFi AP, SSH, Bluetooth).
- Changed function: `clearUiRender` in `src/core/display.cpp`. Layout knobs untouched (`CLEAR_UI_ROWS 3`, `CLEAR_UI_ROW_INSET_X 3`, `CLEAR_UI_ROW_GAP 2`, `CLEAR_UI_ROW_ROUND 3`, `CLEAR_UI_TIP_LINES 3`, `CLEAR_UI_IND_WIDTH 4`). Bands, palette, scroll indicator, status band persistence and `renderedClearUi` scroll gate all carried over from v0.17 unchanged.
- Vertical alignment fix: row labels and selection arrow now drawn with middle-left datum (`ML_DATUM`, value 3 from `lib/DisplayDrivers/src/backends/tft_defines.h`) using `y = ry + rowHeight / 2`, identical for selected / unselected / disabled rows. No mixing of middle-vs-top alignment on the same text pass. Title/count/C18 band keeps top-left datum; tooltip drawing explicitly re-applies `TL_DATUM` before wrapping so middle-left never leaks into the tooltip rect. Text datum, size and color saved/restored around each frame.
- Fit rules: `tft.textWidth(label)` measured with FM must stay inside `labelArea`; `tft.fontHeight(FM)` measured must stay inside `rowHeight`. Any failure drops the label to FP so glyphs cannot bleed outside their row background. Horizontal clip via `clearUiClip` inside `labelArea`. No silent skip when metrics exceed bounds.
- Geometry on CC1101 Plus landscape (tftWidth=320, tftHeight=170): left=7 right=313 rowsWidth=306; borderTop=2 borderBottom=168; statusBottom=18; titleTop=21 titleBottom=34; rowsTop=38 rowPitch=28 rowHeight=25 → rows at y=38,66,94 each height 25, midpoint y at rowCenter; last row ends y=119 ≤ tooltipTop=125 ✓ no overlap. Tooltip panel x≈9 width≈302 y=125 height≈35 ending y=160 ≤ borderBottom=168 ✓. Scroll indicator column at right edge inside rows area width=4; labels clipped to leave that column clear. C18 marker hugs counter on its left inside y=21..34, never touching status. Measured font metrics with GLCD font id FP=1: height ≈ 8 px, width("Ag") ≈ 12 px; medium FM=2 roughly doubles both. With rowHeight=25 the medium glyph height fits comfortably and centers on the row midpoint.
- Checks still owed on hardware (compile success is not proof): labels vertically centered inside each row background across selected/unselected/disabled states; labels never extend outside the selection bar; ">" arrow aligned identically to label baseline; three rows visible; scroll indicator tracking selection at start / middle / end; short menus (≤3 options) show every row with full-height indicator column; long labels clip inside their row rect; tooltip wraps inside its rectangle and updates on each rotary step; battery/clock survive redraws. Do not flash until eyeballed.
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
