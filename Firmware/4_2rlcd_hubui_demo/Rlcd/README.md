# CH585M / ST7305 Hub UI Demo

基于用户提供的《CH637_4.2寸_RLCD_ST7305_UI学习说明》实现实体屏幕 Demo。
这是模拟数据界面，不是 CH637 通信驱动：不读取 Hub/PD 控制器、不写 EEPROM。

## 工程结构

```text
Board/                    CH585 SDK、启动文件、链接脚本
User/main.c               系统及屏幕初始化、约 1 秒的主循环
Rlcd/st7305.c/.h           OSPTEK ST7305 驱动移植、15,000 字节帧缓存
Rlcd/rlcd_demo.c/.h        三页绘制、模拟数据、轮播和场景接口
Rlcd/rlcd_font.c/.h        18 px 中文/ASCII 单色字库子集（Flash 常量）
Rlcd/board_touch_reserved.*  触摸空接口
Rlcd/Tools/make-font.ps1   字库生成工具（PowerShell 7 / Windows）
```

## 使用

使用 MounRiver Studio 打开原工程，Clean 后 Build，下载 CH585M。
无需额外 GUI 库或动态内存；新增 C 文件由现有递归 sourcePath 编译。
上电进入总览，默认典型连接（P5 断开），约每 6 秒切换：总览 → 速率 → 设置。
速率每秒更新，模拟正弦波动 ±2.5%，单位 MiB/s、两位小数。
主循环使用阻塞延时，所以周期包含绘图和 SPI 传输时间，不是精密计时器。
只在速率变化或切页/切场景时刷新；每次刷新传输整帧，不等待 TE。

### 页面适配

- 400×300 横屏，内边距 12 px；上方共享页头、连接数、页码指示。
- 总览保留 P1–P7 固定位置；按用户最新要求，每卡三行显示编号/接口图标/协议、接口类型、设备用途。
  P1/P4/P5 为 Type-A，P2 为 SD 读卡器，P3 为 Type-C，P6 为 RJ45 网卡，P7 为板载内部设备。
  接口图标为代码绘制的单色示意，不是品牌商标。未识别具体型号的外接口标“外接设备”，不虚构设备描述符。
  断开显示虚线边框、协议破折号及“未连接”，仍保留接口类型和图标。
  这些名称来自板级拓扑配置 `ports[]`，不代表已经读取 USB 设备信息。
- 速率只显示已连接端口；顶部复用第一页的“编号＋接口图标＋U2/U3”标题行，
  下方两行将接口/设备文字替换为下传、上传速率，单位 MiB/s。
  UP 为各下行端口求和，并非独立上行实测。
- 黑白屏无法复现网页灰色和橙色：用白底黑边卡片、箭头、虚线保留区分。
- 设置页仅显示 DP Alt Mode 的只读占位；没有编造寄存器或协商状态。
- 网页外部控件、鼠标浮层、HTML iframe 均不属于 MCU Demo。
- 字库来自本机 Microsoft YaHei 18 px Bold 栅格化（近似网页 600 字重）。
  字体字号为 18 px，含升降部的字模存储高度为 20 px，常规行高 24 px。
  若商业发布，请自行核查字体许可，或更换允许嵌入的字体并重新生成。

### 接口（主循环上下文调用，不要在中断里绘屏）

```c
RlcdDemo_SetPage(RLCD_RATES);            // 直接选页并重置轮播计时
RlcdDemo_NextPage();                    // 预留给后续实体按键
RlcdDemo_SetScene(RLCD_ALL_CONNECTED);  // 7 口连接（P5 速率为 0 仍算连接）
RlcdDemo_SetScene(RLCD_DISCONNECTED);   // 0 口连接、合计 0.00
RlcdDemo_SetScene(RLCD_TYPICAL);        // 默认 6 口连接
RlcdDemo_SetAutoCycle(0);               // 停止自动切页
RlcdDemo_SetAnimation(0);               // 停止模拟波动，不影响手动切页
```

实体按键引脚尚未指定，所以不初始化按键 GPIO；触摸仍只预留。
添加新文字时需要更新字体脚本的字符集合，再生成 rlcd_font.c。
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

主机测试使用同一份 rlcd_demo.c 和字库，检查三页 × 三场景，遍历波动相位，
检查绘图越界、速率文本宽度、断开归零、自动切页和暂停。
通过 WCH GCC 交叉编译；主机预览仅证明绘图逻辑，不证明面板实际可读性。
尚需实机验证接线、屏幕方向、SPI 信号及刷新效果；没有执行烧录。
