# DmC H120 v0.33 · English & Chinese Editions · Windows x64 — Release Notes

> Open source software (GNU GPL v2.0). The packages contain the port layer, launcher, data and licenses only — **no game files, keys or user saves**. You must supply your own legally owned, decrypted game files.

- Release date: 2026-12-27
- Tag: `v0.33`
- Feedback / questions (Bilibili video comments): https://www.bilibili.com/video/BV1ugCDzDEA7/

---

## 1. Downloads

| File | Description |
| --- | --- |
| `DmC-H120-0.33-EN.zip` | **English edition**: English launcher UI; first start selects **English**, with **Chinese HUD** and **Enhanced Chinese font** unchecked. Uses the original English game resources. |
| `DmC-H120-0.33-ZH.zip` | **Simplified Chinese edition**: Chinese launcher UI; first start selects **Chinese** with **Chinese HUD** enabled; Enhanced Chinese font follows the resolution default (on at 1440p / 4K, off at 1080p) and can be toggled. Original fan translation credited to the Mo_MoHe (墨盒) team. |
| `DmC-H120-0.33-source.zip` | Source snapshot: `launcher/`, `native/`, `port/`, licenses and the 0.32 handoff / usage documents. |
| `RELEASE.md` | These release notes. |
| `SHA256SUMS.txt` | SHA-256 checksums for the files above. |

**How the two editions relate**

- Both editions ship the **same 0.33 runtime and launcher binaries** (`bin/sacredfire.exe`, `DmC-Launcher.exe`); they differ only in `data/edition.ini` (`en` / `zh`), `README.md` and the root folder name.
- Each edition keeps **its own launcher language preference**. A fresh extract has no saved preferences: EN opens in English, ZH opens in Simplified Chinese.
- Language options in the launcher: `Original` / `English` / `Chinese`. In EN mode the two Chinese-only options are disabled and forced off; Chinese options only unlock when `Chinese` is selected.
- Both packages require your own game files.

---

## 2. What's New in v0.33 (since v0.3.1)

### 2.1 Two editions built from one 0.33 runtime / launcher

- New **English edition** and **Simplified Chinese edition** packages share the same 0.33 game runtime and launcher, with separate launcher language preferences (see section 1).
- **EN edition** starts with English selected and both Chinese extras off, keeping the original English game resources. If the selected game folder already has its English menu text rewritten to Chinese, English mode prompts you to use a copy with the original English text.
- **ZH edition** starts with Chinese selected and Chinese HUD on; Enhanced Chinese font follows resolution and remains switchable in the launcher.

### 2.2 US subtitle table path fix & localization (0.33)

- **Fixed the US subtitle-table path difference**: the US package stores `Audio.int` under `DevilGame` while the EU package uses `Engine`. The old localization matched only 3,028 non-subtitle strings on the US layout; 0.33 matches **both subtitle-table paths** and recognizes **5,501 localized entries, including 2,473 subtitle lines**.
- Standard, 1440p and 4K fonts all pass validation. Localization now picks language tables from the actual resources and also supports already-localized fonts with the same layout.
- The run log (`compatibility.txt`) records the actual language table loaded, the number of subtitle entries and compatibility status.
- Verified on US CUSA01013 01.00: full base game imported from the available PKG; the old test save had subtitles switched off — after enabling subtitles in-game, Chinese subtitles appear in Mission 4 "Under Watch". EU CUSA01022: original/Chinese language tables, menu glyphs and level dialogue checked; temporary localization directory is cleaned up on exit and source files stay untouched.
- Other language resources (DE, NL, ES, FR, IT, PL, PT, PT-BR, RU language tables and fallbacks) were checked offline; a standalone JP PKG was not tested on real hardware.
- Note: the Chinese edition may still show some original English boot prompts or embedded text, such as the autosave notice at startup.

### 2.3 Quit option in both character campaigns (0.32 → 0.33)

- Enabled the game's original **Quit** option and confirm page on both Dante's and Vergil's main menus.
- Keeps the game's save-busy check; after the engine finishes exit preparation, the close request is handed to the SDL window handler. Quit code only runs at startup and shutdown.
- Both verified boot images (Dante / Vergil quit menus) pass the backend resource checks; 0.33 adds the runtime adaptation for the US quit flow so the same quit menu works on the verified EU and US boot images.

### 2.4 Rebinding moved to the game's native Controls page (0.32)

- Keyboard, mouse-button and gamepad rebinding now lives in the game's own **Options → Controls** page. Clearing a binding and native restore-defaults are supported; an unused OPTIONS binding returns to Pause once cleared.
- **SHARE and OPTIONS use matching round minus / plus icons** (same 24×24 size and stroke, drawn by one 32×32 bitmap generator; the Vergil DLC main menu's gamepad page uses the same icons).
- Pressing the current binding again clears it; keyboard **Delete** also clears. Leaving to the main menu saves gamepad settings.
- Fixed the default combo for special melee triggered by normal melee and shooting, and fixed Vergil's directional up-dodge triggered by the second dodge key (event button rewritten to Dodge 2 while keeping the game's native direction and combo-window timing).
- Improved wheel first-notch, rapid same-direction scrolling and held movement after rebinding: the first wheel notch fires on the next game input update; same-direction grouping uses a 100 ms default, reverse direction is not delayed; repeated movement reads the current four directional bindings and uses native press / repeat / release events.

### 2.5 Skip logos and cutscenes with Backspace / gamepad OPTIONS (0.32)

- **Backspace before the title screen** skips the remaining Capcom, Ninja Theory, QLOC and Unreal Engine logos through Bink's native playback flow; the autosave notice still appears.
- **Gamepad OPTIONS and keyboard Backspace** request skips through the game's native cutscene-skip logic. During loading the request can be registered and retried once the game is ready; street dialogues marked skippable are supported via a temporary local controller association so the native skip function can finish. Tested with virtual gamepad Start, a physical NS Pro `+` button and keyboard Backspace.
- Hotkeys kept: **F5** frame generation (Off / 2X / 4X), **F6 / F7** horizontal / vertical camera sensitivity, **F8** mouse capture toggle.

### 2.6 Frame generation & FSR 3.1.6 Vulkan fixes (0.32)

- The FSR 3.1.6 Vulkan bridge now marks and reclaims shader descriptors and constant buffers per frame. Previously, on an RTX 5060 Laptop at 1080p the 4X title scene exited at about the 735th real frame under VRAM pressure; after the fix the final build ran the menu for about 4 minutes, then fell back at level loading under the frame-time limit, and in another test resumed 4X after a cutscene without black screen or VRAM fallback.
- Offscreen GPU tests verified the 2X and 4X generated images. F5 cycles Off / 2X / 4X (off by default on every launch); frame generation pauses during Bink cutscenes and resumes afterwards; it falls back to native frames on VRAM shortage or sustained frame-time misses, and logs distinguish cutscene switches from VRAM fallbacks.

### 2.7 Mouse settings page restored (0.33)

- The launcher's lower-left **Keyboard / Mouse** button opens the mouse settings page: sensitivity, Y-axis invert, camera mode, camera speed and more. Saved settings apply on the next game launch; reading, editing and saving old configs was verified, and the game log picks up the new sensitivity and speed tier.
- Keyboard / gamepad combo editing is intentionally **not** added to the launcher; the in-game native Controls page is responsible for rebinding.
- (The page is available from both editions; in EN edition its UI is English.)

### 2.8 Importer improvements (0.32)

- Patch vs DLC classification now uses the package's explicit `CATEGORY` (e.g. the CUSA01022 01.03 update is recognized as a patch). Importing a patch before the base game is supported (applied once the base arrives); stale error-cache handling and plaintext SFO recovery are covered with synthetic data.
- If the extraction component exits abnormally, the launcher shows the Windows hexadecimal status, and temporary files are not registered as imported.
- An upstream v2.1.0 fix backport was compiled and tested, but the original EU 01.03 package was not available to confirm its extraction crash is fixed, so the release keeps the original extraction component.

---

## 3. Verification Summary (0.33 checks)

| Item | Result |
| --- | --- |
| US CUSA01013 01.00 | Full base game imported from the available PKG. Localization now matches both subtitle-table paths: 5,501 localized entries (incl. 2,473 subtitles) vs. 3,028 non-subtitle strings before. Standard / 1440p / 4K fonts pass validation; Chinese subtitles confirmed in Mission 4 after enabling the in-game Subtitles option. |
| EU CUSA01022 | Original and Chinese language tables, menu glyphs and level dialogue checked; Chinese subtitles appear in levels; temporary localization folder cleaned on exit and source files unchanged. |
| Other languages | Offline checks of DE / NL / ES / FR / IT / PL / PT / PT-BR / RU language tables and fallbacks; standalone JP PKG not tested on hardware. |
| English controls & options | Opened `Options → Controls` on both EU and US builds; verified keyboard/mouse page, gamepad page, action names and English rebind prompts; rebound Jump and restored; toggled `Subtitles`; native options such as music, SFX, vibration and camera invert display in English. |
| Mouse settings | Both launchers open the mouse page from the lower-left; old config read / edit / save verified; game log reads the new sensitivity and speed tier. |
| Quit, input, frame generation | Dante menu quit confirmed on EU and US; both boot images pass Dante/Vergil quit-menu resource checks and backend input/cutscene checks; FSR 2X and 4X offscreen tests passed. |
| Launchers & packages | Both ZIPs pass integrity checks; launchers were self-checked from extracted folders for the 0.33 version, initial language options and mouse page. |

Known local quirk: two same-name, same-size US CUSA01013 PKGs exist locally; one exits in the importer with `0xC0000005` early. Use the copy that imports successfully, or select an existing full game folder.

---

## 4. Important Notes

1. **You must supply your own game files.** The packages contain no game files, keys or saves. Extract the whole archive to a writable folder and run `DmC-Launcher.exe`; select an existing game folder, `eboot.bin`, or a compatible PS4 PKG.
2. **EN edition** starts in English with `Chinese HUD` and `Enhanced Chinese font` disabled and unchecked. Use game files with the original English language table; if the English table has been rewritten to Chinese, use the original English files for English mode.
3. **Subtitles** are toggled in-game under **Options → Subtitles** — this applies to the Chinese edition too. `compatibility.txt` in the run log folder records the loaded language table and subtitle count.
4. **Enhanced Chinese font** (ZH edition) defaults to on at 1440p / 4K and off at 1080p; toggle it in the launcher. Standard, 1440p and 4K fonts all pass validation.
5. **Rebinding** is done in-game under **Options → Controls**; mouse parameters are in the launcher's lower-left **Keyboard / Mouse** page and take effect next launch. F5 = frame generation (Off / 2X / 4X, off by default), F6 / F7 = camera axis sensitivity, F8 = mouse capture, Backspace = skip logos / cutscenes.
6. **Saves**: previous saves live under the old version's `data/user/savedata`; copy that folder with the game closed if you want to carry them over.
7. Do not upload saves, logs, `data/out`, `data/imports` or shader caches in repacked folders; review logs for absolute local paths before sharing.
8. Known limitations: the Chinese edition may still show a few original English boot prompts / embedded strings (e.g. the autosave notice); full-playthrough stability at the selected frame rate is not guaranteed; first compile / scene transitions may stutter; some occlusion, shadow and texture artifacts may persist; a standalone JP PKG is unverified; online services are unsupported.

---

## 5. Install & Verify

1. Extract the matching zip (`DmC-H120-0.33-EN.zip` or `DmC-H120-0.33-ZH.zip`) into a new writable folder, e.g. `D:\DmC-H120-0.33`.
2. Run `DmC-Launcher.exe`.
3. Select your game folder (containing `eboot.bin` and `DevilGame`), `eboot.bin`, or a compatible PS4 PKG; adjust options as needed (language, resolution, frame rate, visual style, FSR / sharpening, high-FPS adaptation, mouse settings).
4. Click **Play** / **启动游戏**.

Checksum example (PowerShell):

```powershell
Get-FileHash .\DmC-H120-0.33-EN.zip -Algorithm SHA256
```

The result must match `SHA256SUMS.txt`.

Archive SHA-256 values:

```text
884b03246aa45dfc506e4a7e076250e4d90a8063af4e8537adb1a261e21d2767  DmC-H120-0.33-ZH.zip
078ff85f08a64f79688e155544565d30eb70a27eff8d51049fdecfebc4343e35  DmC-H120-0.33-EN.zip
5d03a6c7ee50b8613c5952f17a78d382a1c0e919d04634ca11e998066d419853  DmC-H120-0.33-source.zip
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

### v0.3.1 · English Launcher — 2026-12-19 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1) · [notes](https://github.com/Baishantao/DmC-H120/blob/main/RELEASE-v0.3.1.md))

- English launcher UI; fresh install defaults to Original language with Chinese Battle HUD / Original Glyph Enhancement disabled, unchecked and never auto-ticked (they unlock only after switching to Simplified Chinese, and still start unchecked).
- Simplified Chinese (CHS 10, original fan translation by the Mo_MoHe team) as an option, loaded via hard-linked temporary folder (needs a writable NTFS game folder).
- Texture validation table expanded to 39,883 records; T1–T4 texture validation / restore, serialized package reads and private staging snapshots to reduce texture corruption / flicker / mixing.
- S1 lighting & shadow fixes: precise occlusion queries and shadow-volume stencil clear timing (toggleable via `DMC_LIGHT_QUERY=0` / `DMC_SHADOW_CLEAR=0` in `data/advanced.ini`).
- F10 frame-problem capture (before/after frames, draw records, `assets_N.csv` / `stream_N.csv` on early captures); F9 performance markers.
- "Version & DLC" manager (DLC edition): import a base game separately or add matching patches / DLC with backups to `data/backups`.
- Broader package / region handling (arbitrary outer folder names, Image0/Sc0, unknown IDs, isolated `custom-…` saves, `compatibility.txt`) and revised input defaults (+ = OPTIONS, left touchpad = SHARE, Gun Special / Devil / Blink shortcuts empty).

### v0.2.9 · Full-Screen Sizing Build — 2026-12-17 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9) · [notes](https://github.com/Baishantao/DmC-H120/blob/main/RELEASE-v0.2.9.md))

- US PKG resource support (EU CUSA01022 / US CUSA01013) and improved patch handling: patches applied in ascending `APP_VER` order, no silent downgrade, DLC re-applied after a patch.
- Mouse & keyboard fixes: camera look and recentering repaired; F6 camera speed, F7 camera algorithm, F8 mouse release / capture; minimum stick force and offset trim.
- Combat: switch weapons while holding attack; use the gun special while charging (Gun Special ×+□, Devil L3+R3, Blink R2+L1).
- Independent key saves to `data\controls.ini` (no longer overwritten), duplicate-bind detection, and external key rebinding (keyboard, mouse buttons / wheel, gamepad; 3 inputs per cell; gamepad `+` / `−` mapping).
- Screen aspect ratios 16:9 / 16:10 / 21:9 for fullscreen and windowed modes; FSR (Off / Quality / Balanced / Performance) and Sharpening (Off / Weak / Standard / Strong).
- High-FPS adaptation lifting the built-in 70 FPS cap (on by default at 120 FPS); plus everything from the 0.2.8/0.2.7 stable line (three visual styles, PKG import with base + patches + DLC, per-resolution caches, F9 performance markers, `data\advanced.ini`).

### v0.2.2 · First Public Test Build — 2026-12-13 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.2))

- PS4 DmC: Definitive Edition (CUSA01022) running on Windows at 1080p / 1440p / 4K with 60 or 120 FPS caps.
- Three visual styles: Original (keeps the original post-processing blend), Balanced (halves softening-layer contribution; 2560×1440 auxiliary target at 4K), Clear (skips the blend, keeps anti-aliasing and bloom).
- Dual-thread asynchronous pipeline compilation with per-resolution cache; smoothed frame rate / frame time overlay; F9 performance marker writing `timeline.csv` under `data/logs/`.
- Launcher remembers the last configuration (first launch defaults to 2560×1440 / 120 FPS); save isolation and per-resolution render caches; in-game graphics menu disabled.

---

## 8. License & Credits

- License: **GNU GPL v2.0**, see `LICENSE` and `THIRD-PARTY.txt`; derivative distributions must also be open source under GPL-2.0 with source provided.
- Based on shadPS4, quinaaa/DmC-PC, bbport, SacredFire and related projects; PKG import uses SeregonWar/ShadPKG (MIT); FSR bridge from FSR-Vulkan.
- Simplified Chinese localization by the **Mo_MoHe (墨盒) team**; this project only integrates and adapts it with attribution preserved.
- This is an unofficial, non-commercial fan technical experiment, not affiliated with or endorsed by Capcom, Ninja Theory, or Sony Interactive Entertainment.
