# DmC H120 — DmC: Devil May Cry Definitive Edition · 高帧率 PC 移植（简体中文）

[![License: GPL-2.0](https://img.shields.io/badge/License-GPL%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey.svg)](#)
[![Status](https://img.shields.io/badge/status-experimental-orange.svg)](#)
[![Latest Release](https://img.shields.io/badge/release-v0.3.1-blue.svg)](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1)

**本项目是开源软件，以 GNU GPL v2.0 许可证发布。源码完全公开，欢迎审查、复刻与提交补丁。**

> **This project is open source, released under the GNU General Public License v2.0.**
> Full source is public. Review, fork and patches are welcome.

基于 [shadPS4](https://github.com/shadps4-emu/shadPS4) 的 Vulkan 图形栈改造，把 PS4 版
DmC: Definitive Edition（欧版 CUSA01022 / 美版 CUSA01013）做成可在 Windows 上以 1080p / 1440p / 4K、
60 或 120 FPS 运行的本地移植版，并集成**简体中文（墨盒 Mo_MoHe 团队原汉化）**适配。
启动器负责选择 PKG 或游戏目录、汉化与战斗 HUD、分辨率 / 帧率 / 画面风格 / FSR、版本与 DLC、键位与存档路径。

**本项目不包含游戏本体文件、任何密钥或用户存档。** 你必须自备已解密、已合法持有的
CUSA01022（欧版）或 CUSA01013（美版）PKG / 游戏目录才能运行。

---

## 最新版本 v0.3.1 · CHS 10 · T4（2026-12-19）

**下载 / Download**：[GitHub Releases · v0.3.1](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1)
（完整发布说明见 [RELEASE-v0.3.1.md](RELEASE-v0.3.1.md)）

| 发行文件 | 说明 |
| --- | --- |
| `DmC-H120-v0.3.1-CHS10-T4-DLC.zip` | **完整版（推荐）**：Windows x64 便携包，含「版本与 DLC」管理页 |
| `DmC-H120-v0.3.1-CHS10-T4-Default.zip` | **标准版**：其余相同，不含「版本与 DLC」页 |
| `DmC-H120-v0.3.1-CHS10-T4-DLC-source.zip` / `...-Default-source.zip` | 对应变体的 v0.3.1 源码快照（GPL-2.0；基于 v0.2.9 源码 + 补丁） |
| `RELEASE.md` / `SHA256SUMS.txt` | 发布说明与 SHA-256 校验值 |

两包均已清理：仅保留默认配置，不含个人存档、日志、着色器缓存、`data/out` 或 `data/imports`。

### v0.3.1 更新内容（相对 v0.2.9）

- **简体中文（CHS 10 · 墨盒 Mo_MoHe 团队原汉化）**：启动器新增「游戏语言：原版 / 简体中文」，可选「中文战斗 HUD」与「原字形增强」（默认 2K / 4K 开启、1080p 关闭）。维吉尔招式统一为「天使牵引 / 恶魔拖拽」，模式名「Must Style 模式」；保留原汉化字形与尺寸、环境击杀与血宫补译；17 个敌方资源包中的 33 条反击提示保留原文。汉化通过临时目录硬链接加载，需要可写的 NTFS 游戏目录，启动器退出时清理。
- **纹理读取与校验（T4 及 T1–T3）**：纹理校验表 `data/texture-table.txt` 扩充到 **39,883 条**不同加载尺寸记录；补全首次上传 / 复用时的校验与恢复、BC 纹理重上传私有快照、开关光焰（switch flare）贴图修复、`.tfc/.xxx` 读取串行化与错误回退，降低贴图错乱 / 闪烁 / 串图概率。
- **光影调整（S1）**：启用精确遮挡查询，修正隐藏 / 完全遮挡物体的可见性判定与阴影体标记清除时机；默认开启，可在 `data/advanced.ini` 用 `DMC_LIGHT_QUERY=0` / `DMC_SHADOW_CLEAR=0` 关闭对比。
- **画面异常记录（F10）**：按 F10 并松开记录画面问题（两次操作间隔约 2 秒）；每次启动前 3 次有效采集请求前后画面帧与绘制记录，前 32 次还会输出 `assets_N.csv` / `stream_N.csv`（采集时可能短暂卡顿）。F9 仍用于性能日志标记卡顿，F5–F10 为预留键。
- **版本与 DLC（DLC 版专属页面）**：选择本体后可打开「版本与 DLC」，单独导入已选本体，或追加同编号的升级补丁和 DLC（无需立即启动游戏）。追加安装更新当前游戏目录，覆盖前的文件备份到 `data/backups`；版本读自 `APP_VER`，安装历史只记录本启动器应用过的内容，DLC 列表按本体编号显示登记信息。
- **资源包与地区适配**：本体支持任意外层文件夹名、`Image0 / Sc0` 布局与未知编号；补丁 / DLC 需可匹配编号；缺少标准 `TITLE_ID` 时使用 `data/user/custom-…` 独立存档；语言表优先 `INT`、其次 `RUS` 等；本次运行日志目录输出 `compatibility.txt`。
- **键位默认值调整**：`＋`（Options / Start）→ OPTIONS；触摸板左半按下 → SHARE；实体 `−` 与触摸板右半留空；枪械特殊技 / 魔化 / 下瞬的快捷键默认留空（原生组合仍可自行按出）；手柄设置顶部保留「模拟触摸板」，默认「仅无触摸板时」启用。**不要沿用旧版 `controls.ini`，建议单独解压新版。**

> **注意事项**：请全新解压到新的可写文件夹，不要用旧版校验表覆盖新版 `data/texture-table.txt`。
> 简体中文模式需要可写 NTFS 游戏目录（支持硬链接）；若卡加载，先关闭「中文战斗 HUD」复测，必要时切回「原版」。
> 换版本前备份 `data\user\savedata`，不要把存档、日志、`data\out`、`data\imports` 或缓存打包上传；F10 采集与日志可能含本机路径，公开前请检查。

### 问题反馈 / 留言

遇到问题、Bug、兼容性异常或有使用建议，请到 **B 站视频评论区留言**：

**https://www.bilibili.com/video/BV1ugCDzDEA7/**
（视频：《【新鬼泣决定版】反编译 已在github开源发布 附使用教学》）

留言请尽量附：使用的变体（DLC / Default）与汉化选项、显卡型号与驱动版本、Windows 版本、渲染尺寸 / 帧率 / 画面风格 / FSR、问题现象与复现步骤；日志只截取相关片段，**不要**上传完整日志（可能含本机绝对路径）、游戏文件、密钥或存档。

---

## 开源许可 / License

| 项目 | 内容 |
| --- | --- |
| 许可证 | **GNU General Public License v2.0**（见 [LICENSE](LICENSE)） |
| 源码 | 本仓库与发行所附 `source.zip` 均为完整源码，无闭源组件 |
| 第三方 | 上游组件署名与许可证见 [THIRD-PARTY.md](THIRD-PARTY.md) |
| 修改分发 | 允许，但衍生作品必须以 GPL-2.0 同样开源并提供源码 |

---

## 功能 / Features

- **简体中文适配（CHS 10）**：可选「原版 / 简体中文」、中文战斗 HUD、原字形增强；基于墨盒 Mo_MoHe 团队原汉化，临时目录硬链接加载。
- **分辨率与帧率**：1920×1080 / 2560×1440 / 3840×2160，均可搭配 60 或 120 FPS 上限；全屏与窗口化均可选 16:9 / 16:10 / 21:9。
- **高帧率适配**：解除游戏自带的 70 FPS 帧率上限（第四章等重场景不再被压到约 67 FPS），减少场景切换引起的固定掉帧。
- **三档画面风格**
  - `原版` — 保留原始后处理混合（默认）。
  - `均衡` — 柔化图层贡献减半；4K 下相关辅助目标提升至 2560×1440。
  - `清晰` — 跳过该层混合，保留抗锯齿与辉光。
- **FSR 与锐化**：FSR 关闭 / 质量 / 均衡 / 性能；锐化 关闭 / 弱 / 标准 / 强（0 / 0.15 / 0.30 / 0.60）。
- **纹理读取与校验（T1–T4）**：`data/texture-table.txt` 39,883 条记录，首次上传 / 复用校验、从原 `.tfc/.xxx` 恢复、读取串行化与私有快照，减少贴图异常。
- **光影调整（S1）**：精确遮挡查询与阴影标记修正，可通过 `data/advanced.ini` 开关。
- **版本与 DLC（DLC 版）**：独立导入本体或追加同编号补丁 / DLC，覆盖前备份到 `data/backups`，安装历史与 DLC 登记可查。
- **PKG 与目录导入**：支持「选 PKG」（本体 + 补丁 + DLC 多选）与「选目录 / 选 eboot」；本体支持任意外层文件夹、Image0/Sc0、未知编号。
- **键鼠与手柄改键**：底部「键位设置」外置改键并独立保存到 `data\controls.ini`，带重复键检测；手柄支持 ＋ / − 映射与「模拟触摸板」。
- **键鼠体验**：鼠标视角移动与视角回正已适配；F6 切换转镜转速，F7 切换转镜算法，F8 释放 / 捕获鼠标，可调最低推力与偏移。
- **诊断与采集**：右上角平滑帧率 / 帧时间；F9 性能标记（timeline.csv）；F10 记录画面异常（前后帧与绘制记录、`assets_N.csv` / `stream_N.csv`）。
- **存档隔离**：所有模式共用 `data\user\savedata`，渲染缓存按分辨率分开存放。

游戏内图形设置菜单已被关闭（Insert / 手柄双摇杆不再唤出），避免与移植层配置冲突。

---

## 使用 / Quick Start

1. 把对应 zip 完整解压到**新的可写目录**（例如 `D:\DmC-H120-v0.3.1`），不要在压缩包里直接运行，也不要解压进游戏目录。
2. 双击 `DmC-Launcher.exe`。
3. 选择包含 `eboot.bin` 和 `DevilGame` 的完整游戏目录（或点「选 PKG」导入本体 PKG，补丁 / DLC 可一起多选；DLC 版也可在「版本与 DLC」中单独导入或追加）：

   ```
   <game dir>/
   ├── eboot.bin
   ├── sce_module/
   ├── sce_sys/
   ├── Binaries/
   └── DevilGame/
   ```

   只支持**已解密**的本地文件；首次导入 PKG 需要解包整个游戏，请预留至少与 PKG 相近的可用空间。
4. 选择「游戏语言」（原版 / 简体中文）与「中文战斗 HUD」「原字形增强」，以及渲染尺寸、帧率上限、画面风格、FSR / 锐化、高帧率适配等；键位可在底部「键位设置」调整。
5. 点「启动游戏」。简体中文需要**可写的 NTFS 游戏目录（支持硬链接）**；若卡加载，先关闭「中文战斗 HUD」复测，必要时切回「原版」。
6. 环境建议：Windows 10/11 x64、支持 Vulkan 1.3 的显卡与较新驱动。无需另装 Python。

更完整的说明见 [RELEASE-v0.3.1.md](RELEASE-v0.3.1.md) 与发行包内 `README.txt`、`KBM.txt`。

---

## 从源码构建 / Build from Source

以 v0.2.9 源码（`DmC-H120-v0.2.9-source.zip`，或 [v0.2.9 发行包](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9) 所附源码）为基线：

1. 按顺序应用 `H120-S1.patch`、`H120-S1-T1.patch`、`H120-S1-T2.patch`、`H120-S1-T3.patch`、`T4-CHS10.patch`；
2. 用 `H120-v0.3.1-source.zip` 中的 `src/runtime_pad.c` 替换端口同名文件；
3. 按 `BUILD.md` 准备工具链（Windows x64 + MSYS2 MinGW64、CMake、Ninja、Python 3.11+），将对应变体 `H120-v0.3.1-source.zip` 中 `launcher/` 目录内容放到启动器源目录，使用 `build-v03.cmd` 构建；
4. 保留本版 `data/texture-table.txt` 与输入配置（`data/controls.ini`、`data/keyboard.ini`、`data/mouse.ini`）。

---

## 已知限制 / Known Limitations

- 未验证全流程稳定达到所选帧率；长时间游玩掉帧原因仍在排查。
- 首次编译与场景切换可能停顿；F10 采集时可能短暂卡顿。
- 部分遮挡、阴影重叠、贴图仍可能出现异常（可尝试开关 S1 或切换回原版画面风格对比）。
- 需要独立挂载容器的 DLC 数据未必能被端口加载。
- 中文模式：17 个敌方资源包中的 33 条反击提示保留原文；字体或资源不匹配时会回退原版。
- 不支持联网服务；仅 Windows x64 有打包支持。

---

## 参与 / Contributing

- **日常游玩问题、Bug 与兼容性反馈**：请优先到 **B 站视频评论区留言** → https://www.bilibili.com/video/BV1ugCDzDEA7/
- GitHub Issue 适合源码、构建、补丁相关问题；请附：显卡型号与驱动版本、Windows 版本、所选变体 / 分辨率 / 帧率 / 画面风格、`data/logs/` 相关片段（上传前请自行检查是否含本机路径）。
- 提交 PR 前请确保 `port/tests/` 通过，并保持上游 GPL-2.0 署名完整。
- **不要**在 Issue/PR 里上传游戏文件、密钥、完整日志中的绝对路径或存档。

---

## 署名 / Credits

本项目站在下列开源工作的肩膀上，全部保留其原始署名与许可证：

- [shadPS4](https://github.com/shadps4-emu/shadPS4) — PS4 模拟器核心（GPL-2.0）
- [quinaaa/DmC-PC](https://github.com/quinaaa) — DmC PC 移植基础
- **bbport** — Bloodborne PC 移植层，提供大量 Vulkan / 呈现 / 分辨率方案
- **SacredFire** — 移植参考实现与补丁集
- [SeregonWar/ShadPKG](https://github.com/seregonwar/ShadPKG) — PKG 解包（MIT）
- **墨盒 Mo_MoHe 团队** — 简体中文原汉化（CHS 10 在此基础上适配集成）
- [FSR-Vulkan](https://github.com/FireBurn/FSR-Vulkan) — 通用超分后端
- [imgui](https://github.com/ocornut/imgui)、[magic_enum](https://github.com/Neargye/magic_enum)、
  [miniz](https://github.com/richgel999/miniz)、[xbyak](https://github.com/herumi/xbyak)、
  [LibAtrac9](https://github.com/Thealexbarney/LibAtrac9)

完整清单与许可证文本见 [THIRD-PARTY.md](THIRD-PARTY.md) 与发行包内 `THIRD-PARTY.txt`。

---

## 历史版本 / Previous Releases

- [v0.3.1 · CHS 10 · T4](https://github.com/Baishantao/DmC-H120/releases/tag/v0.3.1) — [RELEASE-v0.3.1.md](RELEASE-v0.3.1.md)
- [v0.2.9 · 全屏尺寸版](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9) — [RELEASE-v0.2.9.md](RELEASE-v0.2.9.md)

---

## 免责声明 / Disclaimer

本项目为**非官方、非商业**的爱好者技术实验，与 Capcom、Ninja Theory、Sony Interactive
Entertainment 无任何隶属或授权关系。DmC: Devil May Cry 及其全部素材版权归其各自权利人所有。

本项目以 GPL-2.0 发布的是**移植层与启动器源代码**，不授予任何游戏内容的任何权利。使用者需自行
确保其所持游戏副本来源合法，并自行承担使用风险。

*DmC is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom,
Ninja Theory, or Sony Interactive Entertainment.*
