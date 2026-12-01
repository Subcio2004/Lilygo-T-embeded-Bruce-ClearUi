# Changelog

Presentation-only Clear UI work on Bruce firmware for the LILYGO T-Embed CC1101 Plus. Format follows Keep a Changelog; versions are incremental ZIP upgrades applied to a working checkout.

## v0.12
- Diagnostic-kit release built fresh from source (not a copied binary).
- Help table verified and kept accurate; benign-diagnostic and everyday-utility coverage confirmed against real menu labels. Unknown labels still render blank.
- Added `AGENTS.md` with permanent development instructions; formalized `README_PROJECT_CONTEXT.md`, `CHANGELOG.md`, `BUILD_REPORT.md`.
- Renderer, shared palette and dispatch confirmed intact (see BUILD_REPORT.md). No functionality changes.

## v0.11
- Palette fallback guard: unset (`0`) saved UI colors resolve to charcoal `2945`, panel `4228`, accent `07FF`. Saved colors still win when present. Presentation-only, behavior untouched.

## v0.10
- Version re-tag of v0.9 across docs. No visual change.

## v0.9
- Shared palette becomes the single source of truth: `clearUiPalette(bgColor, priColor, secColor)`.
- Contrast-aware text on selected/unselected rows. Fixed-height help footer with up to 3 wrapped lines and ellipsis. Context+label help lookup from an editable table; unknown labels blank.
- Both standard submenus and eligible bordered regular menus share one list renderer at any nesting depth. Legacy scroll suppressed only when Clear UI owns the frame. Compact dialogs, interpreter menus, hover renderers and touch keep the original renderer.

## v0.7
- Edge/outline polish: full-screen background clear so margins never keep stale colored pixels; consistent full-width separator under the reserved status band.

## v0.6
- Status bar, nested-menu and tooltip repair pass. List area moved below the status strip; redundant/empty help panels suppressed; a few inaccurate labels corrected.

## v0.5
- Shared styling and help groundwork. Black-screen/backlight fix confirmed working on hardware. Main-menu colors and tooltip coverage still inconsistent at this point.

## v0.4
- Stock Plus hardware visibility profile and optional accessory menus.

## v0.3
- Horizontal carousel with adjacent icon previews.

## v0.1 - v0.2
- Initial contextual-help and list-styling prototypes (source patches, not standalone firmware).
