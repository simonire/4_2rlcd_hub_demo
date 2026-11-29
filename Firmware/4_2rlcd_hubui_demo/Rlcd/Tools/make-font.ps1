$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$chars = ' 总览速率设置链路端口合计下传上传无已连接行协商状态待入通道数量引脚分配信号控制器未功能预留只读外设备卡网板载内部扩展台—·↓↑/.-0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'
$font = New-Object Drawing.Font('Microsoft YaHei',18,[Drawing.FontStyle]::Bold,[Drawing.GraphicsUnit]::Pixel)
$fmt = [Drawing.StringFormat]::GenericTypographic.Clone()
$fmt.FormatFlags = $fmt.FormatFlags -bor [Drawing.StringFormatFlags]::MeasureTrailingSpaces
$glyphs = @()
$minY = 30; $maxY = 0
foreach ($ch in ($chars.ToCharArray() | Sort-Object -Unique)) {
    $bmp = New-Object Drawing.Bitmap(32,32)
    $g = [Drawing.Graphics]::FromImage($bmp)
    $g.Clear([Drawing.Color]::White)
    $g.TextRenderingHint = [Drawing.Text.TextRenderingHint]::AntiAliasGridFit
    $advance = [int][Math]::Ceiling($g.MeasureString([string]$ch,$font,100,$fmt).Width)
    $g.DrawString([string]$ch,$font,[Drawing.Brushes]::Black,0,0,$fmt)
    for ($y=0;$y -lt 32;$y++) { for ($x=0;$x -lt 32;$x++) {
        if ($bmp.GetPixel($x,$y).R -lt 160) { $minY=[Math]::Min($minY,$y); $maxY=[Math]::Max($maxY,$y) }
    }}
    $glyphs += @{Code=[int]$ch; Width=$advance; Image=$bmp}
    $g.Dispose()
}
if (($maxY-$minY+1) -gt 20) { throw "Ink height exceeds 20: $minY..$maxY" }
$lines = [Collections.Generic.List[string]]::new()
$lines.Add('/* Generated 18px bold monochrome subset; see make-font.ps1. */')
$lines.Add('#include "rlcd_font.h"')
$lines.Add('#if !RLCD_FONT_ALIBABA')
$lines.Add('const RlcdGlyph rlcd_glyphs[] = {')
foreach ($glyph in $glyphs) {
    $rows = @()
    for ($y=0;$y -lt 20;$y++) {
        [uint32]$bits=0
        for ($x=0;$x -lt 24;$x++) {
            if ($glyph.Image.GetPixel($x,$y+$minY).R -lt 160) { $bits = $bits -bor (1 -shl $x) }
        }
        $rows += ('0x{0:X6}U' -f $bits)
    }
    $lines.Add(('    {{0x{0:X}U,{1},{{{2}}}}},' -f $glyph.Code,$glyph.Width,($rows -join ',')))
    $glyph.Image.Dispose()
}
$lines.Add('};')
$lines.Add('const unsigned rlcd_glyph_count = sizeof(rlcd_glyphs)/sizeof(rlcd_glyphs[0]);')
$lines.Add('#endif')
[IO.File]::WriteAllLines((Join-Path $PSScriptRoot 'rlcd_font.c'),$lines,[Text.UTF8Encoding]::new($false))
$font.Dispose(); $fmt.Dispose()
Write-Output "Generated $($glyphs.Count) glyphs, ink y=$minY..$maxY"
