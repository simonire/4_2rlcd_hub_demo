# CH637 Bitmap UI Subset

默认字库由官方 BDF 原生像素生成，无缩放、抗锯齿或矢量栅格化：

- 主标签/标题：GNU Unifont 17.0.05，16px。
- 端口编号、U2/U3、速率数字和连接计数：Fusion Pixel 2026.11.10 简体等宽版，12px。
- MiB/s：Fusion Pixel 同版本，8px。

运行 `./regenerate.ps1` 重新生成 `../rlcd_font_bitmap.c`，修改字符集合见 `generator.c`。
生成器发现缺字或像素溢出会报错。`Sources` 中的 BDF 未修改，字体来源和完整许可证见 `LICENSES`。
Fusion 官方来源：https://github.com/TakWolf/fusion-pixel-font/releases/tag/2026.11.10

生成后的子集名为 CH637 Bitmap UI Subset，采用 OFL-1.1；需保留上游版权与许可。
字模只包含 UI 使用的字符，不是完整中文字库。新增动态设备名称时需要扩充字符集合。
