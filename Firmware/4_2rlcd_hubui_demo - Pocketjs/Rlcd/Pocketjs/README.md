# CH585M + PocketJS 原生核心实验移植

## 当前范围

已迁移原 CH637 状态台和设置页，采用混合原生方案，而非完整 PocketJS 平台移植。
使用真正的 PocketJS 0.17.0 `pocketjs-core`（Rust no_std + alloc）创建 8 个复用节点、计算卡片布局，
通过 `layout_of` 交给专用 C 绘制层。文字、图标、圆角和数据状态仍由原 C UI 管理，
不走 PocketJS DrawList/纹理/字体系统；并不是把整个 UI 重写成 Rust 或 TSX。
复用现有 ST7305 400×300 单色缓冲。未运行 QuickJS，未执行 JS/TS，
**尚未接入 MicroTS 的 TSX→Rust AOT 编译流程**。

烧录后预期：默认进入 CH637 Hub 状态台，6 秒切换设置页；模拟速率每秒更新。
P7 第三列竖排，P4 第二列下方；P2/P6 最右列。默认使用 Unifont 16px 主标签、Fusion 12px 数据和 Fusion 8px 单位，
P7 音频/USB 子设备、MiB/s 单位；断开显示“- -”且隐藏速率，P7 无速率。
数据仍全部模拟，不读取 CH637/CH334/PD 寄存器；触摸仅预留。

## 文件与构建

- `src/lib.rs`：Rust/C ABI、状态台/设置页卡片几何、8 个原生布局节点。
- `pocket_ui.h`：布局输出 ABI，坐标与尺寸使用 32 位整数。
- `rlcd_demo.c`：适配后的单色绘制和模拟数据；从原生核心取得顶层卡片位置。
- `rlcd_font_bitmap.c`、`rlcd_font.h`：唯一默认字库，原生16/12/8点阵，旧字体切换宏已移除。
- `Fonts`：BDF 源文件、许可证、子集生成器与重建脚本；详见其中 README。
- `pocket_port.c`：48 KiB 可回收堆、峰值统计和故障显示。
- `lib/libch585_pocket_native.a`：已交叉编译的 RV32IMC/ILP32 原生核心。
- `vendor/pocketjs`：所需上游 crate 源码、MIT 许可与来源 SHA256。
- `vendor/crates`、`Cargo.lock`：锁定的第三方依赖及其许可证。
- `host/ui_test.c`、`host-test.ps1`：3 场景×2 页面、布局/字体/状态规则与1002次切页无增长测试。
- `build.ps1`：WCH GCC 编译与链接；输出 `build/pocket-native.elf/.hex/.map`。

在本目录执行：

```powershell
./build.ps1
# 修改 Rust 后（需 Rust 1.93.0 + riscv32imc-unknown-none-elf）：
./build.ps1 -RebuildRust
# 项目迁移后可指定位置：
./build.ps1 -Project '新的工程绝对路径'
```

MRS `.cproject` 已添加静态库搜索路径、`ch585_pocket_native` 和 `m`，排除 vendor、host、target、build、Fonts（主机字库生成器）。
原 `Rlcd/rlcd_demo.c` 保留但排除编译，实际编译 `Rlcd/Pocketjs/rlcd_demo.c`，避免重复符号。
刷新工程后 Clean/Rebuild；MRS 使用已附带的库，不自动编译 Rust。修改 Rust 必须先执行 `-RebuildRust`。
命令行使用 MRS 附带 GCC15 验证；未在 MRS GUI 中点击构建。工具链路径可在脚本中调整。

## 当前验证结果

- RV32IMC 静态库编译、CH585 启动代码与 ST7305 驱动链接成功。
- Flash 加载内容约 133,672 字节（130.5 KiB，含 RAM 初始化镜像）。
- RAM 静态结束偏移 78,600 字节（约 76.8 KiB），包含 48 KiB 专用堆、15,000 字节帧缓冲。
- 距 RAM 顶端约 52,472 字节（51.2 KiB）供栈使用；**不是实测栈峰值，也不代表可全用于新功能**。
  反汇编发现原生初始化函数自身约需 33 KiB 栈，因此堆从初试的 64 KiB 降为 48 KiB。
- Windows GNU 主机连续 1002 次切页：堆稳定 21,664 字节、峰值 22,624 字节。
  主机是 64 位，以上动态内存数字不等于 32 位 MCU 上的结果。
- 新字体版通过3个连接场景×2页面、48帧速率动画、原生字宽、字体覆盖与空白区域检查。
  字体已变化，不再要求与原普惠体逐像素相同；布局和状态规则保留。
- 没有实板烧录验证，也未测 SPI 波形、刷新耗时和硬件栈峰值。

## 能力边界与调试

此版是原生布局＋自定义单色绘制，不是通用 DrawList 渲染器，不能直接加载任意上游页面。
仅复用已有字体子集，新增文字需重新生成字库；圆角与嵌套半径保留原来的像素算法。
不分配 RGB565 全屏缓冲，不接入完整软件 raster。绘制每秒全屏 Flush，没有 TE 同步等待。
SPI 与原项目一致：TE PA1、CS PA12、DC PA10、RST PA2、SDA PA14、SCL PA13。

`pocket_native_init/layout` 只允许主循环调用，不可重入、不可从中断调用。
堆最多支持 16 字节对齐、首次适配加相邻空闲块合并；申请失败进入 Rust panic。
调试器查看 `pocket_heap_used`、`pocket_heap_peak`、`pocket_error`。
故障显示顶端 8 像素黑条并停止：1=panic/OOM，4=重复初始化，5=布局入口参数或初始化状态错误。
堆耗尽与 panic 目前未保留细分 Rust 错误文本。

原 Rlcd 状态台源文件保留且排除编译；旧微软雅黑/普惠体字模、切换宏、生成脚本与测试副本已移出目标工程并备份。
`User/main.c` 初始化原生核心后进入适配后的状态台。MRS 请 Clean/Rebuild 清理历史对象文件。
安装时原 main.c 与 .cproject 备份到工作目录下时间戳 backup 文件夹；旧的不带 `- Pocketjs` 的工程未修改。

后续应实板验证状态台刷新与栈余量，再接入真实 Hub 数据；MicroTS AOT 仍是独立后续工作。
