# DmC H120 — DmC: Devil May Cry Definitive Edition · High-FPS PC Port (English Launcher)

[![License: GPL-2.0](https://img.shields.io/badge/License-GPL%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey.svg)](#)
[![Status](https://img.shields.io/badge/status-experimental-orange.svg)](#)
[![Latest Release](https://img.shields.io/badge/release-v0.3.1-blue.svg)](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1)

**This project is open source software released under the GNU General Public License v2.0. Full source is public — review, fork and patches are welcome.**

Based on the Vulkan graphics stack of [shadPS4](https://github.com/shadps4-emu/shadPS4), this project turns the PS4 version of
DmC: Definitive Edition (EU CUSA01022 / US CUSA01013) into a native Windows port running at 1080p / 1440p / 4K with
60 or 120 FPS caps, with built-in **Simplified Chinese (original fan translation by the Mo_MoHe team)** adaptation.
The launcher selects a PKG or game folder and manages language / battle HUD, resolution / frame rate / visual style / FSR,
Version & DLC, key bindings and save paths.

**This project does not include game files, keys or user saves.** You must supply your own legally owned, decrypted
CUSA01022 (EU) or CUSA01013 (US) PKG / game folder to run it.

---

## Latest Release — v0.3.1 · English Launcher (2026-12-19)

**Download**: [GitHub Releases · v0.3.1](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1)
(full notes: [RELEASE-v0.3.1.md](RELEASE-v0.3.1.md))

| Asset | Description |
| --- | --- |
| `DmC-H120-v0.3.1-CHS10-DLC.zip` | **Full edition (recommended)**: Windows x64 portable package with the "Version & DLC" manager page |
| `DmC-H120-v0.3.1-CHS10-Default.zip` | **Standard edition**: identical except it has no "Version & DLC" page |
| `DmC-H120-v0.3.1-CHS10-DLC-source.zip` / `...-Default-source.zip` | v0.3.1 source snapshot per variant (GPL-2.0; v0.2.9 source + patches) |
| `RELEASE.md` / `SHA256SUMS.txt` | Release notes and SHA-256 checksums |

Both zips are cleaned: default configs only — no personal saves, logs, shader caches, `data/out` or `data/imports`. The launcher UI is in **English**, and a fresh install defaults to **Game Language: Original** with **Chinese Battle HUD** and **Original Glyph Enhancement** disabled, unchecked and never auto-ticked (they unlock only after switching to Simplified Chinese, and still start unchecked).

### What's New in v0.3.1 (since v0.2.9)

- **English launcher UI**: all launcher pages, key-binding editor, dialogs and messages are in English (header `v0.3.1 CHS 10`).
- **Simplified Chinese (CHS 10 · original translation by the Mo_MoHe team)**: new Game Language selector (`Original` / `Simplified Chinese`). With `Original` selected (the default) the `Chinese Battle HUD` and `Original Glyph Enhancement` checkboxes are disabled and off; switching to `Simplified Chinese` unlocks them but leaves both unchecked — they are never auto-ticked, so players who don't want the Chinese extras never get them enabled. Vergil's moves are unified as "Angel Pull / Demon Drag", the mode is named "Must Style Mode"; original glyph shapes and sizes, environmental-kill and Bloody Palace additions are kept; 33 counter-attack prompts from 17 enemy resource packages stay in the original language. Chinese data is loaded via a temporary hard-linked directory: a writable NTFS game folder is required, and it is cleaned up on launcher exit.
- **Texture Reading & Validation**: `data/texture-table.txt` expanded to **39,883 records**; first-upload / reuse validation and restore from original `.tfc/.xxx`, isolated staging snapshots for BC re-uploads, switch-flare texture repair, serialized package-read cursors — reducing texture corruption / flicker / mixing.
- **Lighting & Shadows**: precise occlusion queries for hidden / fully occluded objects and fixed stencil clear timing in the shadow-volume pass; enabled by default, can be disabled via `DMC_LIGHT_QUERY=0` / `DMC_SHADOW_CLEAR=0` in `data/advanced.ini`.
- **Frame Problem Capture (F10)**: press and release F10 to record a visual issue (about 2 s between presses); the first 3 valid captures per run request before/after frames and draw records (when free space > 1 GiB), and the first 32 also write `assets_N.csv` / `stream_N.csv` (capture may stutter briefly). F9 still marks stutters; F5–F10 are reserved keys.
- **Version & DLC (DLC edition)**: open "Version & DLC" after selecting a base game to import it separately or add matching update patches / DLC without launching. Overwritten files are backed up per batch to `data/backups`; version comes from `APP_VER` and only this launcher's installs are recorded.
- **Package & Region Handling**: base game supports arbitrary outer folder names, `Image0 / Sc0` layouts and unknown IDs; missing `TITLE_ID` falls back to an isolated `data/user/custom-…` save; language tables prefer `INT`, then `RUS`; `compatibility.txt` reports actual choices in the run log folder.
- **Input Defaults**: `+` (Options / Start) → OPTIONS; left touchpad press → SHARE; physical `−` and right touchpad unbound; Gun Special / Devil / Blink have no default shortcut (native combos still work); "Simulate Touchpad" remains and defaults to "only without a touchpad". **Do not reuse an old `controls.ini`; extract into a fresh folder.**

> **Notes**: extract to a new writable folder; do not overwrite the new `data/texture-table.txt` with an older table.
> Simplified Chinese requires a writable NTFS game folder (hard links). If loading hangs, disable "Chinese Battle HUD" and retest, then switch back to "Original" if needed.
> Back up `data\user\savedata` before changing versions, and do not upload saves, logs, `data\out`, `data\imports` or caches in a repacked folder. F10 captures and logs may contain local paths — review before sharing.

### Feedback & Questions

**For problems, bugs, compatibility issues or suggestions, please leave a comment under the Bilibili video:**

**https://www.bilibili.com/video/BV1ugCDzDEA7/**
(Video: 《【新鬼泣决定版】反编译 已在github开源发布 附使用教学》)

Please include: variant used (DLC / Default) and localization options, GPU model and driver version, Windows version, render size / frame-rate cap / visual style / FSR, symptoms and reproduction steps. Include only relevant log excerpts; **never** upload full logs (they may contain absolute local paths), game files, keys or saves.

---

## License

| Item | Description |
| --- | --- |
| License | **GNU General Public License v2.0** (see [LICENSE](LICENSE)) |
| Source | This repository and the attached `source.zip` files contain complete source; no closed-source components |
| Third-party | See [THIRD-PARTY.md](THIRD-PARTY.md) for upstream credits and licenses |
| Redistribution | Allowed, but derivative works must also be released under GPL-2.0 with source provided |

---

## Features

- **English launcher UI**: all pages, dialogs and status messages are translated; fresh install defaults to `Original`; `Chinese Battle HUD` and `Original Glyph Enhancement` are disabled and unchecked while `Original` is selected, unlock only after choosing `Simplified Chinese`, and are never auto-ticked.
- **Simplified Chinese (CHS 10)**: Original / Simplified Chinese language switch; optional Chinese Battle HUD and Original Glyph Enhancement (off unless ticked); based on the Mo_MoHe team's original translation, loaded via temporary hard links.
- **Resolution & frame rate**: 1920×1080 / 2560×1440 / 3840×2160 with 60 or 120 FPS caps; 16:9 / 16:10 / 21:9 aspect in both fullscreen and windowed modes.
- **High-FPS adaptation**: lifts the game's built-in 70 FPS cap (heavy scenes such as Chapter 4 are no longer clamped near 67 FPS), reducing scene-change frame drops.
- **Three visual styles**
  - `Original` — keeps the original post-processing blend (default).
  - `Balanced` — halves the softening-layer contribution; raises the related auxiliary target to 2560×1440 at 4K.
  - `Clear` — skips that blend while keeping anti-aliasing and bloom.
- **FSR & sharpening**: FSR Off / Quality / Balanced / Performance; Sharpening Off / Weak / Standard / Strong (0 / 0.15 / 0.30 / 0.60).
- **Texture reading & validation**: 39,883-record `data/texture-table.txt`, first-upload / reuse validation, restore from original `.tfc/.xxx`, serialized reads and private snapshots to reduce texture artifacts.
- **Lighting & shadows**: precise occlusion queries and shadow stencil-clear fixes, toggleable in `data/advanced.ini`.
- **Version & DLC (DLC edition)**: import a base game separately or add matching patches / DLC, with backups to `data/backups`, install history and DLC registration.
- **PKG & folder import**: "Select PKG" (base + patches + DLC multi-select) and "Select Folder / Select eboot"; arbitrary outer folder names, Image0/Sc0 layouts and unknown IDs supported.
- **Keyboard / mouse / gamepad rebinding**: "Key Settings" saves independently to `data\controls.ini` with duplicate-bind detection; gamepad `+` / `−` mapping and "Simulate Touchpad".
- **Mouse experience**: camera look and recentering fixed; F6 cycles camera speed, F7 switches camera algorithm, F8 releases / captures the mouse; minimum stick force and offset trim adjustable.
- **Diagnostics & capture**: smoothed FPS / frame time in the top-right corner; F9 performance markers (`timeline.csv`); F10 visual-issue capture (before/after frames, draw records, `assets_N.csv` / `stream_N.csv`).
- **Save isolation**: all modes share `data\user\savedata`; render caches are stored per resolution.

The in-game graphics settings menu is disabled (Insert / gamepad thumbsticks no longer open it) to avoid conflicts with the port layer.

---

## Quick Start

1. Extract the matching zip into a **new writable folder** (e.g. `D:\DmC-H120-v0.3.1`). Do not run from inside the archive and do not extract into the game folder.
2. Run `DmC-Launcher.exe`.
3. Select the full game folder containing `eboot.bin` and `DevilGame` (or use "Select PKG" to import a base PKG, with patches / DLC multi-selected; the DLC edition can also add them from "Version & DLC"):

   ```
   <game dir>/
   ├── eboot.bin
   ├── sce_module/
   ├── sce_sys/
   ├── Binaries/
   └── DevilGame/
   ```

   Only **decrypted** local files are supported. The first PKG import unpacks the whole game — leave free space comparable to the PKG.
4. Choose Game Language (Original / Simplified Chinese; the Chinese Battle HUD / Original Glyph Enhancement boxes unlock only after choosing Simplified Chinese and remain unchecked until you tick them), render size, frame-rate cap, visual style, FSR / sharpening and high-FPS adaptation; adjust bindings under "Key Settings" if needed.
5. Click "Launch Game". Simplified Chinese requires a **writable NTFS game folder (hard links supported)**; if loading hangs, disable "Chinese Battle HUD" and retest, then switch to "Original" if needed.
6. Recommended: Windows 10/11 x64, a Vulkan 1.3-capable GPU with a recent driver. No separate Python installation needed.

Full instructions: [RELEASE-v0.3.1.md](RELEASE-v0.3.1.md) and `README.txt` / `KBM.txt` inside the package (the two bundled text files are the original Chinese build docs; the English launcher and its defaults follow these release notes).

---

## Build from Source

Start from the v0.2.9 source (`DmC-H120-v0.2.9-source.zip`, also attached to the [v0.2.9 release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9)):

1. Apply the five patches in order: `H120-S1.patch`, `H120-S1-T1.patch`, `H120-S1-T2.patch`, `H120-S1-T3.patch`, `T4-CHS10.patch`.
2. Replace `src/runtime_pad.c` in the port tree with the copy from `H120-v0.3.1-source.zip`.
3. Prepare the toolchain per `BUILD.md` (Windows x64 + MSYS2 MinGW64, CMake, Ninja, Python 3.11+); copy the `launcher/` contents from the variant's `H120-v0.3.1-source.zip` into the launcher source directory and build with `build-v03.cmd`.
4. Keep this version's `data/texture-table.txt` and input configs (`data/controls.ini`, `data/keyboard.ini`, `data/mouse.ini`).

---

## Known Limitations

- Full-playthrough stability at the selected frame rate is not verified; long-session frame drops are still under investigation.
- First compile and scene transitions may stutter; F10 capture may stutter briefly.
- Some occlusion, shadow-overlap and texture artifacts may still occur (try toggling the lighting options or switching back to the Original visual style).
- DLC that requires separate container mounting may not load.
- Chinese mode: 33 counter-attack prompts from 17 enemy resource packages stay in the original language; mismatched fonts or resources fall back to original.
- Online services are unsupported; only Windows x64 has packaged builds.

---

## Contributing

- **Everyday gameplay issues, bugs and compatibility feedback**: please use the **Bilibili video comment section** → https://www.bilibili.com/video/BV1ugCDzDEA7/
- GitHub Issues are suitable for source, build and patch topics; include GPU model and driver version, Windows version, variant / render size / frame rate / visual style, and relevant `data/logs/` excerpts (check for local paths before posting).
- Before submitting a PR, make sure `port/tests/` passes and upstream GPL-2.0 attribution stays intact.
- **Do not** upload game files, keys, full logs containing absolute paths, or saves in Issues / PRs.

---

## Credits

This project builds on the following open-source work, with all original attribution and licenses preserved:

- [shadPS4](https://github.com/shadps4-emu/shadPS4) — PS4 emulator core (GPL-2.0)
- [quinaaa/DmC-PC](https://github.com/quinaaa) — DmC PC port foundation
- **bbport** — Bloodborne PC port layer; many Vulkan / presentation / resolution solutions
- **SacredFire** — port reference implementation and patch sets
- [SeregonWar/ShadPKG](https://github.com/seregonwar/ShadPKG) — PKG extraction (MIT)
- **Mo_MoHe (墨盒) team** — original Simplified Chinese fan translation (CHS 10 is integrated and adapted from it)
- [FSR-Vulkan](https://github.com/FireBurn/FSR-Vulkan) — FSR backend
- [imgui](https://github.com/ocornut/imgui), [magic_enum](https://github.com/Neargye/magic_enum),
  [miniz](https://github.com/richgel999/miniz), [xbyak](https://github.com/herumi/xbyak),
  [LibAtrac9](https://github.com/Thealexbarney/LibAtrac9)

Full list and license texts: [THIRD-PARTY.md](THIRD-PARTY.md) and `THIRD-PARTY.txt` inside the package.

---

## Version History

### v0.3.1 · English Launcher — 2026-12-19 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1) · [notes](RELEASE-v0.3.1.md))
English launcher UI (defaults: Original language; Chinese Battle HUD / Original Glyph Enhancement disabled, unchecked and never auto-ticked); Simplified Chinese (CHS 10, Mo_MoHe team) as an option; texture table expanded to 39,883 records with T1–T4 validation / restore and serialized package reads; S1 lighting & shadow fixes (precise occlusion queries, stencil clear timing); F10 frame-problem capture; "Version & DLC" manager (DLC edition); broader package / region handling; revised input defaults.

### v0.2.9 · Full-Screen Sizing Build — 2026-12-17 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9) · [notes](RELEASE-v0.2.9.md))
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

## Disclaimer

This is an **unofficial, non-commercial** fan technical experiment, not affiliated with or endorsed by Capcom, Ninja Theory,
or Sony Interactive Entertainment. DmC: Devil May Cry and all related assets are trademarks / copyrights of their respective owners.

The GPL-2.0 license covers the **port layer and launcher source code only** and grants no rights to any game content.
Users are responsible for ensuring the legality of their own game copies and assume all risks of use.

*DmC is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom, Ninja Theory, or Sony Interactive Entertainment.*
