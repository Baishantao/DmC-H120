# 第三方组件与许可 / Third-Party Components and Licenses

本项目的移植层派生自 shadPS4 生态，因此整体以 **GNU GPL v2.0** 发布。以下列出直接依赖的
上游项目及其许可证。所有上游版权声明与许可证文本均予保留。

---

## 1. 派生基础 / Derivative Base

### shadPS4

- 仓库：https://github.com/shadps4-emu/shadPS4
- 用途：PS4 模拟核心（CPU/GPU/HLE 库），本项目的 `port/src`、`port/gpu` 由其派生
- 许可证：**GPL-2.0**
- 说明：本项目对 Vulkan 渲染器、呈现路径、场景分辨率、管线缓存等做了大幅改造

### bbport（Bloodborne PC port 层）

- 用途：Vulkan 呈现器、交换链管理、场景分辨率缩放、GPU 补丁框架的主要来源
- 许可证：**GPL-2.0**
- 文档见 `port/docs/bbport/README.md`

### SacredFire

- 用途：移植参考实现、内存补丁记录、导入日志与分辨率方案
- 许可证：**GPL-2.0**
- 文档见 `port/docs/sacredfire/`

### quinaaa/DmC-PC

- 用途：DmC 专用移植逻辑的起点
- 锁定的上游 commit 与哈希见 `sources-lock.json`

---

## 2. 图形与工具库 / Graphics & Utility Libraries

| 组件 | 仓库 | 许可证 | 引入方式 |
| --- | --- | --- | --- |
| Vulkan-Headers / loader | Khronos | Apache-2.0 | 系统 / 子模块 |
| FSR-Vulkan（UniversalScalers） | https://github.com/FireBurn/FSR-Vulkan | MIT | 子模块 `port/gpu/third_party/fsr-vulkan` |
| Dear ImGui | https://github.com/ocornut/imgui | MIT | 子模块 `port/gpu/third_party/imgui` |
| magic_enum | https://github.com/Neargye/magic_enum | MIT | 子模块 `port/gpu/third_party/magic_enum` |
| miniz | https://github.com/richgel999/miniz | MIT | 子模块 `port/gpu/third_party/miniz` |
| xbyak | https://github.com/herumi/xbyak | BSD-3-Clause | 子模块 `port/gpu/third_party/xbyak` |
| LibAtrac9 | https://github.com/Thealexbarney/LibAtrac9 | MIT | 子模块 `port/third_party/LibAtrac9` |
| half | http://half.sourceforge.net | MIT | 源码内置 `port/gpu/third_party/half` |
| gcn（AMD GCN 解码表） | 见目录内 LICENSE | MIT | 源码内置 `port/gpu/third_party/gcn` |
| stb | https://github.com/nothings/stb | MIT / Public Domain | 源码内置 |
| fmt / {fmt} | https://github.com/fmtlib/fmt | MIT | 子模块 / 包管理 |
| Boost（headers） | https://www.boost.org | BSL-1.0 | 子模块 / 包管理 |
| nlohmann/json | https://github.com/nlohmann/json | MIT | 包管理 |
| zlib / zstd | zlib.net / facebook/zstd | zlib / BSD-3-Clause | 包管理 |

## 3. 运行期依赖 / Runtime Dependencies

| 组件 | 许可证 |
| --- | --- |
| Python 3.x（便携包内嵌解释器） | PSF License |
| SDL3 | zlib License |
| FFmpeg（音视频解码，按需） | LGPL-2.1 / GPL 视构建配置 |
| Vulkan Loader | Apache-2.0 |

---

## 4. 未包含内容 / Not Included

本仓库与发行包**均不包含**：

- 任何 PS4 系统固件、密钥、解密表
- 游戏本体、游戏资源、已解密镜像
- 任何预生成的游戏专属 GPU 表（如 `port/gpu/shim/bbport_gnm_table.inc`，由用户本机生成）
- 个人存档、渲染缓存、运行日志

---

## 5. 许可证文本位置 / License Texts

- 主许可证：根目录 [LICENSE](LICENSE)（GPL-2.0 全文）
- 移植层：`port/LICENSE`
- DLSS 桥接：`port/dlss_bridge/LICENSE.txt`
- FSR 补丁说明：`port/gpu/patches/fsr-vulkan/README.md`
- 其它第三方短许可证：见各子目录内 `LICENSE` / `LICENSE.txt` / 源文件头部声明

若发现遗漏的署名或错误的许可证标注，请提交 Issue，我们会立即修正。
