# DmC H120 v0.3.1 · English Launcher · Windows x64 — Release Notes

> Open source software (GNU GPL v2.0). The release packages contain the port layer, launcher, Simplified Chinese localization data (original fan translation by the Mo_MoHe team) and texture validation data. **No game files, keys or user saves are included.** You must supply your own legally owned, decrypted PS4 game files.

- Release date: 2026-12-19
- Tag: `v0.3.1`
- Feedback / questions (Bilibili video comments): https://www.bilibili.com/video/BV1ugCDzDEA7/

---

## 1. Downloads

Two variants are provided. **Game content, Chinese localization, texture validation and lighting changes are identical**; the only difference is whether the launcher includes the "Version & DLC" manager page.

**Launcher interface:** the launcher UI (main window, key settings, dialogs and messages) is in **English**. On a fresh install it starts with **Game Language = Original**, and the **Chinese Battle HUD** / **Original Glyph Enhancement** checkboxes are **disabled and unchecked** — they only become clickable after switching to `Simplified Chinese`, and even then remain unchecked until you tick them yourself (nothing is auto-ticked).

| File | Description |
| --- | --- |
| `DmC-H120-v0.3.1-CHS10-DLC.zip` | **Full edition (recommended)**: includes the "Version & DLC" manager page to import the base game separately and add matching update patches / DLC |
| `DmC-H120-v0.3.1-CHS10-Default.zip` | **Standard edition**: no "Version & DLC" page; you can still multi-select base + patches + DLC in "Select PKG" and they are applied automatically at launch |
| `DmC-H120-v0.3.1-CHS10-DLC-source.zip` / `...-Default-source.zip` | Source snapshot for each variant (v0.2.9 source baseline + patches + launcher changes; the v0.2.9 baseline is also in the v0.2.9 release package as `DmC-H120-v0.2.9-source.zip`) |
| `RELEASE.md` | These release notes |
| `SHA256SUMS.txt` | SHA-256 checksums for the files above |

Each zip extracts to its own root folder (`DmC-H120-v0.3.1-CHS10-DLC` / `...-Default`) containing `README.txt` (Chinese manual), `KBM.txt`, patch files and source archives.

---

## 2. What's New in v0.3.1 (since v0.2.9)

### 2.1 Simplified Chinese (CHS 10 · original fan translation by Mo_MoHe team)

- **English launcher UI**: all launcher pages, key-binding editor, dialogs and status messages are in English; the header shows `v0.3.1 CHS 10`.
- New **Game Language** selector in the launcher: `Original` / `Simplified Chinese`. While `Original` is selected, **Chinese Battle HUD** and **Original Glyph Enhancement** are greyed out and forced off; switching to `Simplified Chinese` only unlocks them — both stay unchecked and are never ticked automatically, so players who don't want the Chinese extras never get them.
- Original translation glyph shapes and sizes are preserved; **Original Glyph Enhancement** is a purely optional extra (useful at 2K / 4K) and stays off unless the player ticks it.
- Terminology unified: Vergil's moves are consistently **Angel Pull / Demon Drag**, and the mode is named **Must Style Mode**; previous environmental-kill and Bloody Palace translation additions are retained.
- Counter-attack prompts from 17 enemy resource packages (33 entries) intentionally stay in the original language.
- Chinese resources are loaded through a temporary directory using hard links: a **writable NTFS game folder** is required. Do not edit the temporary directory; the launcher cleans it up on exit.
- If the game hangs on loading: first disable "Chinese Battle HUD" and retest, then switch back to "Original" if needed.
- Original translation by the **Mo_MoHe team**; this package only integrates and adapts it, keeping attribution.

### 2.2 Texture Reading & Validation (T1 / T2 / T3 / T4 patches)

- The texture validation table `data/texture-table.txt` now holds **39,883 records** for different load sizes (up from 6,928), about 6.5 MB.
- **T1**: BC-compressed textures are re-uploaded from an isolated staging snapshot, avoiding wrong textures from reused upload arenas or shared-page writes; recently used textures are checked for changes and marked for refresh when needed.
- **T2**: detects and repairs corrupted "switch flare" texture uploads, restoring from the original unmodified data when possible and leaving data untouched otherwise.
- **T3**: validates mip levels on first upload and reuse against the texture table; on mismatch it restores from the original `.tfc` / `.xxx` on disk. Only private upload snapshots are modified; game memory is never written back.
- **T4**: serializes package reads (`.tfc` / `.xxx`) in the host cursor layer (read, seek and close share a lock and generation counter); reads go through a private scratch buffer before copying to the destination, so GPU-observed addresses are never handed directly to kernel writes. The validation index is hash-based. Together these reduce texture corruption, flickering and cross-talk.
- Cost: a small extra validation overhead on first scene entry / first texture upload, and brief hitches during failure capture.

### 2.3 Lighting & Shadows (S1 patch)

- Enables **precise occlusion queries** (`occlusionQueryPrecise`) so visibility queries for hidden / fully occluded objects are corrected (`DMC_LIGHT_QUERY`).
- Fixes the stencil clear timing in the shadow-volume pass (`DMC_SHADOW_CLEAR`), reducing shadow-overlap artifacts.
- Both are enabled by default; add `DMC_LIGHT_QUERY=0` / `DMC_SHADOW_CLEAR=0` to `data/advanced.ini` to disable them for comparison. Texture source paths (`DMC_TEXTURE_ROOT`, `DMC_FX_TFC`) are derived automatically from the selected game folder by the launcher.

### 2.4 Frame Problem Capture (F10) & Diagnostics

- **Press and release F10** to record a visual issue (leave about 2 seconds between presses); before/after frames and draw records are written to the current run's log folder (`data/logs/<run>/`).
- For the first 3 valid captures of a run, when free disk space is above 1 GiB, before/after frames plus draw records are requested.
- The first 32 valid captures also try to write `assets_N.csv` and `stream_N.csv` (texture and read tracing); capture may cause brief stutters.
- F9 still marks stutters in the performance log; F5–F10 are reserved keys and cannot be bound to game actions.

### 2.5 Version & DLC Manager (DLC edition only)

- After selecting a base game, open **Version & DLC** to import the selected base game separately, or add matching update patches and DLC **without launching the game immediately**.
- Adding content updates the current game folder; overwritten files are backed up per batch to `data/backups`. Keep your original packages; files already written are not rolled back automatically on failure.
- The current version is read from `APP_VER`; install history only records what this launcher applied; the DLC list shows registered info by base title ID and does not imply in-game verification or entitlement.
- If a 1.00 base fails to launch, try installing a matching update patch; there is no guarantee that every repack will work.

### 2.6 Package & Region Handling

- Select a full game folder, `eboot.bin`, or a valid PS4 PKG; renamed packages can be picked via "All Files". The base game is identified by file structure; select multiple games separately.
- The base game supports arbitrary outer folder names, `Image0 / Sc0` layouts and unknown title IDs; patches and DLC need a matching ID. Back up an existing game folder before applying patches to it.
- When no standard `TITLE_ID` is present, an isolated save folder `data/user/custom-…` is used, tied to the folder path; back it up before moving the game.
- Language tables prefer `INT`, then `RUS`, etc.; only matching text is replaced. On font mismatch or missing localized text the game falls back to original; mismatched battle resources are kept individually.
- `compatibility.txt` in the current run's log folder reports the actual choices. Recognition still requires runnable code, modules and complete resources; packages with modified executables or resource formats need separate validation.

### 2.7 Input Default Changes

- New defaults: `+` (Options / Start) sends OPTIONS; pressing the left half of the touchpad sends SHARE; physical `−` and the right half of the touchpad are unbound.
- The **Simulate Touchpad** option remains at the top of the gamepad settings page and is enabled by default for "only without a touchpad"; manual button bindings take priority. To simulate both sides, first clear the `−` / `+` bindings.
- **Gun Special, Devil Trigger and Blink have no default keyboard or gamepad shortcut** (the game's own combinations still work manually: ×+□, L3+R3, R2+L1).
- Enter sends OPTIONS; M and Backspace click the left / right side of the touchpad.
- **Extract the new version into a fresh folder**; do not overwrite old saves or reuse an old `controls.ini`. Restoring defaults resets all inputs and takes effect after saving (full key list in `KBM.txt`).

### 2.8 Inherited from v0.2.9

- 1920×1080 / 2560×1440 / 3840×2160 with 60 / 120 FPS caps; 16:9 / 16:10 / 21:9 aspect in both fullscreen and windowed modes.
- Three visual styles (Original / Balanced / Clear), FSR (Off / Quality / Balanced / Performance) and Sharpening (Off / Weak / Standard / Strong).
- High-FPS adaptation (lifts the game's built-in 70 FPS cap), external key rebinding with independent save and duplicate detection, mouse camera movement / recentering fixes, multi-select PKG import (base + patches + DLC), and more.

---

## 3. Important Notes

1. **Extract into a new writable folder.** Do not overwrite an older install, old saves or an old `controls.ini`, and do not replace the new `data/texture-table.txt` with an older validation table.
2. **Simplified Chinese requires a writable NTFS game folder (hard links supported)** containing `eboot.bin` and `DevilGame`. Do not extract into the game folder and do not run from inside the archive. If loading hangs, disable "Chinese Battle HUD" and retest, then switch to "Original" if needed.
3. These packages **do not include game files, keys or user saves**. Supply your own decrypted full game, or import your PKG; the first import unpacks the whole game and needs free space comparable to the PKG. Keep your original packages.
4. Saves live under each version's `data\user`. `data\out`, `data\imports`, `data\logs`, `data\gpu-*`, `data\chs-gpu-*`, `data\backups`, `data\dlc` etc. are generated locally — **do not re-pack or upload a used folder**.
5. F10 captures and logs stay on your machine and may contain absolute local paths or screenshots; review them before sharing.
6. Known limitations: full-playthrough stability at the selected frame rate is not verified; first compile / scene transitions may stutter; some occlusion, shadow-overlap and texture artifacts may still occur; DLC requiring separate container mounting may not load; in Chinese mode the 33 counter-attack prompts from 17 enemy resource packages stay in the original language; online services are unsupported.

---

## 4. Install & Verify

1. Extract the matching zip into a **new writable folder** (e.g. `D:\DmC-H120-v0.3.1`) and open the extracted `DmC-H120-v0.3.1-CHS10-...` folder.
2. Run `DmC-Launcher.exe`.
3. Select the full game folder containing `eboot.bin` and `DevilGame` (or use "Select PKG" to import a base PKG, with patches / DLC multi-selected; the DLC edition can also import or add them from "Version & DLC").
4. Choose Game Language (Original / Simplified Chinese; the Chinese Battle HUD / Original Glyph Enhancement boxes unlock only after choosing Simplified Chinese and stay unchecked until you tick them), render size, frame-rate cap, visual style, FSR / sharpening, high-FPS adaptation, etc., then click "Launch Game".
5. Full instructions are in `README.txt` and `KBM.txt` inside the package (these two files are the original build documents in Chinese; the launcher itself and its defaults follow these English release notes).

Checksum example (PowerShell):

```powershell
Get-FileHash .\DmC-H120-v0.3.1-CHS10-DLC.zip -Algorithm SHA256
```

The result must match `SHA256SUMS.txt`.

---

## 5. Feedback & Questions

**For problems, bugs, compatibility issues or suggestions, please leave a comment under the Bilibili video:**

**https://www.bilibili.com/video/BV1ugCDzDEA7/**
(Video: 《【新鬼泣决定版】反编译 已在github开源发布 附使用教学》)

Please include when possible:
- Variant used (DLC / Default) and localization options (Simplified Chinese / Chinese Battle HUD / Original Glyph Enhancement);
- GPU model and driver version, Windows version;
- Render size / frame-rate cap / visual style / FSR / windowed mode;
- Symptoms, reproduction steps and screenshots (for visual issues, include the capture number from `data\logs\<run>\` recorded with F10);
- If attaching logs, include only relevant excerpts; **do not upload full logs (they may contain absolute local paths), game files, keys or saves**.

For source, patch and build issues, GitHub Issues / PRs are welcome; for everyday gameplay issues, please use the Bilibili comment section first.

---

## 6. Version History (previous releases)

### v0.2.9 · Windows x64 (Full-screen sizing build) — 2026-12-17

Full notes: [RELEASE-v0.2.9.md](https://github.com/Baishantao/DmC-H120/blob/main/RELEASE-v0.2.9.md) · [Release page](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9)

- **US PKG resource support**: base game PKG import supports both EU (CUSA01022) and US (CUSA01013); patches / DLC are validated against the same region and title ID.
- **Improved package handling**: patches applied in ascending `APP_VER` order; older patches are skipped with a reason instead of silently downgrading; previously applied DLC is re-applied after a patch; each package is applied once by file fingerprint; missing `param.sfo` info is recovered after extraction.
- **Mouse & keyboard fixes**: fixed camera look movement and camera recentering with the mouse; F6 cycles camera speed (accelerated / fastest / original), F7 switches camera algorithm, F8 releases / captures the mouse; adjustable minimum stick force (default 64/128) and offset trim.
- **Combat improvements**: switch weapons while holding the attack button; use the gun special (charge shot) while charging (Gun Special ×+□, Devil L3+R3, Blink R2+L1; priority 0/1/2 selectable).
- **Independent key saves**: bindings are saved to `data\controls.ini` and no longer overwritten by the launcher; legacy `keyboard.ini` / `mouse.ini` migrate automatically; rename `controls.ini` while the game is closed to return to the old config.
- **Duplicate-bind detection**: duplicate keyboard / mouse bindings are reported with the occupied slot; F5–F9 were reserved.
- **External key rebinding**: "Key Settings" at the bottom of the launcher edits keyboard, mouse (left / middle / right, side buttons 1/2, wheel up/down) and gamepad bindings; up to 3 inputs per cell, right-click to clear, empty gamepad bindings auto-release the original slot.
- **Gamepad `+` / `−` rebinding**: physical `+` (Options / Start) and `−` (Share / Select / Back) accept a primary and two alternate inputs; gamepads without a touchpad can press `+` and `−` together to simulate the right side of the touchpad; one-click setup for `+` Gun Special / `−` Devil on the gamepad page.
- **Screen aspect ratios**: 16:9, 16:10 and 21:9 for both fullscreen and windowed modes, following the render tier by default; window size independent of render resolution; fullscreen prefers a compatible display mode, otherwise centers within the desktop resolution at the chosen aspect while keeping the original game aspect.
- **FSR & sharpening**: FSR Off / Quality / Balanced / Performance, Sharpening Off / Weak / Standard / Strong (0 / 0.15 / 0.30 / 0.60); written to `data\bbport.ini` and logged to `data\logs\<run>\display-settings.txt`; sharpening is greyed out when FSR is Off.
- **High-FPS adaptation**: lifts the game's built-in 70 FPS cap (heavy scenes such as Chapter 4 are no longer clamped near 67 FPS), fixing some scene-change frame drops; enabled by default at 120 FPS, automatically disabled and greyed out at 60 FPS.
- Also included: three visual styles (Original / Balanced / Clear), FSR 3.1 temporal upscaling presets, PKG import with base + patches + DLC, per-resolution shader cache, on-screen frame rate / frame time, F9 performance markers (`timeline.csv`), advanced options via `data\advanced.ini`, and removal of the Readback / Dump linear frames toggles (fixed to default / off).

### v0.2.2 · Windows x64 (Open Source Test Build) — 2026-12-13

- First public test build: PS4 DmC: Definitive Edition (CUSA01022) running on Windows at 1080p / 1440p / 4K with 60 or 120 FPS caps.
- Three visual styles: `Original` (keeps original post-processing blend), `Balanced` (halves the softening layer contribution; raises the related auxiliary target to 2560×1440 at 4K), `Clear` (skips the blend while keeping anti-aliasing and bloom).
- Dual-thread asynchronous pipeline compilation with per-resolution cache, reducing first-entry stutters.
- Diagnostics: smoothed frame rate / frame time in the top-right corner; optional F9 performance marker writing `timeline.csv` under `data/logs/`.
- Launcher remembers the last configuration (first launch defaults to 2560×1440 / 120 FPS).
- Save isolation (all modes share `data/user/savedata`; render caches are stored per resolution).
- In-game graphics settings menu disabled (Insert / gamepad thumbsticks no longer open it) to avoid conflicting with the port layer's configuration.

---

## 7. License & Credits

- License: **GNU GPL v2.0**, see `LICENSE` and `THIRD-PARTY.txt`; derivative distributions must also be open source under GPL-2.0 with source provided.
- Based on shadPS4, quinaaa/DmC-PC, bbport, SacredFire and related projects; PKG import uses SeregonWar/ShadPKG (MIT).
- Simplified Chinese localization by the **Mo_MoHe (墨盒) team**; this project only integrates and adapts it with attribution preserved.
- This is an unofficial, non-commercial fan technical experiment, not affiliated with or endorsed by Capcom, Ninja Theory, or Sony Interactive Entertainment.
