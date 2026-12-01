# AGENTS.md — Permanent Development Instructions

These instructions are permanent. Apply them on every iteration of the Bruce Clear UI project (LILYGO T-Embed CC1101 Plus).

## Remotes
- `origin` = https://github.com/Subcio2004/Lilygo-T-embeded-Bruce-ClearUi.git — this project's source of truth. Push here.
- `upstream` = https://github.com/BruceDevices/Bruce.git — original Bruce firmware. Preserve this remote. Fetch/rebase from it when rebasing base changes; do not remove or repoint it.

## Scope of changes
- This is presentation-only work unless told otherwise. Do not change firmware functionality during setup or documentation passes.
- Preserve working hardware drivers, pin assignments, radio/network behavior, packet handling, application logic, existing fixes, and the black-screen/backlight fix (env `lilygo-t-embed-cc1101`, BL GPIO21, ST7789 170x320, ROTATION=3).
- Keep rotary navigation, selection callbacks and input timing intact.
- Do not make feature-specific changes to disruptive radio or network functions.

## Colors and theme
- Bruce's saved colors (`bruceConfig.bgColor/priColor/secColor`) are the single source of truth via `clearUiPalette(...)` in `src/core/settingsColor.h`. Unset (zero) colors fall back to charcoal `2945`, panel `4228`, accent `07FF`.
- Change only decorative colors to the shared palette. Keep semantic colors, data graphs and status indicators. Do not blanket replace color constants.

## Renderer / menus
- Renderer lives in `src/core/display.cpp` (marker `CLEAR_UI_V09_RENDERER`). It routes eligible submenus plus bordered non-compact non-interpreter regular lists through `clearUiRender` at any nesting depth. Legacy `displayScrollingText` runs only when Clear UI does not own the frame.
- Keep compact dialogs, interpreter menus, hover renderers and touch-specific behavior on the original renderer.

## Tooltips
- Editable table: `src/core/clear_ui_help_entries.inc` using `CLEAR_HELP("parent", "label", "Plain description.")`. Empty parent matches any menu; use an exact parent title for ambiguous labels.
- Verify descriptions against the real action in source. Everyday settings, file management, ordinary apps and benign diagnostics only. Never invent text, echo the label, add filler, or give operational help for disruptive tools. Unknown labels render blank. Keep fixed footer space and word wrapping.

## Packaging / upgrades
- Ship downloadable ZIP upgrades. Never overwrite newer source with an older ZIP.
- Always build fresh from source with the working Plus environment and inherited flags; never reuse an older binary as a new build.
- Exclude `.pio`, build caches, compiled binaries and temporary files from commits (see `.gitignore`).

## Documentation
Keep these current with every release: `README_PROJECT_CONTEXT.md` (history, requirements, known bugs, future plans), `CHANGELOG.md`, `BUILD_REPORT.md`, and this `AGENTS.md`.

## Workflow
- Before any public push, scan tracked source for credentials, Wi-Fi passwords, API keys and personal information.
- Commit and push every completed update to `main` and report the commit hash afterward.
- Never automatically flash the device; flash only when explicitly asked.
- Keep upstream licensing (AGPL-3.0-or-later) and attribution.
