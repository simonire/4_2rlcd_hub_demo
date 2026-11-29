$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$lines=[Collections.Generic.List[string]]::new()
$lines.Add('/* Generated 15px rate / 9px unit font subsets. */')
$lines.Add('#include "rlcd_font.h"')
$lines.Add('#if !RLCD_FONT_ALIBABA')
foreach($config in @(@('rate',15,'0123456789.-'),@('unit',9,'MiB/s'))) {
    $name=$config[0]; $size=[int]$config[1]; $chars=$config[2]
    $style=if($name -eq 'rate'){[Drawing.FontStyle]::Bold}else{[Drawing.FontStyle]::Regular}
    $font=[Drawing.Font]::new('Microsoft YaHei',$size,$style,[Drawing.GraphicsUnit]::Pixel)
    $fmt=[Drawing.StringFormat]::GenericTypographic.Clone()
    $lines.Add("const RlcdGlyph rlcd_${name}_glyphs[] = {")
    foreach($ch in $chars.ToCharArray()) {
        $bmp=[Drawing.Bitmap]::new(24,32); $g=[Drawing.Graphics]::FromImage($bmp)
        $g.Clear([Drawing.Color]::White)
        $g.TextRenderingHint=[Drawing.Text.TextRenderingHint]::SingleBitPerPixelGridFit
        $advance=[int][Math]::Round($g.MeasureString([string]$ch,$font,100,$fmt).Width)
        $g.DrawString([string]$ch,$font,[Drawing.Brushes]::Black,0,0,$fmt)
        $rows=@(); $crop=if($name -eq 'rate'){3}else{2}
        for($y=0;$y -lt 20;$y++) {
            [uint32]$bits=0
            for($x=0;$x -lt 24;$x++) { if($bmp.GetPixel($x,$y+$crop).R -lt 128) { $bits=$bits -bor (1 -shl $x) } }
            $rows+=('0x{0:X6}U' -f $bits)
        }
        $lines.Add(('    {{0x{0:X}U,{1},{{{2}}}}},' -f [int]$ch,$advance,($rows -join ',')))
        $g.Dispose();$bmp.Dispose()
    }
    $lines.Add('};')
    $lines.Add("const unsigned rlcd_${name}_glyph_count=sizeof(rlcd_${name}_glyphs)/sizeof(rlcd_${name}_glyphs[0]);")
    $font.Dispose();$fmt.Dispose()
}
$lines.Add('#endif')
[IO.File]::WriteAllLines((Join-Path $PSScriptRoot 'rlcd_small_font.c'),$lines,[Text.UTF8Encoding]::new($false))
