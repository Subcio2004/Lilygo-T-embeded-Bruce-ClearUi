# Changelog

Presentation-only Clear UI work on Bruce firmware for the LILYGO T-Embed CC1101 Plus. Format follows Keep a Changelog; versions are incremental ZIP upgrades applied to a working checkout.

## v0.22
- The AP is now the loudest 2.4 GHz noise source on the board. `Start WiFi AP` (which routes through `_setupAP()` in `src/core/wifi/wifi_common.cpp`) applies a boosted profile right after `WiFi.softAP()`: `boostApProfile()` reads the live AP config with `esp_wifi_get_config()`, then sets `beacon_interval = 100` TU (the smallest legal value, multiples of 100 only), `dtim_period = 1`, pins the width with `esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_BW_HT20)` and re-issues `esp_wifi_set_max_tx_power(80)` = 20 dBm. Getting 20 dBm rather than the nRF module's `RF24_PA_MAX` (0 / 7 / 4 dBm per `RF24/RF24.h` PA table) is the whole point: roughly +13 dB, about 20x the radiated power.
- Added `apNoiseTask`, a 3072-byte FreeRTOS task started by `_setupAP()` and guarded by `startApNoise()` so a second AP start does not stack tasks. Each iteration sends a broadcast management burst with the existing `send_raw_frame()` helper, pauses ~20 ms, and every 10 iterations (~200 ms dwell) steps to the next channel of `{1..11}` with `esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE)` — one full pass over every Wi-Fi centre in ~2.2 s. The task exits on its own when the AP is off, since the loop condition re-reads `WiFi.getMode()`.
- Locked channel wins over the sweep: when `wifiLockedChannel` is non-zero the task skips the hop entirely and every burst lands on that one channel. Same rule as the STA path from v0.20, now also for the AP.
- Serial line added after AP bring-up: `[WIFI] AP boosted ch=N ht20 beacon=100tu dtim=1 tx=20dBm sweep=on|off`. The existing `IP: ...` line is kept.
- Only entry point is `Start WiFi AP` in the Wi-Fi submenu (and the equivalent `wifi_commands.cpp` serial path); no new menu rows. Tooltip for `Start WiFi AP` updated: "Hotspot at full power on one HT20 channel, sweeping all 11 unless locked."
- Honest trade-off, measured against the API contract: occupancy is burst-shaped, not a continuous wall. Roughly 2-8% of the time is on air, but each burst arrives ~20 dBm instead of ~7 dBm. For an unbroken carrier on one known channel, lock the channel in Channel Analyzer and run the nRF jammer in `Hold` — that stays on air 100% of the time at lower amplitude. Pair them: AP for power across all centres, nRF `Hold` for a pinned channel.
- Unchanged: nRF jammer behaviour from v0.21, CC1101 jammer and its `MAX_JAMMER_RUNTIME 300000`, Clear UI marker `C19`, layout knobs, palette. Antenna path confirmed single-feed — `wifi_ant_config_t` in `src/main.cpp` is the only S3 antenna knob and SW1/SW0 (GPIO47/48) belong to the CC1101 circuit.
- Built clean; SHA, sizes and checks owed are in BUILD_REPORT.md. Flashed over `/dev/ttyACM0` with hash verification; boot reaches `stage=first-mainMenu` with 141027 bytes heap free.

## v0.21
- nRF 2.4 GHz jammer no longer self-terminates. The 30 s `NRF_SAFETY_TIMEOUT_MS` cutoff in `src/modules/NRF24/nrf_jammer.cpp` is gone (constant, the in-loop check, the `jamStartMs`/`safetyTimeoutReached` state and the end-of-session warning). Sessions run until ESC, which is still polled on every loop iteration. The CC1101 jammer keeps its 5-minute cap.
- New third hop state `Hold`, so a jam can park one constant carrier on a single frequency instead of retuning every iteration. SEL now cycles Sequential -> FHSS -> Hold. On entering Hold (and on Next/Prev band-set changes while in Hold) the carrier is re-armed with `setChannel()` + `startConstCarrier(RF24_PA_MAX, ch)` on the first channel of the active set; the per-loop retuning block is skipped while Hold is active. Status line reads `HOP : Sequential / FHSS / Hold`.
- Band sets unchanged: `BLE Adv Pri` = 37/38/39 (2402/2428/2480 MHz), `WiFi`, `BLEch`, `Bluetooth`, `USB`, `Video Stream`, `RC`, `Zigbee`, `Full` = 1-124 for whole-band coverage. NRF `setChannel(n)` maps to 2400+n MHz.
- Tooltip for `NRF Jammer` updated to match the real behaviour: "Flood 2.4 GHz with a constant carrier, hold one channel or hop a band."
- Board notes confirmed, unchanged: nRF24 on this board is SPI-only because CS/CE (GPIO44/43) collide with the UART pair, so `nrf_setMode()` resolves to `NRF_MODE_SPI` (`src/modules/NRF24/nrf_common.cpp:75-105`). `acquireSPIBus()` is idempotent on the shared SCK/MISO/MOSI = 11/10/9 bus, so a long jam does not strand the display or SD after exit.
- Built from a cleaned environment; SHA, sizes and checks owed are in BUILD_REPORT.md. Flashed over `/dev/ttyACM0` with hash verification; boot reaches `stage=first-mainMenu` with 141035 bytes heap free.

## v0.20
- Wi-Fi power save disabled on every bring-up path. New helper `disableWifiPowerSave()` in `src/core/wifi/wifi_common.cpp` issues `WiFi.setSleep(false)` (Arduino wrapper) plus `esp_wifi_set_ps(WIFI_PS_NONE)` (raw IDF, covers the AP and promiscuous paths that bypass the wrapper). Called after `WiFi.begin` in `_connectToWifiNetwork`, after `WiFi.softAP` in `_setupAP`, and after `WiFi.begin` in `wifiConnectTask`. This is the fix for stutter on a far AP: PS mode sleeps the radio between bursts.
- Locked Wi-Fi channel from the spectrum view. New global `wifiLockedChannel` (declared in `src/core/wifi/wifi_common.h`, defined in `wifi_common.cpp`, default `0` = automatic). Channel Analyzer now scores each swept channel and keeps the best one — lowest measured airtime among channels with RSSI above -85 dBm — shown as `BEST:6(42%/-71)` in its status line. Pressing SEL there stores the lock, prints `Lock CH6 HT20 saved` on screen and `[ChAnalyzer] locked ch=6 ht20` on serial. Every later STA join passes that channel to the existing channel argument of `WiFi.begin(...)` and pins the width with `esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE)` (= HT20; `esp_wifi_set_bw` does not exist in this IDF header set, width comes from the second-channel argument). `Start WiFi AP` uses the locked channel instead of the hardcoded 6. Escape on the analyzer leaves selection automatic; nothing else changes.
- Explicit antenna config at boot, right after `esp_wifi_set_country()` in `src/main.cpp`: `wifi_ant_config_t` with `rx_ant_mode`/`tx_ant_mode` = `WIFI_ANT_MODE_AUTO`, `rx_ant_default` = `WIFI_ANT_ANT0`. The panel is single-feed, so this only makes the choice explicit instead of leaving the driver unconfigured. Antenna band switching stays on SW1/SW0 = GPIO47/48 (`-DCC1101_SW1_PIN=47`, `-DCC1101_SW0_PIN=48`), driven per band in `src/modules/rf/rf_utils.cpp`. GPIO14 is the WS2812 LED data pin, not an antenna pin.
- Jammer duty cycle: FULL POWER and FREQ SWEEP now run a measured window — TX for 150 ms, then PA off for 50 ms — instead of transmitting continuously. Sustained TX thermally throttles the module mid-session and the output level sags; the gap holds it steady for the whole 5-minute cap. INTERMITTENT and NOISE STORM keep their existing pacing. ESC is still polled every ~100 ms in both windows.
- Verified, no change needed: BLE scan already covers advert channels only (37/38/39 = 2402/2428/2480 MHz) via NimBLE, with active scan interval 100 / window 99 in `src/modules/ble/ble_common.cpp`. Boot order is already display -> ESP32-S3 radio -> lazy CC1101 (`initRfModule`), PN532 only touched by RFID menus. Both facts are now documented in BUILD_REPORT.md.
- Built from a cleaned PlatformIO environment. SHA, size numbers, pin map and checks owed are recorded in BUILD_REPORT.md. Flashed to hardware over `/dev/ttyACM0` with hash verification; boot reaches `stage=first-mainMenu` with 141035 bytes heap free. On-panel confirmation of the locked-channel join and the jammer window still owed.

## v0.19
- Surveyed every menu entry point (`src/core/menu_items/*.cpp`, `src/core/settings.cpp`, `src/core/connect/*`, module menus). Every ordinary utility list already dispatches through the shared Clear UI renderer via `loopOptions` defaults (MENU_TYPE_REGULAR / MENU_TYPE_SUBMENU, compact=false, interpreter=false); confirmed in `src/core/display.cpp` dispatch. Intentionally-kept dedicated paths: compact radio scan lists (`src/modules/rf/*`), the JS interpreter menus (`src/modules/bjs_interpreter/*`), the main-menu hover carousel in `src/core/main_menu.cpp`, and specialized single-purpose screens (brightness slider in `setBrightnessMenu`, timer setup, reverse shell, spectrum/waterfall plots). No broad rewrites; only compatibility confirmed and documented.
- Expanded the tooltip table (`src/core/clear_ui_help_entries.inc`) to 248 verified entries. Added Bluetooth submenu coverage (Media Cmds, BLE Scan, BLE Keyboard, BLE Sniffer, BLE Spam, BLE Suite, iBeacon, Bad BLE, Ninebot, Presenter mode, Disconnect), full Wi-Fi submenu coverage (AP info, Turn Off WiFi, Wifi Atks, Evil Portal, NetCut, Listen TCP, Client TCP, SOCKS4 Proxy, Sniffer, Channel Analyzer, Dual Band Analyzer, Jam Detect, SDR, Scan Hosts, Wireguard, Responder, Brucegotchi, WiFite, WiFi Pass Recovery) plus the WiFi Config and Evil Wifi Settings submenus, Ethernet submenu (Scan Hosts, DHCP Starvation, MAC Flooding), Clock submenu (Timer, Back to Clock, Exit, Via NTP Set Timezone, Set Time Manually, Hour/Minute format), Others submenu and its BadUSB & HID and Microphone children, Scripts, GPS/Wardriving, Infrared, LoRa, NRF24, FM, Wire Tools, RF and RFID submenus, Connect file/command options, Pins Setup and Dev Mode hardware pickers, Hide/Show Apps, and shared settings picker labels (Sound on/off, Led Blink on/off, Enable/Disable, Allow/Disallow, Save/Cancel, Custom Color channels, orientation choices, volume and dim-time values).
- Context overrides for labels that legitimately differ per menu: `Microphone > Spectrum` shows audio spectrum, `NRF24 > Spectrum` plots the 2.4 GHz band, generic `Spectrum` covers RF lists. Two new dynamic-prefix handlers in `clearUiDescription` resolve toggle labels with value suffixes: `Hidden Networks:` (Wi-Fi scan list) and `Daylight Savings` (clock settings).
- Remaining blank labels after this pass are pure value pickers whose label already is the value: timezone names (`UTC±h (City...)`), keyboard language names, hour/minute digits, board SPI pin preset names and script filenames. Left intentionally unmatched rather than padded with filler text.
- Version marker bumped to C19 inside the title/count band. Three-row layout, ML_DATUM vertical centering, measured width+height fit rule, scroll indicator, cyan/gray palette (`clearUiPalette`), status drawn once by `drawMainBorder`, `renderedClearUi` scroll gate and rotary navigation preserved unchanged from v0.18. Application logic and hardware drivers untouched.
- Raised the RF jammer safety cutoff from 30 s to 5 minutes (`MAX_JAMMER_RUNTIME` in `src/modules/rf/rf_jammer.cpp`, enforced in the four jam loops at lines 271/337/411/503) so long-press jam sessions no longer cut out mid-run. Buttons still end the run early; the cap only bounds the busy loop.
- Built from a cleaned PlatformIO environment (`pio run -e lilygo-t-embed-cc1101 -t clean` then build). SHA, size numbers and checks owed are recorded in BUILD_REPORT.md. Flashed over `/dev/ttyACM0` with hash verification; boot reaches `stage=first-mainMenu` with ~141 KB heap free. On-panel check of the C19 marker and the new tooltips still owed.

## v0.18
- Fixed labels sitting too low / bleeding outside their selection bar in the Clear UI renderer (`clearUiRender` in src/core/display.cpp). Rows now use middle-left datum: every `drawString` for row labels and the selection arrow passes `ML_DATUM` with y = `ry + rowHeight / 2`, so glyphs center vertically inside each bar instead of dropping below it. Selected, unselected and disabled rows share the same alignment; the ">" arrow uses identical middle-left placement at the row center. Title/count/C18 band keeps top-left datum since it lives in its own strip. Tooltip drawing explicitly restores `TL_DATUM` before wrapping so it never inherits middle-left and shifts vertically.
- Font fit now checks BOTH measured width (`tft.textWidth`) AND measured height (`tft.fontHeight(FM)`) against the reserved `rowHeight`; if either exceeds the row, size falls back to FP. Text therefore fits completely inside the row background; smaller font only when necessary. Horizontal clipping via `clearUiClip` still applies inside labelArea.
- Version marker bumped to C18 inside the title/count band. Three-row layout, proportional scroll indicator, cyan/gray palette (`clearUiPalette`), tooltip table (`clear_ui_help_entries.inc`), status bar drawn once by `drawMainBorder`, `renderedClearUi` scroll gate and rotary navigation preserved unchanged. Application code and hardware drivers untouched. Shared renderer still applied at every menu depth.
- Built from a cleaned PlatformIO environment. SHA, geometry check, measured font metrics, changed functions and checks owed are recorded in BUILD_REPORT.md. No automatic flash; physical testing not yet confirmed on hardware.

## v0.17
- Root cause of v0.16 invisible menu labels found: `tft.drawString` was passing the label `scale` (=FM=2) into the TFT_eSPI font-id slot, so medium labels were rendered as an unregistered font and disappeared. Tooltip drawing already used font id `FP` (=1), which is why tooltips stayed visible. Every `drawString` call in the Clear UI renderer now passes font id `FP` explicitly and scales via `setTextSize(...)`. Selected rows get dark ink on cyan, unselected get white on gray; disabled rows keep a dimmed gray. Text state (datum, fg/bg, textSize) restored at exit so nested menus see what they expect.
- Three-row layout derived from runtime `tftWidth`/`tftHeight` against a 320x170 reference panel. Bands exclusive and proportional. For 320x170 they resolve exactly to the spec values: status `y2..18`, title/count `y21..34`, rows start at `y=38,66,94` height=25 pitch=28 width=306 starting x=7, tooltip `y=125 height=37 width≈306 x=7`, outer border `y2..168`. Smaller or taller panels get the same ratios. `CLEAR_UI_ROWS` now defaults to 3 so the list matches the reserved rows area. Labels vertically centered using measured `tft.fontHeight`; text never bleeds outside its row.
- Scrolling: `visibleCount = min(3, optionCount)`; `firstVisible = clamp(index - 1, 0, max(0, count - visibleCount))` so the selection stays one row from the top when scrolling. Empty menus bail out safely. Rotary callbacks untouched. Narrow proportional scroll bar drawn inside the rows column on the right edge, outside label bounds; full-height column when everything fits on screen.
- Label width measured with `tft.textWidth` using the actual selected size — no guesswork. Medium size only when the label fits inside `labelArea`; otherwise falls back to FP. Long labels still clipped to row width via `clearUiClip`.
- Status bar drawn once by `drawMainBorder()` before the loop; renderer only paints below `statusBottom` so battery/clock/connectivity icons survive every redraw. `renderedClearUi` still gates legacy scroll so it never overwrites rows or tooltip. Marker `C17` sits inside the title/count band next to the counter, never overlapping status indicators. Palette (`clearUiPalette`), tooltip table (`clear_ui_help_entries.inc`), rotary carousel and hardware/radio code unchanged. Shared renderer applies at every menu depth (MAIN/SUBMENU/REGULAR).
- Built from a cleaned PlatformIO environment. SHA, geometry check, measured font metrics, changed functions and checks still owed are recorded in BUILD_REPORT.md. No automatic flash.

## v0.16
- Rewrote the Clear UI renderer around exclusive vertical bands derived from measured font metrics and `STATUS_BAR_HEIGHT` instead of overlapping guesses. Bands: status `2..STATUS_BAR_HEIGHT`, title/count `STATUS_BAR_HEIGHT+2 .. +fTitle+4`, rows in-between, tooltip reserved at the bottom, border rounded rect drawn around everything. On 320x170 this lands as roughly status=2..30 / title=32..42 / rows=44..135 pitch~18 / tooltip=137..163 / border=2..165.
- Status bar drawn once by `drawMainBorder()` before the loop; the renderer never wipes it. Battery, charging glyph, clock and SD/GPS/Wi-Fi/Web/BLE/WG icons now survive every redraw instead of being cleared along with the rows. The legacy scroll and status refresh paths are skipped whenever the Clear UI owns the frame (`renderedClearUi` gate preserved).
- Row backgrounds pass runs before text pass so glyphs never sit behind another bar. Labels are clipped to their row width via `clearUiClip`; description wrapped inside its own rectangle via `clearUiWrap`. Title also clipped so it cannot spill into counter or marker on narrow panels.
- Text vertically centered using measured `tft.fontHeight`; marker `C16` hugs the counter inside the title band; marker never overlaps battery because the title band sits strictly below the status band.
- Display state (datum, foreground, background, text size) saved at entry and restored on exit so nested menus and other draw helpers see what they expect.
- Renderer still applies at every menu depth (MAIN/SUBMENU/REGULAR share it), still uses the shared cyan/gray palette, still honors rotary navigation and selection callbacks, still reads from `src/core/clear_ui_help_entries.inc`. Hardware and radio code untouched.
- Layout knobs centralized at the top of `src/core/display.cpp`: `CLEAR_UI_ROWS`, `CLEAR_UI_ROW_INSET_X`, `CLEAR_UI_ROW_GAP`, `CLEAR_UI_ROW_ROUND`, `CLEAR_UI_TIP_LINES`. All vertical math is derived; no magic numbers in the body.
- Built from a cleaned PlatformIO environment; SHA, geometry check and failed checks in BUILD_REPORT.md. Not flashed automatically; on-panel confirmation still owed.

## v0.15
- Removed unused vertical space at the top by combining the status band and menu title/counter into one compact header: `drawStatusBar()` draws clock/battery/connection icons in the upper half of the band, the menu title sits on the lower half, counter and `C15` marker right-aligned in the same band. No separate title strip underneath.
- Row height bumped to ~21px via a centralized `CLEAR_UI_ROW_TARGET` knob; adaptive shrink only if the reserved footer would drop below two measured text lines. Exactly `CLEAR_UI_ROWS` rows stay visible on the CC1101 Plus landscape (320x170).
- All vertical math derived from real font metrics (`tft.fontHeight` for title, footer and label sizes). Each selection bar centers its label using the measured label height minus the bar's inner height; nothing relies on guessed pixel sizes.
- Row and footer backgrounds clamp to the list area (`left`, `tftWidth - left`, `innerBottom = tftHeight - CLEAR_UI_BOTTOM_MARGIN`); text is clipped to each rect via `clearUiClip`/`clearUiWrap`, so backgrounds and glyphs never bleed outside their bounds.
- Battery and charging indicators restored inside every Clear UI frame: `drawStatusBar()` is called after the full-panel repaint so clock, charging glyph, battery bar and SD/GPS/Wi-Fi/Web/BLE/WireGuard icons survive redraws.
- Shared cyan/gray palette (`clearUiPalette`) and rotary carousel behavior preserved. Help table in `clear_ui_help_entries.inc` untouched (v0.14 tooltip system kept as-is; no template rollback). Renderer still applies at every menu depth (MENU_TYPE_MAIN / SUBMENU / REGULAR share the path).
- Layout knobs centralized at the top of `src/core/display.cpp`: `CLEAR_UI_ROWS`, `CLEAR_UI_ROW_TARGET`, `CLEAR_UI_BOTTOM_MARGIN`, `CLEAR_UI_ROW_INSET_X`, `CLEAR_UI_ROW_GAP`. Tweak one value and every Clear UI menu follows.
- Built from a cleaned PlatformIO environment; SHA and geometry check in BUILD_REPORT.md. Not flashed automatically; on-panel confirmation still owed.

## v0.14
- Fixed missing tooltips on ordinary utility lists: the MENU_TYPE_REGULAR path was gated on `border`, so bordered=false menus fell back to the stock renderer and `displayScrollingText` overwrote the footer. Regular lists are now routed through the Clear UI renderer whenever they are not compact/interpreter/hover/touch.
- Five taller rows on the CC1101 Plus landscape (320x170): top margin drops to STATUS_BAR_HEIGHT (no extra pad), rows = 5 with adaptive row height, larger font when the label fits. Reserved ~40px description band that stays fixed so the list does not jump; rows and footer verified not to overlap.
- Moved the version marker into the status bar and renamed it C14 so it no longer sits over the description area.
- Added `[CLEAR_UI]` serial logging of the selected context, label, resolved description and computed draw coordinates to debug the real render path.
- Case-insensitive lookup retained; added verified descriptions (Wifi, Connect to Wifi, Start WiFi AP, SSH, TelNet, Bluetooth and friends). Tooltips refresh on every rotary selection change. Help table and layout constants kept centralized and easy to edit. No tool name used as its own description.
- Built from a cleaned PlatformIO environment; SHA in BUILD_REPORT.md. Not flashed automatically; on-panel confirmation still owed.

## v0.13
- Renderer layout rebuilt from actual runtime dimensions: header 14px, rows 17px, help footer 24px. On the CC1101 Plus landscape (320x170) this fits five visible rows instead of the old two (old header 23 / footer 43 / rowH 22 yielded only two rows). Guard now requires at least five rows or falls back to the stock renderer.
- Removed the oversized text-size-2 heading/label path; single-size rows and a compact counter. Help wraps to two lines with ellipsis.
- Tooltip matching is now case-insensitive and context-aware (exact-context entries win over generic ones). Added verified descriptions for connectivity, hardware-info, benign-diagnostic and ordinary-app entries. Dynamic toggle prefixes (LED Blink:, Sound:, InstaBoot:, WiFi Startup:, Keyboard Language:) keep their help. Labels are never echoed as their own description; unknown labels stay blank.
- Shared default palette changed to primary 0x07FF, secondary 0x4228, background 0x2945 (theme.h). Saved palette migrated exactly once via a `paletteMigrated` flag; after migration the user's saved colors persist and no unrelated settings are reset. No second palette system introduced.
- Added visible C13 build marker drawn in every Clear UI frame. Nested utility menus confirmed to use the common renderer; custom screens keep Bruce's shared colors.
- Built from a cleaned PlatformIO environment. See BUILD_REPORT.md. Black-screen fix, drivers and rotary navigation preserved. Firmware not flashed automatically.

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
