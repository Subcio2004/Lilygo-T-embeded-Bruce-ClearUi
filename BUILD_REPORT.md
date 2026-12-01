# Build Report

How the Clear UI firmware is compiled for the LILYGO T-Embed CC1101 Plus, and the latest verified results.

## Environment
- PlatformIO. Toolchain from the existing working Plus setup; build flags inherited unchanged. Do not alter backlight or board setup.
- Platform/env: `lilygo-t-embed-cc1101` (this IS the black-screen/backlight fix: BL GPIO21, ST7789 170x320, ROTATION=3). Using `env:lilygo-t-embed` (BL GPIO15) yields a black screen.
- Command: `pio run -e lilygo-t-embed-cc1101`

## Latest build result (v0.16)
- Status: SUCCESS after a full PlatformIO clean (`pio run -t clean` then build). ~196s.
- RAM: 39.6% used (129768 bytes of 327680). Flash: 27.3% used (4587086 bytes of 16777216).
- Firmware SHA-256: `f8eb349cdd9430ade25064a705229b137030cd1f3d84033e81ea9ecdd9ee737c`
- Verified in compiled image: marker `C16` present; tooltip descriptions present (Wifi, Connect to Wifi, Start WiFi AP, SSH, Bluetooth); updated `[CLEAR_UI]` debug format present.
- Verified in source: centralized knobs `CLEAR_UI_ROWS 5`, `CLEAR_UI_ROW_INSET_X 3`, `CLEAR_UI_ROW_GAP 2`, `CLEAR_UI_ROW_ROUND 3`, `CLEAR_UI_TIP_LINES 3`; bands derived from measured `tft.fontHeight(FP)` plus `STATUS_BAR_HEIGHT`; status drawn once by `drawMainBorder()` (no per-render call); display state saved/restored at entry/exit; backgrounds pass runs before text pass; labels and descriptions clipped to their rectangles via `clearUiClip` / `clearUiWrap`; menu title clipped to fit beside counter and marker.
- Geometry on CC1101 Plus landscape (tftWidth=320, tftHeight=170): left=5 right=315 w=310. Status band y=2..STATUS_BAR_HEIGHT(~30). Title/count band y=32..42 (title height measured ~8). Rows band y=44..135, pitch≈18 bar≈16 → five selection bars span y=44..132. Tooltip band y=137..163 reserves three measured wrapped lines (~8 each). Border rounded rect drawn inside `[left, right] × [2, tipBottom]`. Backgrounds fill inside `[0..tftWidth] × [STATUS_BAR_HEIGHT..tipBottom]` only; status band untouched. Five rows, title, marker, tooltip all fit without overlap.
- Renderer applies at MENU_TYPE_MAIN/SUBMENU/REGULAR; shared cyan/gray palette preserved; rotary callbacks unchanged; help table untouched. Hardware and radio code untouched.
- Warnings from edited files: none. Remaining `[-Wodr]`/`[-Wlto-type-mismatch]` notices come from `lib/TFT_eSPI` headers and pre-date this work; `libmad`/`helix-aac` stringop warnings are library-side and unrelated.
- Compilation success is not treated as proof of the fix; on-panel confirmation still owed: shorter status band with battery visible, title/count/C16 in their own strip with no overlap onto status or rows, five centered selection bars with clipped labels, wrapped tooltip inside its own band, status surviving redraws.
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
