# DmC H120 — DmC: Devil May Cry Definitive Edition · 高帧率 PC 移植

[![License: GPL-2.0](https://img.shields.io/badge/License-GPL%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey.svg)](#)
[![Status](https://img.shields.io/badge/status-experimental-orange.svg)](#)
[![Latest Release](https://img.shields.io/badge/release-v0.2.9-blue.svg)](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9)

**本项目是开源软件，以 GNU GPL v2.0 许可证发布。源码完全公开，欢迎审查、复刻与提交补丁。**

> **This project is open source, released under the GNU General Public License v2.0.**
> Full source is public. Review, fork and patches are welcome.

基于 [shadPS4](https://github.com/shadps4-emu/shadPS4) 的 Vulkan 图形栈改造，把 PS4 版
DmC: Definitive Edition（欧版 CUSA01022 / 美版 CUSA01013）做成可在 Windows 上以 1080p / 1440p / 4K、
60 或 120 FPS 运行的本地移植版。启动器负责选择 PKG 或游戏目录、调整分辨率 / 帧率 / 画面风格 / FSR 与键位、接管存档路径。

**本项目不包含游戏本体、任何密钥、游戏资源或存档。** 你必须自备已解密、已合法持有的
CUSA01022（欧版）或 CUSA01013（美版）PKG / 游戏目录才能运行。

---

## 最新版本 v0.2.9（2026-12-17）

**下载 / Download**：[GitHub Releases · v0.2.9](https://github.com/Baishantao/DmC-H120/releases/tag/v0.2.9)
（完整发布说明见 [RELEASE-v0.2.9.md](RELEASE-v0.2.9.md)）

| 发行文件 | 说明 |
| --- | --- |
| `DmC-H120-v0.2.9-Windows-x64.zip` | Windows x64 完整便携包，解压即用（仅默认配置，不含个人存档、日志或缓存） |
| `DmC-H120-v0.2.9-source.zip` | v0.2.9 源码快照（GPL-2.0） |
| `RELEASE.md` | 发布说明 |
| `SHA256SUMS.txt` | 以上文件的 SHA-256 校验值 |

### v0.2.9 更新内容

- **适配美版 PKG 资源包**：同时支持欧版（CUSA01022）与美版（CUSA01013）本体 PKG，补丁 / DLC 同区校验。
- **键鼠兼容修复**：解决鼠标视角移动与视角回正的问题；F6 切换转镜转速，F7 切换转镜算法，F8 释放 / 捕获鼠标，可调最低推力与偏移微调。
- **战斗操作增强**：支持按住攻击的同时切换武器，支持蓄力时使用爆箭枪特殊技。
- **键位独立保存 + 重复键检测**：保存后写入 `data\controls.ini`，启动器不会覆盖；键鼠重复绑定会提示并指出占用位置，F5–F9 系统预留不可绑定。
- **外置改键**：启动器底部「键位设置」可改键盘、鼠标（左 / 中 / 右键、侧键 1 / 2、滚轮上 / 下）与手柄；每格最多 3 个输入，右键清除，手柄可留空并自动释放原位置。
- **手柄 ＋ / − 可改键**：物理 ＋（Options / Start）与 −（Share / Select / Back）均可设置主输入和两个备用输入；无触摸板手柄可用 ＋ 和 − 同按模拟触摸板右侧；手柄页可一键设置「＋ 枪械特殊技」「− 魔化」。
- **屏幕尺寸适配**：全屏与窗口化均可选 16:9、16:10、21:9，默认跟随渲染档位；窗口尺寸独立于渲染分辨率，保持原始画面比例。
- **FSR 与锐化**：FSR 关闭 / 质量 / 均衡 / 性能，锐化 关闭 / 弱 / 标准 / 强（对应强度 0 / 0.15 / 0.30 / 0.60）；FSR 选「关闭」时锐化自动置灰。
- **改进资源包适配**：补丁按 `APP_VER` 升序套用、不再静默降级，补丁套用后自动重铺此前套用过的 DLC，同一个包只套用一次。
- **高帧率适配**：解除游戏自带的 70 FPS 帧率上限，解决部分因场景改变导致的固定掉帧问题，游玩体验更稳定；120 FPS 下默认勾选，60 FPS 下自动取消置灰。

> **注意事项**：初次游玩进入关卡后**一定要退出重进**；移植层会自动开启异步着色，可减少贴图问题的概率。
> 首次进入场景 / 编译着色器可能较慢；换版本前先备份 `data\user\savedata`，不要把存档、日志、缓存或 `data\out` 打包上传。

### 问题反馈 / 留言

遇到问题、Bug、兼容性异常或有使用建议，请到 **B 站视频评论区留言**：

**https://www.bilibili.com/video/BV1ugCDzDEA7/**
（视频：《【新鬼泣决定版】反编译 已在github开源发布 附使用教学》）

留言时请尽量附上：显卡型号与驱动版本、Windows 版本、启动器所选分辨率 / 帧率上限 / 画面风格 / FSR、问题现象与复现步骤；日志请只截取相关片段，**不要**上传完整日志（可能含本机绝对路径）、游戏文件、密钥或存档。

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

- **分辨率与帧率**：1920×1080 / 2560×1440 / 3840×2160，均可搭配 60 或 120 FPS 上限；全屏与窗口化均可选 16:9 / 16:10 / 21:9。
- **高帧率适配**：解除游戏自带的 70 FPS 帧率上限（第四章等重场景不再被压到约 67 FPS），减少场景切换引起的固定掉帧。
- **三档画面风格**
  - `原版` — 保留原始后处理混合（默认）。
  - `均衡` — 柔化图层贡献减半；4K 下相关辅助目标提升至 2560×1440。
  - `清晰` — 跳过该层混合，保留抗锯齿与辉光。
- **FSR 与锐化**：FSR 关闭 / 质量 / 均衡 / 性能；锐化 关闭 / 弱 / 标准 / 强（0 / 0.15 / 0.30 / 0.60），走端口的 TAA 锐化 compute 通道。
- **键鼠与手柄改键**：启动器底部「键位设置」支持外置改键并独立保存到 `data\controls.ini`，启动器不会覆盖；键鼠重复绑定检测，手柄支持物理 ＋ / − 映射与组合技一键设置。
- **PKG 导入**：支持「选 PKG」直接导入欧版（CUSA01022）/ 美版（CUSA01013）本体、升级补丁与 DLC，也可「选目录」使用已解密的完整游戏目录；补丁按 `APP_VER` 升序套用。
- **键鼠体验**：鼠标视角移动与视角回正已适配；F6 切换转镜转速（加速 / 极速 / 原速），F7 切换转镜算法，F8 释放 / 捕获鼠标；可调最低推力与偏移。
- **异步管线编译**：双线程编译 + 按分辨率缓存，减少首次进入场景的卡顿；空缓存首次运行自动同步编译，退出异常后也会先同步编译。
- **帧率诊断**：右上角平滑帧率 / 帧时间显示；可选 F9 性能标记，输出 `data\logs\` 下 timeline.csv。
- **启动器记忆配置**：首次启动为 2560×1440 / 120 FPS / 原版，之后记住上次选择。
- **存档隔离**：所有模式共用 `data\user\savedata`，渲染缓存按分辨率分开存放。

游戏内图形设置菜单已被关闭（Insert / 手柄双摇杆不再唤出），避免与移植层配置冲突。

---

## 使用 / Quick Start

1. 解压发行包到**可写目录**（例如 `D:\DmC-H120`）。不要解压进游戏目录，也不要在压缩包里直接运行。
2. 双击 `DmC-Launcher.exe`。
3. 点「选 PKG」选择本体 PKG（欧版 CUSA01022 / 美版 CUSA01013，需要补丁或 DLC 时可在同一对话框一起多选），或点「选目录」选择已解密的完整游戏目录：

   ```
   <game dir>/
   ├── eboot.bin
   ├── sce_module/
   ├── sce_sys/
   ├── Binaries/
   └── DevilGame/
   ```

   只复制一个 `eboot.bin` 无法运行；只支持**已解密**的本地文件。首次导入 PKG 需要解包整个游戏，请预留至少与 PKG 相近的可用空间。
4. 点击底部「键位设置」按需调整键鼠 / 手柄（不改则使用默认键位）；选择分辨率、帧率上限、画面风格、FSR / 锐化与高帧率适配。
5. 点「启动游戏」。**初次游玩进入关卡后一定要退出重进**（移植层会自动开启异步着色，减少贴图问题概率）。
6. 环境建议：Windows 10/11 x64、支持 Vulkan 1.3 的显卡与较新驱动。无需另装 Python。

更完整的说明（PKG / 补丁 / DLC、键位、FSR、诊断、高级参数 `data\advanced.ini`）见 [RELEASE-v0.2.9.md](RELEASE-v0.2.9.md)
与发行包内 `README.txt`、`KBM.txt`。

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
├── launcher.py            # 启动器主体（选 PKG/目录、配置、拉起移植层）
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
- DLC 只按内容登记并铺开文件；需要独立挂载容器的 DLC 数据未必能被端口加载。
- 不支持联网服务。
- 仅 Windows x64 有打包支持，Linux 构建可用但没有官方发行包。

---

## 参与 / Contributing

- **日常游玩问题、Bug 与兼容性反馈**：请优先到 **B 站视频评论区留言** → https://www.bilibili.com/video/BV1ugCDzDEA7/
- GitHub Issue 适合源码、构建、补丁相关问题；请附：显卡型号与驱动版本、Windows 版本、所选分辨率 / 帧率、`data/logs/` 相关日志片段（上传前请自行检查是否含本机路径）。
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
