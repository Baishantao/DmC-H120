# DmC H120 v0.2.0  ·  2026-12-14

本目录对应 Windows x64 便携版。项目修改按 GPL-2.0-or-later 提供，各依赖保留原许可证。第三方库和组件的许可证、包名及来源见二进制包内的 licenses 与 THIRD-PARTY.txt。

## 构建

将源码单独解压到短且不含空格的路径，如 D:\q60src。使用 Windows x64、Python 3.14（含 Tcl/Tk 和 py 启动器）和 MSYS2 CLANG64。安装 port/packaging/windows/README.md 所述工具、CMake、Ninja 及依赖，原构建环境版本见 packages.lock。无需手动拉取子模块或准备游戏文件。

在全新的源码目录用 PowerShell 运行 .\build.ps1 -MSYS2 C:\msys64 。脚本会在本目录建立 Python 虚拟环境并从 pip 安装 requirements.txt 的打包依赖。产物在 dist\DmC-Launcher。不要把输出目录指向现用游戏目录。重建前请用新目录，PyInstaller 会重新创建其输出目录。

可用 DmC-Launcher.exe --check "D:\MyDump" 检查自己提供的完整 CUSA01022 目录。它初始化隐藏窗口，在便携包 data\out 下准备文件并列出导入表，退出码 0 表示命令执行成功。测试后的 data 目录属于使用者，切勿分发。bin\sacredfire.exe --vulkan-only 可独立检查 Vulkan。发布时同时提供对应源码、第三方许可证、包版本和来源。此归档不包含 MSYS2 工具链及第三方动态库的完整源码。

## 来源及修改

- port/ 是 quinaaa/DmC-PC 的本地构建树，基线 d055b0fde7b625d2242e71bb0871ea11f388f4d7，含构建依赖、上游许可和原文档。https://github.com/quinaaa/DmC-PC 。sources-lock.json 记录本地上游归档版本。未使用的其他游戏图标、宣传图及补丁不随包分发，资源图标替换为启动器图标。上游文档中的下载、版本、路径和运行方法仅作历史参考。
- build_q60.py 复用 MSYS2 Ninja 生成的编译命令，在独立目录编译 q60src/ 和 s3src/ 的 11 个编译单元及 3 个头文件覆盖层，链接时优先采用这些对象。Q60.patch 记录相对 port/ 的渲染改动，无需再手动套用。q60.rc 保留上游 Windows 清单，使用由上游 make_dmc_portable.py 绘制的通用三角图标。
- 2026-12-13 修改覆盖 Vulkan 主场景与后处理的尺寸传递、局部阴影处理、图形管线本地缓存、全屏刷新率、上屏计时和帧节奏。launcher.py、defaults.py、symbols.py、assemble.py 和配套 Python 模块负责中文启动器、离线准备、诊断与打包。系统接口名称使用 shadPS4 的公开符号名称和 port/src/import_names.inc，按名称索引整理为精简的离线映射，不含游戏代码或地址。
- 项目沿用 bbport、SacredFire、GetLostIn/CTR-NitroFueled-PC、Supermedo/bloodborne_pc 及 shadPS4 的工作。游戏商标归各权利人所有。

## 0.2.0

保留 Q60 内部构建目录名。新增 4K、帧率选择、异步管线和三种画面风格，关闭游戏内图形设置菜单。q60src/quality.h 在首次编译与缓存加载时调整已知合成着色器的混合权重，缓存保留原始模块。Q60.patch 需与该头文件一起阅读。均衡模式仅在 4K 下调整对应效果层尺寸与视口。此版本不内置游戏着色器。

--check 在游戏目录后可选填分辨率、帧率和画面风格，例如 3840x2160 120 balanced。可选 original、balanced、clear。