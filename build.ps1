param([string]$MSYS2 = "C:\msys64")
$ErrorActionPreference='Stop'
$MSYS2=(Resolve-Path $MSYS2).Path
Set-Location $PSScriptRoot
$env:PATH="$MSYS2\clang64\bin;$MSYS2\usr\bin;$env:PATH"
$env:PKG_CONFIG_PATH="$MSYS2\clang64\lib\pkgconfig;$MSYS2\clang64\share\pkgconfig"
Set-Location port
cmake.exe -S gpu -B out/gpu -G Ninja -DCMAKE_BUILD_TYPE=Release -DBB_PGO=off -DBB_LTO=OFF -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ "-DCMAKE_CXX_FLAGS_RELEASE=-O2 -DNDEBUG" "-DCMAKE_C_FLAGS_RELEASE=-O2 -DNDEBUG" *> ../configure.log
if($LASTEXITCODE){Get-Content ../configure.log -Tail 15;exit 1}
ninja.exe -C out/gpu -j 5 sacredfire *> ../compile.log
if($LASTEXITCODE){Get-Content ../compile.log -Tail 10;exit 1}
Set-Location $PSScriptRoot
$python = "$PSScriptRoot\.venv\Scripts\python.exe"
if (!(Test-Path $python)) {
    py -3.14 -m venv .venv
    if ($LASTEXITCODE) {exit 1}
}
& $python -m pip install -r requirements.txt
if ($LASTEXITCODE) {exit 1}
& $python build_q60.py $MSYS2
if ($LASTEXITCODE) {exit 1}
& $python -m PyInstaller --noconfirm --clean --noupx --windowed --onedir --contents-directory runtime --name DmC-Launcher --paths port/scripts --icon launcher.ico launcher.py
if ($LASTEXITCODE) {exit 1}
& $python assemble.py $MSYS2 dist/DmC-Launcher Q60/sacredfire.exe
if ($LASTEXITCODE) {exit 1}
Get-FileHash dist/DmC-Launcher/bin/sacredfire.exe
