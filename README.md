# DmC H120 — DmC: Devil May Cry Definitive Edition · High-FPS PC Port (English & Chinese Editions)

[![License: GPL-2.0](https://img.shields.io/badge/License-GPL%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey.svg)](#)
[![Status](https://img.shields.io/badge/status-experimental-orange.svg)](#)
[![Latest Release](https://img.shields.io/badge/release-v0.33-blue.svg)](https://github.com/Baishantao/DmC-H120/releases/tag/v0.33)

**This project is open source software released under the GNU General Public License v2.0. Full source is public — review, fork and patches are welcome.**

Based on the Vulkan graphics stack of [shadPS4](https://github.com/shadps4-emu/shadPS4), this project turns the PS4 version of
DmC: Definitive Edition (EU CUSA01022 / US CUSA01013) into a native Windows port running at 1080p / 1440p / 4K with
60 or 120 FPS caps. v0.33 ships **English and Simplified Chinese editions** built from the same 0.33 runtime and launcher:
the English edition uses the original English game resources and opens with English selected; the Simplified Chinese
edition adds the fan translation by the **Mo_MoHe (墨盒) team** (optional, off by default in the English edition).

**This project does not include game files, keys or user saves.** You must supply your own legally owned, decrypted
CUSA01022 (EU) or CUSA01013 (US) PKG / game folder to run it.

---

## Latest Release — v0.33 · English & Chinese Editions (2026-12-27)

**Download**: [GitHub Releases · v0.33](https://github.com/Baishantao/DmC-H120/releases/tag/v0.33)
(full notes: [RELEASE-v0.33.md](RELEASE-v0.33.md))

| Asset | Description |
| --- | --- |
| `DmC-H120-0.33-EN.zip` | **English edition**: English launcher UI; first start selects **English** with **Chinese HUD** and **Enhanced Chinese font** unchecked; original English game resources |
| `DmC-H120-0.33-ZH.zip` | **Simplified Chinese edition**: Chinese launcher UI; first start selects **Chinese** with **Chinese HUD** on; Enhanced Chinese font follows resolution (on at 1440p / 4K, off at 1080p) |
| `DmC-H120-0.33-source.zip` | 0.33 source snapshot (`launcher/`, `native/`, `port/`, licenses, 0.32 handoff / usage documents) |
| `RELEASE.md` / `SHA256SUMS.txt` | Release notes and SHA-256 checksums |

- Both editions contain the **same 0.33 runtime and launcher binaries**; they differ only in `data/edition.ini` (`en` / `zh`), `README.md` and the root folder name. Each keeps its own launcher language preferences.
- Both zips are clean: port layer, launcher, licenses and default configs only — no saves, logs, shader caches, `data/out` or `data/imports`.

### What's New in v0.33 (since v0.3.1)

- **English & Chinese editions from one 0.33 runtime**: English edition defaults to English with both Chinese extras disabled and unchecked; Chinese edition defaults to Simplified Chinese with Chinese HUD on. Chinese options only unlock when `Chinese` is selected.
- **US subtitle-table fix & localization**: US packages store `Audio.int` under `DevilGame` (EU uses `Engine`); 0.33 matches both subtitle-table paths — 5,501 localized entries recognized on the US layout (incl. 2,473 subtitle lines) instead of 3,028 non-subtitle strings. Standard / 1440p / 4K fonts validated; `compatibility.txt` logs the actual language table and subtitle count.
- **Quit in both campaigns**: the game's original Quit option and confirm page are enabled on Dante's and Vergil's main menus, verified on both EU and US boot images.
- **Native Controls page**: keyboard / mouse / gamepad rebinding moved into the game's own `Options → Controls`; clearing bindings, native restore-defaults, round minus / plus icons for SHARE and OPTIONS, plus fixes for special-melee default combos and Vergil's second-key directional up-dodge.
- **Skip logos & cutscenes**: Backspace skips the remaining publisher / engine logos before the title screen; Backspace and gamepad OPTIONS request skips through the game's native cutscene logic (pending requests retry after loading; street dialogues supported).
- **Frame generation / FSR 3.1.6 Vulkan**: per-frame reclamation of shader descriptors and constant buffers fixes the 4X VRAM-pressure exit; F5 cycles Off / 2X / 4X (off by default, pauses during Bink cutscenes, falls back safely on VRAM shortage or missed frame times).
- **Mouse settings page restored**: the lower-left **Keyboard / Mouse** button opens mouse sensitivity, Y-axis invert, camera mode and speed settings, applied on next launch. Rebindings stay in the in-game native Controls page.
- **Input fixes**: wheel first-notch / rapid same-direction scrolling / held movement after rebinding; hotkeys F5 frame generation, F6 / F7 camera axis sensitivity, F8 mouse capture.
- **Importer**: patch vs. DLC classification from the package `CATEGORY`, patch-first-then-base import supported, hexadecimal Windows status on extraction failures, stale temp files not registered.

### Important Notes

- **You must supply your own game files.** The launcher accepts an existing game folder, `eboot.bin`, or a compatible PS4 PKG.
- **EN edition** requires game files with the original English language table; if the English table was rewritten to Chinese, use original English files for English mode.
- **Subtitles** are toggled in-game under `Options → Subtitles` (also for the Chinese edition). Chinese mode may still show a few original English boot prompts / embedded strings (e.g. the autosave notice).
- **Rebinding** happens under `Options → Controls` in-game; **mouse parameters** are in the launcher's lower-left Keyboard / Mouse page. F5 = frame generation, F6 / F7 = camera axes, F8 = mouse capture, Backspace = skip logos / cutscenes.
- **Saves**: previous saves are under the old version's `data/user/savedata`; copy it with the game closed to carry progress over.
- Local quirk: one of two same-name local US CUSA01013 PKGs exits in the importer with `0xC0000005`; use the copy that imports successfully, or select an existing full game folder.
- Do not upload saves, logs, `data/out`, `data/imports` or caches in repacked folders; check logs for local paths before sharing.

### Feedback & Questions

**For problems, bugs, compatibility issues or suggestions, please leave a comment under the Bilibili video:**

**https://www.bilibili.com/video/BV1ugCDzDEA7/**
(Video: 《【新鬼泣决定版】反编译 已在github开源发布 附使用教学》)

Please include: edition (EN / ZH), game region (CUSA01022 / CUSA01013) and version, GPU model and driver version, Windows version, launcher options, symptoms and reproduction steps. Include only relevant log excerpts; **never** upload full logs (they may contain absolute local paths), game files, keys or saves.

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

- **Two editions, one runtime (v0.33)**: English edition (English UI, defaults to English, Chinese extras off) and Simplified Chinese edition (Chinese UI, defaults to Simplified Chinese with Chinese HUD); language options `Original` / `English` / `Chinese`.
- **Simplified Chinese (optional)**: based on the Mo_MoHe team's original translation; Chinese HUD and Enhanced Chinese font (on at 1440p / 4K by default in the ZH edition, toggleable); US and EU subtitle-table layouts both supported.
- **Resolution & frame rate**: 1920×1080 / 2560×1440 / 3840×2160 with 60 or 120 FPS caps; 16:9 / 16:10 / 21:9 aspect in both fullscreen and windowed modes.
- **High-FPS adaptation**: lifts the game's built-in 70 FPS cap (heavy scenes such as Chapter 4), reducing scene-change frame drops.
- **Frame generation (F5)**: FSR 3.1.6 Vulkan bridge with Off / 2X / 4X modes (off by default), per-frame resource reclamation, pause during Bink cutscenes and safe fallback on VRAM pressure or missed frame times.
- **Three visual styles**: `Original` (default), `Balanced` (halves softening-layer contribution; 2560×1440 auxiliary target at 4K), `Clear` (skips that blend, keeps anti-aliasing and bloom).
- **FSR & sharpening**: FSR Off / Quality / Balanced / Performance; Sharpening Off / Weak / Standard / Strong (0 / 0.15 / 0.30 / 0.60).
- **Native Controls rebinding**: `Options → Controls` in-game handles keyboard, mouse-button and gamepad bindings, clearing bindings, restore defaults, round SHARE / OPTIONS icons; fixes for special-melee combos and Vergil's second-key up-dodge.
- **Quit option**: available in both Dante's and Vergil's main menus (EU and US boot images).
- **Skip**: Backspace skips logos before the title screen and requests cutscene skips; gamepad OPTIONS also requests skips.
- **Mouse settings**: launcher lower-left Keyboard / Mouse page (sensitivity, Y-axis invert, camera mode, camera speed); F6 / F7 adjust camera axis sensitivity, F8 toggles mouse capture.
- **Texture reading & validation**: 39,883-record validation table, T1–T4 texture validation / restore and serialized package reads (from the 0.3.1 line).
- **Lighting & shadows (S1)**: precise occlusion queries and shadow stencil-clear fixes, toggleable in `data/advanced.ini`.
- **PKG & folder import**: existing full game folder, `eboot.bin`, or PS4 PKG (base + patches + DLC multi-select); patches applied in ascending `APP_VER` order; arbitrary outer folder names, Image0/Sc0 layouts and unknown IDs supported.
- **Diagnostics**: on-screen smoothed FPS / frame time, F9 performance markers (`timeline.csv`), F10 visual-issue capture, and `compatibility.txt` reporting the actual language table / subtitle counts.

---

## Quick Start

1. Extract **one** archive (`DmC-H120-0.33-EN.zip` or `DmC-H120-0.33-ZH.zip`) into a new writable folder, e.g. `D:\DmC-H120-0.33`. Do not run from inside the archive and do not extract into the game folder.
2. Run `DmC-Launcher.exe`.
3. Select your game folder containing `eboot.bin` and `DevilGame`, `eboot.bin` itself, or a compatible PS4 PKG:

   ```
   <game dir>/
   ├── eboot.bin
   ├── sce_module/
   ├── sce_sys/
   ├── Binaries/
   └── DevilGame/
   ```

   Only **decrypted** local files are supported. The first PKG import unpacks the whole game — leave free space comparable to the PKG.
4. Pick a language (`Original` / `English` / `Chinese`), adjust resolution / frame rate / visual style / FSR / sharpening / high-FPS adaptation as needed, and use the lower-left **Keyboard / Mouse** button for mouse settings.
5. Click **Play** / **启动游戏**. Change key and gamepad bindings in-game under **Options → Controls**; toggle subtitles under **Options → Subtitles**.
6. Recommended: Windows 10/11 x64, a Vulkan 1.3-capable GPU with a recent driver.

Full notes: [RELEASE-v0.33.md](RELEASE-v0.33.md), plus `README.md` inside each package.

---

## Build from Source

The `DmC-H120-0.33-source.zip` snapshot contains `port/` (builds `sacredfire.exe`), `launcher/` (builds the Windows launcher with `launcher/build-v03.cmd`), `native/` and the 0.32 handoff / usage documents. A complete launcher package bundles the runtime dependencies and licenses and still requires your own game files. See the handoff document inside the source archive for the detailed change list.

---

## Known Limitations

- Full-playthrough stability at the selected frame rate is not guaranteed; long-session frame drops are still under investigation.
- First compile and scene transitions may stutter; F10 capture may stutter briefly.
- Some occlusion, shadow-overlap and texture artifacts may still occur (try toggling the lighting options or switching back to the Original visual style).
- The Chinese edition may still show a few original English boot prompts / embedded strings (e.g. the autosave notice).
- Other-language resources (DE / NL / ES / FR / IT / PL / PT / PT-BR / RU) were verified offline only; a standalone JP PKG is not verified on hardware.
- DLC that requires separate container mounting may not load; online services are unsupported; only Windows x64 has packaged builds.

---

## Contributing

- **Everyday gameplay issues, bugs and compatibility feedback**: please use the **Bilibili video comment section** → https://www.bilibili.com/video/BV1ugCDzDEA7/
- GitHub Issues are suitable for source, build and patch topics; include edition, game region and version, GPU model and driver version, Windows version and relevant log excerpts (check for local paths before posting).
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
- **Mo_MoHe (墨盒) team** — original Simplified Chinese fan translation
- [FSR-Vulkan](https://github.com/FireBurn/FSR-Vulkan) — FSR bridge / backend
- [imgui](https://github.com/ocornut/imgui), [magic_enum](https://github.com/Neargye/magic_enum),
  [miniz](https://github.com/richgel999/miniz), [xbyak](https://github.com/herumi/xbyak),
  [LibAtrac9](https://github.com/Thealexbarney/LibAtrac9)

Full list and license texts: [THIRD-PARTY.md](THIRD-PARTY.md) and `THIRD-PARTY.txt` inside the package.

---

## Version History

### v0.33 · English & Chinese Editions — 2026-12-27 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.33) · [notes](RELEASE-v0.33.md))
English edition + Simplified Chinese edition from one 0.33 runtime/launcher, separate launcher language preferences; US subtitle-table path fix (5,501 localized entries incl. 2,473 subtitles on the US layout); Quit option in both campaigns (EU/US); native Controls page rebinding with round SHARE/OPTIONS icons; Backspace logo / cutscene skip and gamepad OPTIONS skip; FSR 3.1.6 frame generation (F5: Off / 2X / 4X) with per-frame resource reclamation; mouse settings page restored; wheel / movement input fixes; importer patch/DLC classification improvements.

### v0.3.1 · English Launcher — 2026-12-19 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1) · [notes](RELEASE-v0.3.1.md))
English launcher UI (defaults: Original language; Chinese Battle HUD / Original Glyph Enhancement disabled, unchecked and never auto-ticked); Simplified Chinese (CHS 10, Mo_MoHe team) as an option; texture table expanded to 39,883 records with T1–T4 validation / restore and serialized package reads; S1 lighting & shadow fixes (precise occlusion queries, stencil clear timing); F10 frame-problem capture; "Version & DLC" manager (DLC edition); broader package / region handling; revised input defaults.

### v0.2.9 · Full-Screen Sizing Build — 2026-12-17 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9) · [notes](RELEASE-v0.2.9.md))
- US PKG resource support (EU CUSA01022 / US CUSA01013) and improved patch handling: patches applied in ascending `APP_VER` order, no silent downgrade, DLC re-applied after a patch.
- Mouse & keyboard fixes: camera look and recentering repaired; F6 camera speed, F7 camera algorithm, F8 mouse release / capture; minimum stick force and offset trim.
- Combat: switch weapons while holding attack; use the gun special while charging (Gun Special ×+□, Devil L3+R3, Blink R2+L1).
- Independent key saves to `data\controls.ini`, duplicate-bind detection, and external key rebinding (keyboard, mouse buttons / wheel, gamepad; 3 inputs per cell; gamepad `+` / `−` mapping).
- Screen aspect ratios 16:9 / 16:10 / 21:9 for fullscreen and windowed modes; FSR (Off / Quality / Balanced / Performance) and Sharpening (Off / Weak / Standard / Strong).
- High-FPS adaptation lifting the built-in 70 FPS cap (on by default at 120 FPS); plus everything from the 0.2.8/0.2.7 stable line (three visual styles, PKG import with base + patches + DLC, per-resolution caches, F9 performance markers, `data\advanced.ini`).

### v0.2.2 · First Public Test Build — 2026-12-13 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.2))
- PS4 DmC: Definitive Edition (CUSA01022) running on Windows at 1080p / 1440p / 4K with 60 or 120 FPS caps.
- Three visual styles: Original, Balanced (halves softening-layer contribution; 2560×1440 auxiliary target at 4K), Clear (skips the blend, keeps anti-aliasing and bloom).
- Dual-thread asynchronous pipeline compilation with per-resolution cache; smoothed frame rate / frame time overlay; F9 performance marker writing `timeline.csv` under `data/logs/`.
- Launcher remembers the last configuration (first launch defaults to 2560×1440 / 120 FPS); save isolation and per-resolution render caches; in-game graphics menu disabled.

---

## Disclaimer

This is an **unofficial, non-commercial** fan technical experiment, not affiliated with or endorsed by Capcom, Ninja Theory,
or Sony Interactive Entertainment. DmC: Devil May Cry and all related assets are trademarks / copyrights of their respective owners.

The GPL-2.0 license covers the **port layer and launcher source code only** and grants no rights to any game content.
Users are responsible for ensuring the legality of their own game copies and assume all risks of use.

*DmC is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom, Ninja Theory, or Sony Interactive Entertainment.*
