$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$sheet=[Drawing.Bitmap]::new(816,924)
$g=[Drawing.Graphics]::FromImage($sheet)
$g.Clear([Drawing.Color]::LightGray)
for($s=0;$s -lt 3;$s++) { for($p=0;$p -lt 2;$p++) {
    $bytes=[IO.File]::ReadAllBytes((Join-Path $PSScriptRoot "scene$s-page$p.ppm"))
    $offset=15
    $bmp=[Drawing.Bitmap]::new(400,300)
    for($y=0;$y -lt 300;$y++) { for($x=0;$x -lt 400;$x++) {
        $v=$bytes[$offset+($y*400+$x)*3]
        $bmp.SetPixel($x,$y,[Drawing.Color]::FromArgb($v,$v,$v))
    }}
    $g.DrawImageUnscaled($bmp,8+$p*408,8+$s*308)
    if($s -eq 0) { $bmp.Save((Join-Path $PSScriptRoot "page$p.png")) }
    $bmp.Dispose()
}}
$sheet.Save((Join-Path $PSScriptRoot 'contact.png'))
$g.Dispose();$sheet.Dispose()
