$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
 cargo +1.93.0 build --release --locked --offline --target x86_64-pc-windows-gnu
 if($LASTEXITCODE) { throw 'Rust host compile failed' }
 $gcc='C:\Users\Simonire\Documents\mingw64\bin\gcc.exe'
 & $gcc -O2 -DPOCKET_HOST_TEST -I. -Ihost host/ui_test.c pocket_port.c rlcd_font_bitmap.c target/x86_64-pc-windows-gnu/release/libch585_pocket_native.a -lntdll -luserenv -lws2_32 -lbcrypt -o host/ui_test.exe
 if($LASTEXITCODE) { throw 'Host link failed' }
 & ./host/ui_test.exe
 if($LASTEXITCODE) { throw 'Host test failed' }
 & ./host/preview.ps1
} finally { Pop-Location }
