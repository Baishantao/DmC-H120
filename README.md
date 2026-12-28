# DmC H120 — DmC: Devil May Cry Definitive Edition · High-FPS PC Port (English & Chinese Editions)

[![License: GPL-2.0](https://img.shields.io/badge/License-GPL%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey.svg)](#)
[![Status](https://img.shields.io/badge/status-experimental-orange.svg)](#)
[![Latest Release](https://img.shields.io/badge/release-v0.35-blue.svg)](https://github.com/Baishantao/DmC-H120/releases/tag/v0.35)

**This project is open source software released under the GNU General Public License v2.0. Full source is public — review, fork and patches are welcome.**

Based on the Vulkan graphics stack of [shadPS4](https://github.com/shadps4-emu/shadPS4), this project turns the PS4 version of
DmC: Definitive Edition (EU CUSA01022 / US CUSA01013) into a native Windows port running at 1080p / 1440p / 4K with
60 / 120 / 144 / 165 / 240 FPS caps. v0.35 ships **English and Simplified Chinese editions** built from the same 0.35 runtime and launcher:
the English edition uses the original English game resources and opens with **Original** selected; the Simplified Chinese
edition adds the fan translation by the **Mo_MoHe (墨盒) team** (optional, off by default in the English edition), plus an
in-game **Debug Menu** with display, mouse, modifier and character settings.

**This project does not include game files, keys or user saves.** You must supply your own legally owned, decrypted
CUSA01022 (EU) or CUSA01013 (US) PKG / game folder to run it.

---

## Latest Release — v0.35 · English & Chinese Editions (2026-12-28)

**Download**: [GitHub Releases · v0.35](https://github.com/Baishantao/DmC-H120/releases/tag/v0.35)
(full notes: [RELEASE-v0.35.md](RELEASE-v0.35.md))

| Asset | Description |
| --- | --- |
| `DmC-H120-0.35-EN.zip` | **English edition**: English launcher UI; first start selects **Original**, with **Chinese HUD** and **Enhanced Chinese font** unchecked; original English game resources |
| `DmC-H120-0.35-ZH.zip` | **Simplified Chinese edition**: Chinese launcher UI; first start selects **Simplified Chinese** with **Chinese HUD** on; Enhanced Chinese font follows resolution (on at 1440p / 4K, off at 1080p) |
| `DmC-H120-0.35-source.zip` | 0.35 source snapshot (`launcher/`, `native/`, `port/`, licenses and build / usage documents) |
| `RELEASE.md` / `SHA256SUMS.txt` | Release notes and SHA-256 checksums |

- Both editions contain the **same 0.35 runtime and launcher binaries**; they differ only in `data/edition.ini` (`en` / `zh`), `README.md` and the root folder name. Each keeps its own launcher language preferences.
- Both zips are clean: port layer, launcher, licenses and default configs only — no saves, logs, shader caches, `data/out` or `data/imports`.

- **Optional development attachment**: `sacredfire-menu-compat.exe` + `README-menu-compat.txt` — a menu-only compatibility runtime for unrecognized guest ABIs (strict FName / PreExit signature validation, fail-closed). Not part of the EN / ZH packages and not an official standalone updater; US runtime, menu button click / exit action, guest `4EF5D1E4...` and Linux / Wine are unverified. See the v0.35 release notes for details.

### What's New in v0.35 (since v0.34)

- **Debug Menu in both editions**: available above **Quit** in either campaign's main menu, between **Move List** and **Options** on the in-mission pause screen (returning keeps the mission paused and the selected row), or with **Insert** during play without pausing. Q / E, L1 / R1 or click to switch tabs; arrow keys, D-pad or left stick to navigate; button icons come from the game's resources and switch between keyboard and gamepad automatically.
- **Display & mouse settings**: render / window resolution, windowed / exclusive fullscreen / borderless fullscreen, frame-rate cap (**60 / 120 / 144 / 165 / 240 FPS**), frame generation, 60 Hz fullscreen sync, FSR and sharpening; both camera modes, sensitivity and stick parameters. The visual preset applies on the next launch; fullscreen 60 Hz sync disables frame generation to avoid halving the real frame rate.
- **Modifiers & practice switches**: game filter, one-hit kills, enemy invincibility, HUD visibility, camera shake, Turbo speed (1.0–2.0, shared with native mission select), limit enemy attacks, infinite Devil Trigger gauge, Bloody Palace timer pause and standalone time stop. Default gameplay hotkeys stay unbound; debug hotkeys are editable in the menu (Delete clears, Esc cancels). Character pages cover Dante's Calibur contact position, gun specials and ground knife freeze duration, and Vergil's alternative ground-trick route.
- **High refresh rate & frame generation**: fixed repeated swap-chain recreation on sync changes; frame generation Off / 2× with automatic fallback under GPU or render-time pressure (previous 4× configs migrate to 2×).
- **Cutscene skip fix (from v0.34)**: skip requests target the local player, a single press during a fade-in is held up to 3 seconds for the current eligible scene, and queued native skips are serviced once without resetting the game's own timer. Backspace and gamepad OPTIONS / Start / + all work.

### Important Notes

- **You must supply your own game files.** The launcher accepts an existing game folder, `eboot.bin`, or a compatible PS4 PKG.
- **EN edition** opens in **Original**. If the game files have a baked-in Chinese language table, the launcher restores matching original language files from a local backup when present, or explains which language the game can start with otherwise.
- **Subtitles** are toggled in-game under `Options → Subtitles` (also for the Chinese edition). Chinese mode may still show a few original English boot prompts / embedded strings (e.g. the autosave notice).
- **Rebinding** happens under `Options → Controls` in-game; **mouse parameters** are in the launcher's lower-left Keyboard / Mouse page and in the debug menu. F5 = frame generation (Off / 2×), F6 / F7 = camera axes, F8 = mouse capture, Backspace = skip logos / cutscenes. Debug shortcuts are keyboard-only; gamepad bindings remain in the native Controls page.
- **Saves**: previous saves are under the old version's `data/user/savedata`; copy it with the game closed to carry progress over. Back up your saves before upgrading.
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

- **Two editions, one runtime (v0.35)**: English edition (English UI, defaults to Original, Chinese extras off) and Simplified Chinese edition (Chinese UI, defaults to Simplified Chinese with Chinese HUD); language options `Original` / `Simplified Chinese`.
- **Simplified Chinese (optional)**: based on the Mo_MoHe team's original translation; Chinese HUD and Enhanced Chinese font (on at 1440p / 4K by default in the ZH edition, toggleable); US and EU subtitle-table layouts both supported.
- **Resolution & frame rate**: 1920×1080 / 2560×1440 / 3840×2160 with 60 / 120 / 144 / 165 / 240 FPS caps; 16:9 / 16:10 / 21:9 aspect in both fullscreen and windowed modes.
- **High-FPS adaptation**: lifts the game's built-in 70 FPS cap (heavy scenes such as Chapter 4), reducing scene-change frame drops.
- **Frame generation (F5)**: FSR 3.1.6 Vulkan bridge with Off / 2× modes (off by default), fullscreen 60 Hz sync mutual exclusion, per-frame resource reclamation, pause during Bink cutscenes and safe fallback on VRAM pressure or missed frame times.
- **Three visual styles**: `Original` (default), `Balanced` (halves softening-layer contribution; 2560×1440 auxiliary target at 4K), `Clear` (skips that blend, keeps anti-aliasing and bloom).
- **FSR & sharpening**: FSR Off / Quality / Balanced / Performance; Sharpening Off / Weak / Standard / Strong (0 / 0.15 / 0.30 / 0.60).
- **Native Controls rebinding**: `Options → Controls` in-game handles keyboard, mouse-button and gamepad bindings, clearing bindings, restore defaults, round SHARE / OPTIONS icons; fixes for special-melee combos and Vergil's second-key up-dodge.
- **Quit option**: available in both Dante's and Vergil's main menus (EU and US boot images).
- **Debug Menu**: main-menu (above Quit), pause-screen (between Move List and Options) and Insert entries; display, mouse, modifier / practice switches, debug hotkey editor and character-specific settings; keyboard and gamepad icon hot-swapping.
- **Skip**: Backspace skips logos before the title screen and requests cutscene skips; gamepad OPTIONS / Start / + also requests skips; a press during fade-in is held up to 3 seconds for the current eligible scene.
- **Mouse settings**: launcher lower-left Keyboard / Mouse page (sensitivity, Y-axis invert, camera mode, camera speed); F6 / F7 adjust camera axis sensitivity, F8 toggles mouse capture.
- **Texture reading & validation**: 39,883-record validation table, T1–T4 texture validation / restore and serialized package reads (from the 0.3.1 line).
- **Lighting & shadows (S1)**: precise occlusion queries and shadow stencil-clear fixes, toggleable in `data/advanced.ini`.
- **PKG & folder import**: existing full game folder, `eboot.bin`, or PS4 PKG (base + patches + DLC multi-select); patches applied in ascending `APP_VER` order; arbitrary outer folder names, Image0/Sc0 layouts and unknown IDs supported.
- **Diagnostics**: on-screen smoothed FPS / frame time, F9 performance markers (`timeline.csv`), F10 visual-issue capture, and `compatibility.txt` reporting the actual language table / subtitle counts.

---

## Quick Start

1. Extract **one** archive (`DmC-H120-0.35-EN.zip` or `DmC-H120-0.35-ZH.zip`) into a new writable folder, e.g. `D:\DmC-H120-0.35`. Do not run from inside the archive and do not extract into the game folder.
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
4. Pick a language (`Original` / `Simplified Chinese`), adjust resolution / frame rate / visual style / FSR / sharpening / high-FPS adaptation as needed, and use the lower-left **Keyboard / Mouse** button for mouse settings.
5. Click **Play** / **启动游戏**. Change key and gamepad bindings in-game under **Options → Controls**; toggle subtitles under **Options → Subtitles**.
6. Recommended: Windows 10/11 x64, a Vulkan 1.3-capable GPU with a recent driver.

Full notes: [RELEASE-v0.35.md](RELEASE-v0.35.md), plus `README.md` inside each package.

---

## Build from Source

The `DmC-H120-0.35-source.zip` snapshot contains `port/` (builds `sacredfire.exe`), `launcher/` (builds the Windows launcher with `launcher/build-v03.cmd`), `native/` and the build / usage documents. A complete launcher package bundles the runtime dependencies and licenses and still requires your own game files. See the handoff document inside the source archive for the detailed change list.

---

## Known Limitations

- Full-playthrough stability at the selected frame rate is not guaranteed; long-session frame drops and occasional hangs are still under investigation.
- Vergil's campaign, Bloody Palace and physical gamepads have not been verified in-game for the 0.35 debug menu; long-cutscene audio/video sync has not been checked frame by frame.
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

### v0.35 · English & Chinese Editions — 2026-12-28 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.35) · [notes](RELEASE-v0.35.md))
English & Chinese editions with an in-game Debug Menu (main menu, pause screen and Insert entries) covering display / mouse settings, modifier and practice switches, debug hotkeys and character-specific options; pause-screen entry preserves the paused state and selected row; high refresh rate caps up to 240 FPS, swap-chain recreation fix and frame generation Off / 2× with 60 Hz sync mutual exclusion; v0.34 cutscene skip fix retained.

### v0.34 · English & Chinese Editions — 2026-12-27 ([release](https://github.com/Baishantao/DmC-H120/releases/tag/v0.34))
Fixed the cutscene / animation skip anomaly: skip requests target the local player, a single fade-in press is held up to 3 seconds for the current eligible scene, and queued native skips are serviced once without resetting the game's timer.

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
