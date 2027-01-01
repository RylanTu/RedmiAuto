# Run with PowerShell 7 and x64 MinGW-w64 on Windows.
#Requires -Version 7.0
$ErrorActionPreference = 'Stop'
$compiler = (Get-Command 'g++.exe' -CommandType Application -ErrorAction Stop).Source
$target = & $compiler -dumpmachine
if ($LASTEXITCODE -ne 0 -or $target -notlike 'x86_64-*-mingw32') {
    throw 'Use a 64-bit MinGW-w64 toolchain targeting Windows.'
}

$output = Join-Path $PSScriptRoot 'dist'
$binary = Join-Path $output 'RedmiAuto.exe'
New-Item -ItemType Directory -Force -Path $output | Out-Null
$options = @(
    '-std=c++17', '-Os', '-Wall', '-Wextra', '-static', '-s', '-municode', '-mwindows',
    '-finput-charset=UTF-8', '-fno-exceptions', '-fno-rtti', '-ffunction-sections',
    '-fdata-sections', '-Wl,--gc-sections,--no-insert-timestamp,--dynamicbase,--nxcompat',
    (Join-Path $PSScriptRoot 'src\RedmiAuto.cpp'), '-o', $binary,
    '-lws2_32', '-lwinhttp', '-lruntimeobject', '-lole32', '-lshell32', '-lgdi32',
    '-luser32', '-ladvapi32', '-lgdiplus', '-lcomctl32', '-ldwmapi'
)
& $compiler @options
if ($LASTEXITCODE -ne 0) { throw "Compilation failed ($LASTEXITCODE)." }

$digest = (Get-FileHash -LiteralPath $binary -Algorithm SHA256).Hash.ToLowerInvariant()
"$digest  RedmiAuto.exe" | Set-Content -LiteralPath (Join-Path $output 'SHA256SUMS.txt') -Encoding ascii
Write-Output "Built $binary"
Write-Output "SHA-256  $digest"
