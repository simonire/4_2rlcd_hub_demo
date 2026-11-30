param(
 [string]$Project='D:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs',
 [switch]$RebuildRust
)
$ErrorActionPreference='Stop'
$project=(Resolve-Path -LiteralPath $Project).Path
if($RebuildRust) {
 Push-Location $PSScriptRoot
 try {
  cargo +1.93.0 build --release --locked --offline --target riscv32imc-unknown-none-elf
  if($LASTEXITCODE) { throw 'Rust compile failed' }
  New-Item -ItemType Directory -Path lib -Force | Out-Null
  Copy-Item 'target/riscv32imc-unknown-none-elf/release/libch585_pocket_native.a' 'lib/libch585_pocket_native.a' -Force
 } finally { Pop-Location }
}
$build=Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Path $build -Force | Out-Null
$bin='D:\Application\MounRiver_Studio3\resources\app\resources\win32\components\WCH\Toolchain\RISC-V Embedded GCC15\bin'
$gcc=Join-Path $bin 'riscv32-wch-elf-gcc.exe'
$flags=@('-march=rv32imc_zba_zbb_zbc_zbs_xw','-mabi=ilp32','-Os','-ffunction-sections','-fdata-sections','-fno-common','-std=gnu99')
$includes=@("-I$project\Board\Peripheral\inc","-I$project\Board\Core","-I$project\User","-I$project\Rlcd")
$includes+="-I$PSScriptRoot"
$sources=@(Get-ChildItem -LiteralPath "$project\Board\Peripheral\src" -Filter *.c)
$sources+=Get-Item -LiteralPath "$project\Rlcd\st7305.c"
$sources+=Get-ChildItem -LiteralPath "$project\Rlcd" -Filter 'board*.c'
$main=Join-Path $PSScriptRoot 'main.c'
if(!(Test-Path -LiteralPath $main)) { $main=Join-Path $project 'User/main.c' }
$sources+=Get-Item -LiteralPath $main,"$PSScriptRoot\pocket_port.c"
$sources+=Get-Item -LiteralPath "$PSScriptRoot\rlcd_demo.c","$PSScriptRoot\rlcd_font_bitmap.c"
$objects=@()
foreach($source in $sources) {
 $obj=Join-Path $build ($source.BaseName+'.o')
 & $gcc @flags @includes -c $source.FullName -o $obj
 if($LASTEXITCODE) { throw "Compile failed: $source" }; $objects+=$obj
}
$obj=Join-Path $build 'startup.o'
& $gcc @flags @includes -c "$project\Board\Startup\startup_CH585.S" -o $obj
if($LASTEXITCODE) { throw 'Startup failed' }; $objects+=$obj
$elf=Join-Path $build 'pocket-native.elf'
$lib=Join-Path $PSScriptRoot 'lib\libch585_pocket_native.a'
if(!(Test-Path -LiteralPath $lib)) { $lib=Join-Path $PSScriptRoot 'target\riscv32imc-unknown-none-elf\release\libch585_pocket_native.a' }
& $gcc @flags -nostartfiles '-Wl,--gc-sections' "-Wl,-Map,$build\pocket-native.map" -T "$project\Board\Ld\Link.ld" @objects $lib "-L$project\Board\Peripheral" -lISP585 -lm -o $elf
if($LASTEXITCODE) { throw 'Link failed' }
& (Join-Path $bin 'riscv32-wch-elf-size.exe') -A $elf
& (Join-Path $bin 'riscv32-wch-elf-objcopy.exe') -O ihex $elf (Join-Path $build 'pocket-native.hex')
if($LASTEXITCODE) { throw 'HEX failed' }
