param([string]$Gcc='C:\Users\Simonire\Documents\mingw64\bin\gcc.exe')
$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
 & $Gcc -O2 generator.c -o generator.exe
 if($LASTEXITCODE) {throw 'Generator compile failed'}
 & ./generator.exe Sources/unifont.bdf Sources/fusion-pixel-12px-monospaced-zh_hans.bdf Sources/fusion-pixel-8px-monospaced-zh_hans.bdf ../rlcd_font_bitmap.c
 if($LASTEXITCODE) {throw 'Font generation failed'}
} finally {Pop-Location}
