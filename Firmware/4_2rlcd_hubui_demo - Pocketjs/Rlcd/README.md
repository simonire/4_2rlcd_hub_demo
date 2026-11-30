# CH585M / ST7305 Hub UI Demo

基于用户提供的《CH637_4.2寸_RLCD_ST7305_UI学习说明》实现实体屏幕 Demo。
这是模拟数据界面，不是 CH637 通信驱动：不读取 Hub/PD 控制器、不写 EEPROM。

## 工程结构

```text
Board/                    CH585 SDK、启动文件、链接脚本
User/main.c               系统及屏幕初始化、约 1 秒的主循环
Rlcd/st7305.c/.h           OSPTEK ST7305 驱动移植、15,000 字节帧缓存
Rlcd/rlcd_demo.c/.h        合并状态台、设置页、模拟数据和场景接口
Rlcd/rlcd_font.c/.h        18 px 中文/ASCII 单色字库子集（Flash 常量）
Rlcd/rlcd_small_font.c     15 px 速率、9 px MiB/s 单位字模
Rlcd/rlcd_font_alibaba.c   默认：阿里巴巴普惠体 Medium，18/15/9 px 子集
Rlcd/board_touch_reserved.*  触摸空接口
Rlcd/Tools/make-font.ps1   字库生成工具（PowerShell 7 / Windows）
Rlcd/Tools/make-small-font.ps1  小字号字库生成工具
Rlcd/Tools/make-alibaba-font.ps1  普惠体生成工具，支持 -FontPath 指定 TTF
```

## 使用

使用 MounRiver Studio 打开原工程，Clean 后 Build，下载 CH585M。
无需额外 GUI 库或动态内存；新增 C 文件由现有递归 sourcePath 编译。
上电进入 CH637 Hub 状态台，默认典型连接（P5 断开）。
原总览和速率页已合并；约每 6 秒在状态台和设置页之间切换。
速率每秒更新，模拟正弦波动 ±2.5%，单位 MiB/s、两位小数。
主循环使用阻塞延时，所以周期包含绘图和 SPI 传输时间，不是精密计时器。
只在速率变化或切页/切场景时刷新；每次刷新传输整帧，不等待 TE。

### 页面适配

- 400×300 横屏，内边距 12 px；上方共享页头、连接数、页码指示。
- 状态台按最新纵向版排列：第一排 P1/P3/P7/P2，第二排 P5/P4/P7/P6。
  P7 独占第三列，88×184 px，内部两个 U2 子设备上下排列；P4 位于第二列下方。
  P2 SD 卡与 P6 ETH 独占最右列；P1 是扩展 USB-C（显示“扩展C”），P3 Type-C，P4/P5 USB-A。
- 外部端口每卡显示编号/图标/协议、接口名称、下传、上传；单位均为 MiB/s。
  未连接时协议显示“- -”，完全隐藏上下行箭头、数字和单位，保留卡片位置与虚线边框。
  数字右对齐、单位固定列；顶部不再显示“下传/上传”说明。
- P7 是板载 CH334，不绘制速率；内部两个等宽矩形分别显示耳机图标和 USB 图标，各标 U2。
  内部子设备用于模拟 USB2.0 音频与屏幕触摸 HID，尚无独立子设备连接检测。
  全断开场景中 P7 和两个子设备均显示“- -”。
  P7 外框半径 14 px、内框 6 px、外侧和底部内缩 8 px，底部对应圆角同心。
- 图标和名称来自板级配置，不代表已读取 USB 描述符。UP 速率仍为所有已连接端口求和，
  包含 P7 的模拟流量，并非独立上行实测；P7 隐藏速率不影响合计。
- 黑白屏无法复现网页灰色和橙色：用白底黑边卡片、箭头、虚线保留区分。
- 设置页仅显示 DP Alt Mode 的只读占位；没有编造寄存器或协商状态。
- 网页外部控件、鼠标浮层、HTML iframe 均不属于 MCU Demo。
- 默认字库已替换为本机“阿里巴巴普惠体 M”（Medium TTF），不做人工加粗。
  主文字 18 px、速率 15 px、单位 9 px，均为单色 Flash 常量，无需运行时加载 TTF。
  原 Microsoft YaHei 字库保留为备用：`rlcd_font.h` 中 `RLCD_FONT_ALIBABA=1` 选普惠体，
  改为 `0` 选原字库，也可在所有源文件的编译选项中统一定义该宏。切换后 Clean / Build。
  未选字库经条件编译排除，不会同时占用两份字库的 Flash。
  字体字号为 18 px，含升降部的字模存储高度为 20 px，常规行高 24 px。
  按确认预览新增 15 px 数字与 9 px 单位字模；实机上须检查小单位字样的可读性。
  若商业发布，请自行核查字体许可，或更换允许嵌入的字体并重新生成。

### 接口（主循环上下文调用，不要在中断里绘屏）

```c
RlcdDemo_SetPage(RLCD_OVERVIEW);         // 合并状态台；RLCD_RATES 保留为同值别名
RlcdDemo_SetPage(RLCD_SETTINGS);         // DP 只读设置页
RlcdDemo_NextPage();                    // 预留给后续实体按键
RlcdDemo_SetScene(RLCD_ALL_CONNECTED);  // 7 口连接（P5 速率为 0 仍算连接）
RlcdDemo_SetScene(RLCD_DISCONNECTED);   // 0 口连接、合计 0.00
RlcdDemo_SetScene(RLCD_TYPICAL);        // 默认 6 口连接
RlcdDemo_SetAutoCycle(0);               // 停止自动切页
RlcdDemo_SetAnimation(0);               // 停止模拟波动，不影响手动切页
```

实体按键引脚尚未指定，所以不初始化按键 GPIO；触摸仍只预留。
添加新文字时需要更新对应字体脚本的字符集合，再生成该套字库 C 文件。
普惠体脚本调用示例：`./make-alibaba-font.ps1 -FontPath 'D:/Fonts/ALIBABA_PUHUITI_MEDIUM.TTF'`。
工具脚本默认在脚本所在目录生成 C 文件，移回 Rlcd/ 后编译；勿重复保留两份。

## 接线及驱动

| 信号 | CH585M |
|---|---|
| TE | PA1（输入，仅预留读取） |
| CS | PA12 |
| DC | PA10 |
| RST | PA2 |
| SDA / MOSI | PA14 / SPI0 |
| SCL / SCK | PA13 / SPI0 |

SPI0：Mode 0、MSB first、SYSCLK/4。当前 SDK 默认 SYSCLK 为 62.4 MHz，
因此理论 SPI 为 15.6 MHz（如修改时钟，SPI 频率随之变化）。
FIFO 发送结束后额外等待 RB_SPI_FREE，再拉高 CS，避免最后一字节移位未完成。
驱动基础来源：https://github.com/osptek/display-rlcd-4.2inch-300x400

## 验证边界

主机测试使用同一份 rlcd_demo.c 和字库，检查两页 × 三场景和 48 帧动态更新，
检查绘图越界、速率文本宽度、断开速率区域空白、中文字模、两页轮播和暂停。
通过 WCH GCC 交叉编译；主机预览仅证明绘图逻辑，不证明面板实际可读性。
尚需实机验证接线、屏幕方向、SPI 信号及刷新效果；没有执行烧录。
