# Bruce Clear UI — Project Context and Handoff

Living project record, not a build report. See BUILD_REPORT.md for compile numbers.
Last updated: 2026-12-02 · Package line: v0.18 · Repository origin: https://github.com/Subcio2004/Lilygo-T-embeded-Bruce-ClearUi (branch `main`). Upstream preserved at https://github.com/BruceDevices/Bruce.

## Project goal
Make Bruce firmware easier to understand, navigate and modify on a LILYGO T-Embed CC1101 Plus (external-antenna version). Keep Bruce's existing working application implementations, hardware drivers and rotary controls. Improve presentation rather than rewrite the firmware or add radio functions. Upgrades ship as downloadable ZIPs and are integrated, built and flashed locally. No GitHub connection is required to build.

## Requirements (carry forward)
- Main menu: horizontal rotary carousel. Large selected icon; smaller previous/next icons with names; wraparound; press to open. Position counter.
- Standard menus: readable vertical lists, clear selection, consistent spacing and position indicator. Nested menus follow the same style at any depth.
- Shared theme: charcoal background, dark-gray panels, cyan accent, high-contrast readable text across status bar, border, carousel, nested menus and ordinary legacy screens. Keep meaningful semantic colors (errors, indicators, graphs).
- Theme source of truth is Bruce's saved colors via `clearUiPalette(...)`; unset colors fall back to charcoal `2945`, panel `4228`, accent `07FF`. Legacy apps keep original layout where needed but share the theme where supported.
- Tooltips explain what the selected everyday utility actually does, in plain English, verified against the real action. Never echo the label, add filler, or write operational help for disruptive tools. Unknown entries show blank.
- Device-specific visibility profile: hide options needing absent hardware; optional accessory menus enabled separately. Do not auto-start radio functions.
- Keep palette and help definitions centralized and editable, separate from rendering logic.
- Preserve the black-screen fix, startup behavior, rotary navigation and hardware. Do not flash automatically.

## History and evidence
| Version | Intent / outcome |
|---|---|
| v0.1-0.2 | Contextual-help and list-styling prototypes; source patches, not standalone firmware. |
| v0.3 | Horizontal carousel with adjacent icon previews. |
| v0.4 | Stock Plus hardware visibility profile and optional accessories. |
| v0.5 | Shared styling/help groundwork. Black screen fixed and confirmed on hardware; colors/tooltips still inconsistent. |
| v0.6 | Status bar, nested-menu and tooltip repair. List moved below status strip; empty help boxes suppressed. Some legacy menus still appeared. |
| v0.7 | Edge/outline polish: full-screen background clear, consistent status separator. Low visual delta. |
| v0.9 | Shared palette as source of truth; contrast-aware rows; fixed help footer with wrap+ellipsis; editable context+label help table; shared rendering for eligible submenus and bordered regular lists; scroll repaint protection. |
| v0.10 | Version re-tag. No visual change. |
| v0.11 | Palette fallback guard for unset saved colors; keeps charcoal+cyan on first boot / config reset while honoring saved colors. |
| v0.12 | Diagnostic-kit release built fresh from source; help table verified; added AGENTS.md and formalized project docs. No functionality change. |
| v0.13 | Layout rebuilt from runtime dims (header 14 / rowH 17 / footer 24) so five rows fit at 320x170 instead of two; removed oversized text-size-2 path. Case-insensitive context-aware tooltips with added connectivity/hardware-info/benign-diagnostic coverage. Shared default palette 07FF/4228/2945 with one-time `paletteMigrated` save migration. Visible C13 marker. Built from cleaned env; SHA in BUILD_REPORT.md. Not yet eyeballed on hardware. |
| v0.14 | Hardware-tested v0.13 then refined. Root cause of missing tooltips found: MENU_TYPE_REGULAR was gated on `border`, so bordered=false utility lists bypassed the renderer and legacy scroll overwrote the footer; removed the gate. Five taller adaptive rows, top pad cut to STATUS_BAR_HEIGHT, fixed ~40px description band, larger font when it fits. Version marker moved into the status bar and renamed C14. Added `[CLEAR_UI]` serial debug logging of context/label/resolved description/draw coords. Verified Connect-to-Wifi/Start-WiFi-AP/SSH/Brightness descriptions match real labels. Built from cleaned env; SHA in BUILD_REPORT.md. |
| v0.15 | Hardware-tested v0.14 then refined. Combined header: status info (clock/battery/icons) and menu title/counter now share the STATUS_BAR_HEIGHT band; no separate title strip and no wasted gap above the list. Row height bumped to ~21 via centralized `CLEAR_UI_ROW_TARGET`. All vertical math driven by measured `tft.fontHeight` so labels center inside each selection bar. Battery and charging indicators restored inside every Clear UI frame. Backgrounds clamp inside the list area; labels/descriptions clip to their rects. Renderer still applies at every menu depth and shares the palette + rotary carousel. Layout knobs centralized at the top of display.cpp. Marker renamed C15. Built from cleaned env; SHA in BUILD_REPORT.md. |
| v0.16 | Hardware-tested v0.15 then refined. Rewrote the renderer around exclusive vertical bands derived from measured font metrics and STATUS_BAR_HEIGHT: status, title/count, rows, tooltip each own their own strip; backgrounds painted before text; labels and descriptions clipped inside their rects; title clipped to fit beside counter and marker. Status drawn once by drawMainBorder and never wiped by redraws, so battery / charging / clock / connectivity icons survive every frame; the renderedClearUi scroll guard still keeps legacy repaint from overwriting rows or tooltip. Marker renamed C16 and lives inside the title strip. Display state saved/restored at entry/exit. Renderer still applies at every menu depth, shares the palette and rotary carousel, and reads the same help table. Layout knobs at the top of display.cpp reduced to rows, insets, gaps, corner radius and tooltip line count. Built from cleaned env; SHA in BUILD_REPORT.md. |
| v0.17 | Hardware-tested v0.16 then refined. Root cause of invisible menu labels fixed: `tft.drawString` was passing the size into the TFT_eSPI font-id slot so medium labels used an unregistered font; every call now passes font id FP explicitly and scales via `setTextSize`. Three-row layout derived proportionally from runtime tftWidth/tftHeight against a 320x170 reference panel: status y2..18, title/count y21..34, rows at y38/66/94 height 25 width≈306 starting x=7, tooltip y=125 height≈35 width≈302 x=7, outer border y2..168. `CLEAR_UI_ROWS` reduced to 3 to match. `visibleCount = min(3, optionCount)` and `firstVisible = clamp(index-1, 0, count-visibleCount)` so scrolling keeps selection near the top; narrow proportional scroll indicator drawn inside the right edge of each row column, outside label bounds. Label width measured via `tft.textWidth`, label height via `tft.fontHeight`; falls back to FP when medium size does not fit. Selected dark-on-cyan / unselected white-on-gray contrast preserved. Status drawn once and preserved across redraws; `renderedClearUi` still gates legacy scroll. Marker renamed C17 inside title strip. Palette, help table, rotary carousel and hardware/radio unchanged. Built from cleaned env; SHA in BUILD_REPORT.md. |
| v0.18 | Hardware-tested v0.17 then refined. Row labels and selection arrow switched to middle-left datum (`ML_DATUM`) at `y = ry + rowHeight / 2`, identical for selected/unselected/disabled rows, so glyphs center vertically inside each selection bar instead of sitting too low and bleeding outside the background. Title/count/C18 band keeps top-left datum in its own strip; tooltip drawing explicitly restores TL_DATUM before wrapping so middle-left never leaks into that rect. Fit rule checks measured `tft.textWidth` AND `tft.fontHeight(FM)` against the reserved rowHeight; either failure drops size to FP. Horizontal clip via `clearUiClip` inside labelArea still applies. Marker renamed C18 in the title strip. Three-row layout, scroll indicator, cyan/gray palette (`clearUiPalette`), tooltip table (`clear_ui_help_entries.inc`), status drawn once by `drawMainBorder`, `renderedClearUi` scroll gate and rotary navigation preserved unchanged. Application code and hardware drivers untouched. Renderer shared at every menu depth. Built from cleaned env; SHA in BUILD_REPORT.md. |

## Current state (verified vs proposed)
- Implemented and compiled: runtime-dimension renderer layout fitting five rows at 320x170, case-insensitive context-aware tooltips, shared default palette 07FF/4228/2945 with one-time saved-palette migration, shared palette + fallback, Clear UI renderer routing for eligible menus at any depth, scroll repaint guard, contrast-aware rows, wrapped help footer, carousel palette + wraparound + counter, visible C13 marker.
- Compiled: yes, via `pio run -e lilygo-t-embed-cc1101` (see BUILD_REPORT.md). Latest boot reaches main menu.
- Hardware-tested by the tool: boot + serial only. Full on-panel acceptance (theme persistence after reboot, fallback after config reset, tooltip accuracy, nested return, carousel wraparound) still to be confirmed on device by the user.

## Known issues / limitations
- Help table is curated, not a complete catalog of every Bruce tool. Unknown labels intentionally render blank.
- Some legacy application screens keep their own layout; they follow the theme where supported but are not fully restyled.
- On-board appearance after reboot/config-reset not yet eyeballed on hardware.
- Hardware pin availability and board revision details are unresolved; treat proposed connections as unverified.

## Future plans
- Broaden verified tooltip coverage for remaining benign utilities; keep rejecting generic filler.
- Audit any remaining decorative hardcoded colors against the shared palette (decorative only).
- Confirm theme persistence and palette fallback on hardware; then tighten the acceptance checklist here.
- Keep packaging every completed update as a ZIP and pushing to `main`; report commit hash each time. Never overwrite newer source with an older ZIP. Never auto-flash.

## Deferred ideas (not scheduled)
Separate frontend (chose to unify colors on Bruce's own UI instead). Raspberry Pi architecture. Optional XIAO ESP32-C5 expansion base (separate future project, `README_base.md`); no coprocessor integration implemented. Preserve standalone operation.

## Handoff rule
Read AGENTS.md, README_PROJECT_CONTEXT.md and CHANGELOG.md before changing anything. Prefer actual source and build evidence over historical claims. After each iteration, record version, actual changes, build result, tested result and known issues, distinguishing proposed vs implemented vs compiled vs hardware-tested. Keep upstream license and attribution.
