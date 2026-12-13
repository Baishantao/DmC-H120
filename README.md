# DmC H120 — DmC: Devil May Cry Definitive Edition · 高帧率 PC 移植

[![License: GPL-2.0](https://img.shields.io/badge/License-GPL%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey.svg)](#)
[![Status](https://img.shields.io/badge/status-experimental-orange.svg)](#)

**本项目是开源软件，以 GNU GPL v2.0 许可证发布。源码完全公开，欢迎审查、复刻与提交补丁。**

> **This project is open source, released under the GNU General Public License v2.0.**
> Full source is public. Review, fork and patches are welcome.

基于 [shadPS4](https://github.com/shadps4-emu/shadPS4) 的 Vulkan 图形栈改造，把 PS4 版
DmC: Definitive Edition（CUSA01022）做成可在 Windows 上以 1080p / 1440p / 4K、60 或 120 FPS
运行的本地移植版。启动器负责选择游戏目录、注入分辨率与帧率配置、接管存档路径。

**本项目不包含游戏本体、任何密钥、游戏资源或存档。** 你必须自备已解密、已合法持有的
CUSA01022 游戏目录才能运行。

---

## 开源许可 / License

| 项目 | 内容 |
| --- | --- |
| 许可证 | **GNU General Public License v2.0**（见 [LICENSE](LICENSE)） |
| 源码 | 本仓库即完整源码，无闭源组件 |
| 第三方 | 上游组件署名与许可证见 [THIRD-PARTY.md](THIRD-PARTY.md) |
| 修改分发 | 允许，但衍生作品必须以 GPL-2.0 同样开源并提供源码 |

---

## 功能 / Features

- **分辨率**：1920×1080 / 2560×1440 / 3840×2160，均可搭配 60 或 120 FPS 上限。
- **三档画面风格**
  - `原版` — 保留原始后处理混合。
  - `均衡` — 柔化图层贡献减半；4K 下相关辅助目标提升至 2560×1440。
  - `清晰` — 跳过该层混合，保留抗锯齿与辉光。
- **异步管线编译**：双线程编译 + 按分辨率缓存，减少首次进入场景的卡顿。
- **帧率诊断**：右上角平滑帧率/帧时间显示；可选 F9 性能标记，输出 `data/logs/` 下 timeline.csv。
- **启动器记忆配置**：首次启动 2560×1440 / 120 FPS / 均衡，之后记住上次选择。
- **存档隔离**：所有模式共用 `data/user/savedata`，渲染缓存按分辨率分开存放。

游戏内图形设置菜单已被关闭（Insert / 手柄双摇杆不再唤出），避免与移植层配置冲突。

---

## 使用 / Quick Start

1. 解压发行包到**可写目录**（例如 `D:\DmC-H120`）。不要解压进游戏目录，也不要在压缩包里直接运行。
2. 准备你自己的 CUSA01022 游戏目录，结构大致为：

   ```
   <game dir>/
   ├── eboot.bin
   ├── sce_module/
   ├── sce_sys/
   ├── Binaries/
   └── DevilGame/
   ```

   只复制一个 `eboot.bin` 无法运行。只支持**已解密**的本地文件。
3. 双击 `DmC-Launcher.exe` → 选择目录或直接选 `eboot.bin` → 选分辨率 / 帧率 / 画面风格 → 启动。
4. 环境建议：Windows 10/11 x64、支持 Vulkan 1.3 的显卡与较新驱动。无需另装 Python。

---

## 从源码构建 / Build from Source

需要 Windows x64 + MSYS2（MinGW64 工具链）、CMake、Ninja、Python 3.11+。

```powershell
# 1) 取子模块（上游第三方库）
git submodule update --init --recursive

# 2) 安装 Python 依赖
python -m pip install -r requirements.txt

# 3) 构建（PowerShell）
.\build.ps1

# 或手动用 MSYS2 环境
#   bash port/build.sh
```

构建脚本说明：

| 脚本 | 作用 |
| --- | --- |
| `build.ps1` | Windows 端主构建入口，产出启动器与移植层二进制 |
| `port/build.sh` | MSYS2 / MinGW64 下的 CMake+Ninja 构建 |
| `build_q60.py` | 生成 60/120 FPS 相关的 `q60src` 覆盖层 |
| `assemble.py` | 把二进制、Python 运行时、默认配置组装成便携目录 |
| `q60_health.py` / `q60_report.py` / `s3report.py` | 构建期自检与报告 |

详细构建步骤见 [BUILD.md](BUILD.md)，移植层说明见 [port/README.md](port/README.md)
与 [port/docs/](port/docs/)。

---

## 仓库结构 / Layout

```
.
├── launcher.py            # 启动器主体（选目录、配置、拉起移植层）
├── defaults.py            # 默认分辨率 / 帧率 / 画质预设
├── assemble.py            # 便携包组装
├── build.ps1 / build.sh   # 构建入口
├── build_q60.py           # 帧率覆盖层生成
├── q60src/                # 60/120 FPS 与分辨率注入的 C++ 覆盖源
├── s3src/                 # 管线缓存序列化补丁
├── Q60.patch              # 对移植层的补丁集
├── port/                  # shadPS4 派生的移植层（核心）
│   ├── src/               # 模拟器核心
│   ├── gpu/               # Vulkan 渲染器、着色器、上游补丁
│   ├── dmc/               # DmC 专用移植逻辑与内存补丁
│   ├── dlss_bridge/       # 可选 DLSS 桥接
│   ├── docs/              # 开发日志、方案文档
│   └── tests/             # 单元测试
├── requirements.txt
├── packages.lock          # 依赖版本锁定
└── sources-lock.json      # 上游仓库 commit + sha256 锁定
```

---

## 已知限制 / Known Limitations

- 未验证全流程稳定达到所选帧率；长时间游玩掉帧原因仍在排查。
- 首次编译与场景切换可能停顿，部分绘制可能短暂缺失。
- 部分遮挡、阴影重叠、贴图可能出现异常。
- 不支持联网服务。
- 仅 Windows x64 有打包支持，Linux 构建可用但没有官方发行包。

---

## 参与 / Contributing

- 提 Issue 请附：显卡型号与驱动版本、Windows 版本、所选分辨率/帧率、`data/logs/` 相关日志片段。
- 提交 PR 前请确保 `port/tests/` 通过，并保持上游 GPL-2.0 署名完整。
- **不要**在 Issue/PR 里上传游戏文件、密钥、完整日志中的绝对路径或存档。

---

## 署名 / Credits

本项目站在下列开源工作的肩膀上，全部保留其原始署名与许可证：

- [shadPS4](https://github.com/shadps4-emu/shadPS4) — PS4 模拟器核心（GPL-2.0）
- [quinaaa/DmC-PC](https://github.com/quinaaa) — DmC PC 移植基础
- **bbport** — Bloodborne PC 移植层，提供大量 Vulkan / 呈现 / 分辨率方案
- **SacredFire** — 移植参考实现与补丁集
- [FSR-Vulkan](https://github.com/FireBurn/FSR-Vulkan) — 通用超分后端
- [imgui](https://github.com/ocornut/imgui)、[magic_enum](https://github.com/Neargye/magic_enum)、
  [miniz](https://github.com/richgel999/miniz)、[xbyak](https://github.com/herumi/xbyak)、
  [LibAtrac9](https://github.com/Thealexbarney/LibAtrac9)

完整清单与许可证文本见 [THIRD-PARTY.md](THIRD-PARTY.md)。

---

## 免责声明 / Disclaimer

本项目为**非官方、非商业**的爱好者技术实验，与 Capcom、Ninja Theory、Sony Interactive
Entertainment 无任何隶属或授权关系。DmC: Devil May Cry 及其全部素材版权归其各自权利人所有。

本项目以 GPL-2.0 发布的是**移植层源代码**，不授予任何游戏内容的任何权利。使用者需自行
确保其所持游戏副本来源合法，并自行承担使用风险。

*DmC is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom,
Ninja Theory, or Sony Interactive Entertainment.*
