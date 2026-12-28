# DmC H120 v0.35 · English & Chinese Editions · Windows x64 — Release Notes

> Open source software (GNU GPL v2.0). The packages contain the port layer, launcher, data and licenses only — **no game files, keys or user saves**. You must supply your own legally owned, decrypted game files.

- Release date: 2026-12-28
- Tag: `v0.35`
- Feedback / questions (Bilibili video comments): https://www.bilibili.com/video/BV1ugCDzDEA7/

---

## 1. Downloads

| File | Description |
| --- | --- |
| `DmC-H120-0.35-EN.zip` | **English edition**: English launcher UI; first start selects **Original**, with **Chinese HUD** and **Enhanced Chinese font** unchecked. Uses the original English game resources. |
| `DmC-H120-0.35-ZH.zip` | **Simplified Chinese edition**: Chinese launcher UI; first start selects **Simplified Chinese** with **Chinese HUD** enabled; Enhanced Chinese font follows the resolution default (on at 1440p / 4K, off at 1080p) and can be toggled. Original fan translation credited to the Mo_MoHe (墨盒) team. |
| `DmC-H120-0.35-source.zip` | Source snapshot: `launcher/`, `native/`, `port/`, licenses and the build / usage documents. |
| `RELEASE.md` | These release notes. |
| `SHA256SUMS.txt` | SHA-256 checksums for the files above. |

**How the two editions relate**

- Both editions ship the **same 0.35 runtime and launcher binaries** (`bin/sacredfire.exe`, `DmC-Launcher.exe`); they differ only in `data/edition.ini` (`en` / `zh`), `README.md` and the root folder name.
- Each edition keeps **its own launcher language preference**. A fresh extract has no saved preferences: EN opens in **Original**, ZH opens in **Simplified Chinese**.
- Language options in the launcher: **Original** and **Simplified Chinese**. In EN mode the two Chinese-only options are disabled and forced off; Chinese options only unlock when **Simplified Chinese** is selected.
- Both packages require your own game files.

### Optional compatibility attachment (development only)

| File | Description |
| --- | --- |
| `sacredfire-menu-compat.exe` | **Development-only runtime for unrecognized guest ABIs** — not part of the EN / ZH release packages and not an official standalone updater. See `README-menu-compat.txt`. |
| `README-menu-compat.txt` | Scope, usage and verification notes for the compatibility runtime. |

- **What it does**: searches the guest executable segment for unique, strictly validated FName and `PreExit` signatures and all three original call targets; restores only independently verified native menu hooks and matching GFX exports. Unverified input / gameplay changes stay disabled and no blind offsets are used. If signatures differ or are non-unique, it fails closed (the debug overlay remains available via the configured shortcut, default **Insert**; use normal window close if exit cannot be verified).
- **How to use**: only as a replacement for `bin/sacredfire.exe` inside an existing extracted 0.35 folder, after backing up the original executable. Leave `DMC_MENU_COMPAT_ONLY=1` unset for normal play — that variable intentionally forces the same menu-only path on known fixtures for comparison testing.
- **Not verified**: US runtime, menu button click / exit action, guest `4EF5D1E4...`, Linux / Wine, and the complete release configuration. Guest FPS limiter and other version-specific gameplay functionality are not newly adapted. **Do not distribute this executable as an official standalone updater.**

---

## 2. What's New in v0.35 (since v0.34)

### 2.1 Debug Menu

A new in-game debug menu is available in **both editions**, with English and Simplified Chinese UI:

- **Three entry points**: above **Quit** in either campaign's main menu; between **Move List** and **Options** on the in-mission pause screen (returning from the debug menu keeps the mission paused and preserves the selected row); and **Insert** during play without pausing the game.
- **Navigation**: switch tabs with **Q / E**, **L1 / R1**, or a mouse click; move with the arrow keys, D-pad, or left stick; **Enter / ×** selects, **Esc / ○** goes back. Button icons are read from the game's own resources, with text fallback when unavailable, and switch between keyboard and gamepad icons when the input device changes.
- **Display Settings**: render and window resolution, windowed / exclusive fullscreen / borderless fullscreen, frame-rate cap (**60 / 120 / 144 / 165 / 240 FPS**), frame generation, 60 Hz fullscreen sync, FSR and sharpening. Visual style applies on the next launch. Fullscreen 60 Hz sync turns frame generation off to avoid halving the real frame rate; frame generation is available after the opening logos.
- **Mouse Parameters**: both camera modes, sensitivity, inversion, turn speed, acceleration, offset and stick timing, adjustable in real time.
- **Modifiers** and **Debug Hotkeys**: gameplay switches, character-specific settings, and a rebinding page for debug hotkeys (**Delete** clears a binding, **Esc** cancels). Default gameplay hotkeys remain unbound; **F9 / F10** logging diagnostics remain reserved.
- **Character settings**: Dante — Calibur contact position fix, angel / demon gun specials, ground knife freeze duration (0.1–15.0 game seconds); Vergil — alternative ground-trick route via the dodge button.

### 2.2 Practice and Modifier Switches

Available under **Modifiers → More Modifiers**, with current state read back from the live game objects:

- **Game filter**, **One-hit kills**, **Enemy invincibility**, **HUD visibility**, **Camera shake**, **Turbo speed** (1.0–2.0, 0.1 steps, shared with the native mission-select Turbo switch), **Limit enemy attacks**, **Infinite Devil Trigger gauge**, **Bloody Palace timer pause**, and **Standalone time stop**.
- The four-times-damage option has been removed from the menu, hotkey list and command dispatch; old `quad` entries in `debug-hotkeys.ini` are discarded on load.
- Settings are saved per launcher directory (`debug-display.ini`, `debug-fg.ini`, `debug-mods.ini`, `debug-hotkeys.ini`, `mouse-settings.ini`) and survive restarts; gameplay effects follow the current in-game character / level instance.

### 2.3 High Refresh Rate, Frame Generation and Input

- Fixed repeated swap-chain recreation when synchronization settings change.
- Frame generation supports **Off / 2×** with automatic fallback under GPU or render-time pressure; the previous 4× configuration migrates to 2×.
- Gamepad icon hot-swapping and the v0.34 cutscene / animation skip fix are retained: **Backspace** or gamepad **OPTIONS** (also **Start / +** on some controllers) skips startup logos and eligible cutscenes, with a single press during fade-in held for up to 3 seconds.

### 2.4 Version, Packaging and Upgrade Notes

- Runtime and launcher version strings bumped to **0.35**; EN and ZH editions share one runtime and launcher binary set.
- READMEs updated for the debug menu, pause-screen entry, high refresh rate and migration path.
- **Upgrading**: close the game and launcher, back up the old `data/user` folder, extract 0.35 to a fresh folder and copy `data/user` to the same location. To keep settings, also copy `data/settings-chs05.json` or `data/settings-en33.json`, `data/settings.json`, `data/debug-*.ini` and `data/mouse-settings.ini` if present. Keep your game files and select the existing game folder again in the launcher. EU and US saves use separate title IDs.

---

## 3. Verification Summary (0.35 checks)

| Item | Result |
| --- | --- |
| Debug menu & pause entry | Verified on EU CUSA01022 (Chinese and original English resources) and US CUSA01013 in Dante's campaign: keyboard and virtual gamepad navigation, Q/E and L1/R1 tab switching, Enter/× select, Esc/○ and Backspace back, display / mouse / modifiers / hotkey pages, icon switching between keyboard and gamepad, and the new pause-screen entry between Move List and Options. Patch checks passed for all four native pause resources (`DevilIngameUI`, `VergilIngameUI`, `BloodyPalaceIngameUI`, `VBloodyPalaceIngameUI`). |
| High refresh rate | 1280×720 internal rendering: 60 / 120 / 144 / 165 / 240 FPS caps measured at 60.00 / 120.00 / 143.87 / 164.88 / 240.00 FPS with P95 frame intervals 16.93 / 8.75 / 7.62 / 6.56 / 4.63 ms; 240 FPS at 2.0× Turbo measured 239.84 FPS (P95 4.62 ms). Frame generation 2× and 60 Hz sync mutual exclusion verified. |
| Modifier switches | Read-back verification in EU / US Dante sessions for filter, one-hit kills, enemy invincibility, HUD, camera shake, Turbo synchronization with native mission select, limit enemy attacks, infinite Devil Trigger, Bloody Palace timer pause and standalone time stop. |
| Launchers & packages | EN and ZH `--launcher-test` pass; `--check` passes for EU CUSA01022 and US CUSA01013; all three ZIPs pass extraction, CRC, version and SHA-256 checks; runtime and launcher binaries are identical across editions; no game assets or saves included. |
| Cutscene skip | v0.34 fade-in hold, expiry and carry-over guards retained and checked on both regions. |

**Verification boundaries**: real-game testing covered Dante's campaign and training room; **Vergil's campaign, Bloody Palace and a physical gamepad have not been tested in-game**. Long-cutscene audio/video sync has not been checked frame by frame. The 240 FPS cap exceeds the test monitor's 165 Hz physical refresh, so not all 240 frames can be displayed distinctly.

**Known issues**: two cases of occasional hangs were reported during long sessions, save replacement and first launch; the root cause is still under investigation. On a US first launch, pressing Backspace to skip the opening logos can stop at the autosave notice; restarting and letting the logos play through enters the game normally. Two same-name, same-size US CUSA01013 PKGs exist locally; one exits in the importer with `0xC0000005` early. Use the copy that imports successfully, or select an existing full game folder.

---

## 4. Important Notes

1. **You must supply your own game files.** The packages contain no game files, keys or saves. Extract the whole archive to a writable folder and run `DmC-Launcher.exe`; select an existing game folder, `eboot.bin`, or a compatible PS4 PKG.
2. **EN edition** starts in **Original** with `Chinese HUD` and `Enhanced Chinese font` disabled and unchecked. If Chinese is built into the game files, the launcher restores matching original language files from a local backup when present, or explains which language the game can start with otherwise.
3. **Subtitles** are toggled in-game under **Options → Subtitles** — this applies to the Chinese edition too. `compatibility.txt` in the run log folder records the loaded language table and subtitle count.
4. **Enhanced Chinese font** (ZH edition) defaults to on at 1440p / 4K and off at 1080p; toggle it in the launcher. Standard, 1440p and 4K fonts all pass validation.
5. **Cutscene / logo skipping**: press **Backspace** or gamepad **OPTIONS** once; during a fade-in the request is held for up to 3 seconds for the current scene. Press separately for consecutive scenes. Loading screens and the autosave notice follow normal game timing.
6. **Debug menu**: open from the main menu above **Quit**, from the pause screen between **Move List** and **Options**, or with **Insert** during play. Display and mouse options apply in-game; the visual style applies on the next launch. Debug shortcuts are keyboard-only; gamepad control bindings remain in the game's native Controls page.
7. **Rebinding** of game inputs is done in-game under **Options → Controls**; mouse parameters are also in the launcher's lower-left **Keyboard / Mouse** page and take effect next launch. F5 = frame generation (Off / 2×, off by default), F6 / F7 = camera axis sensitivity, F8 = mouse capture.
8. **Saves**: previous saves live under the old version's `data/user/savedata`; copy that folder with the game closed if you want to carry them over. Back up your saves before upgrading.
9. Do not upload saves, logs, `data/out`, `data/imports` or shader caches in repacked folders; review logs for absolute local paths before sharing. Known limitations: the Chinese edition may still show a few original English boot prompts / embedded strings (e.g. the autosave notice); full-playthrough stability at the selected frame rate is not guaranteed; first compile / scene transitions may stutter; some occlusion, shadow and texture artifacts may persist; a standalone JP PKG is unverified; online services are unsupported.

---

## 5. Install & Verify

1. Extract the matching zip (`DmC-H120-0.35-EN.zip` or `DmC-H120-0.35-ZH.zip`) into a new writable folder, e.g. `D:\DmC-H120-0.35`.
2. Run `DmC-Launcher.exe`.
3. Select your game folder (containing `eboot.bin` and `DevilGame`), `eboot.bin`, or a compatible PS4 PKG; adjust options as needed (language, resolution, frame rate, visual style, FSR / sharpening, high-FPS adaptation, mouse settings).
4. Click **Play** / **启动游戏**.

Checksum example (PowerShell):

```powershell
Get-FileHash .\DmC-H120-0.35-EN.zip -Algorithm SHA256
```

The result must match `SHA256SUMS.txt`.

Archive SHA-256 values:

```text
1533bb3dbc192e20e3bd5a7dd0fc98beb99e0a0074a18f1a1129d4545c430baf  DmC-H120-0.35-EN.zip
fa30891ab9c8f9f135fc283d7d38bb5a66d13fe451895a14ae95ee586dfc3835  DmC-H120-0.35-ZH.zip
ae04569ecf9cfef4d0ba890e61538eeca46c6276ca8a687ef6211d027e4c4699  DmC-H120-0.35-source.zip
dcb6a8a7a0fb28f0f3a31da3beaba41c241f41cad483c2757791902e1122706d  sacredfire-menu-compat.exe
fddd3e5806fd87aaecd3e5731032931a3f84cb23a02e23b0d79a3bac30de0520  README-menu-compat.txt
```

---

## 6. Feedback & Questions

**For problems, bugs, compatibility issues or suggestions, please leave a comment under the Bilibili video:**

**https://www.bilibili.com/video/BV1ugCDzDEA7/**
(Video: 《【新鬼泣决定版】反编译 已在github开源发布 附使用教学》)

Please include when possible: edition used (EN / ZH), game region (CUSA01022 / CUSA01013) and version, GPU model and driver version, Windows version, launcher options (language / resolution / frame-rate cap / visual style / FSR), symptoms and reproduction steps. For visual issues attach screenshots; for logs include only relevant excerpts and **never** upload full logs (they may contain absolute local paths), game files, keys or saves.

For source, patch and build topics, GitHub Issues / PRs are welcome; for everyday gameplay issues please use the Bilibili comment section first.

---

## 7. Version History (previous releases)

### v0.34 · English & Chinese Editions — 2026-12-27 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.34))

- Fixed the cutscene / animation skip anomaly: skip requests target the local player, a single press during fade-in is held up to 3 seconds for the current eligible scene, and queued native skips are serviced once without resetting the game's timer.

### v0.33 · English & Chinese Editions — 2026-12-27 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.33))

- Two editions built from one 0.33 runtime / launcher with separate language preferences; US subtitle-table path fix (5,501 localized entries incl. 2,473 subtitles) and quit menu adapted for both EU and US boot images.
- Mouse settings page restored, separate `English` option merged into **Original** with automatic original-language recovery from local backups, and importer improvements.

### v0.3.1 · English Launcher — 2026-12-19 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1) · [notes](https://github.com/Baishantao/DmC-H120/blob/main/RELEASE-v0.3.1.md))

- English launcher UI; Simplified Chinese (CHS 10, Mo_MoHe team) as an option; texture validation table expanded to 39,883 records with T1–T4 validation / restore; S1 lighting & shadow fixes; F10 frame-problem capture and F9 performance markers; "Version & DLC" manager; broader package / region handling.

### v0.2.9 · Full-Screen Sizing Build — 2026-12-17 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9) · [notes](https://github.com/Baishantao/DmC-H120/blob/main/RELEASE-v0.2.9.md))

- US PKG resource support and improved patch handling; mouse & keyboard fixes; independent `data\controls.ini` and external rebinding; 16:9 / 16:10 / 21:9 sizing, FSR and sharpening; high-FPS adaptation lifting the built-in 70 FPS cap.

### v0.2.2 · First Public Release — 2026-12-13 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.2))

- PS4 DmC: Definitive Edition (CUSA01022) on Windows at 1080p / 1440p / 4K with 60 or 120 FPS caps, three visual styles, dual-thread pipeline compilation with per-resolution cache, save isolation and F9 performance markers.

---

## 8. License & Credits

- License: **GNU GPL v2.0**, see `LICENSE` and `THIRD-PARTY.txt`; derivative distributions must also be open source under GPL-2.0 with source provided.
- Based on shadPS4, quinaaa/DmC-PC, bbport, SacredFire and related projects; PKG import uses SeregonWar/ShadPKG (MIT); FSR bridge from FSR-Vulkan.
- Simplified Chinese localization by the **Mo_MoHe (墨盒) team**; this project only integrates and adapts it with attribution preserved.
- This is an unofficial, non-commercial fan technical experiment, not affiliated with or endorsed by Capcom, Ninja Theory, or Sony Interactive Entertainment.
