# Builds LYNX.exe (and the core tests) on Windows itself, with clang++ and Visual Studio 2022's headers and libraries.
#
#   powershell -ExecutionPolicy Bypass -File scripts\build-windows-clang.ps1 [-Jobs 9] [-Target LYNX] [-Clang <bin folder>]
#
# Why: LYNX's sources use GCC / Clang extensions, which Visual Studio's own compiler (cl) rejects, and the official Windows
# build (scripts/build-windows-zig.sh) needs Linux or WSL. Needs: Visual Studio 2022 Build Tools (C++ and its CMake tools,
# for Ninja), CMake 3.22 or newer, a clang 17 or newer (LLVM, or the one of AMD's ROCm / HIP SDK), Git.
# The result: build-local\LYNX_artefacts\Release\LYNX.exe
param (
    [int] $Jobs = [Math]::Max(1, [Environment]::ProcessorCount - 3),
    [string[]] $Target = @(),
    [string] $Clang = '',
    [string] $Out = 'build-local',
    [string] $Juce = ''
)
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path $PSScriptRoot -Parent)

if (-not $Clang) {
    $places = @("$env:ProgramFiles\LLVM\bin") + @(Get-ChildItem "$env:ProgramFiles\AMD\ROCm" -Directory -ErrorAction SilentlyContinue | Sort-Object Name -Descending | ForEach-Object { "$($_.FullName)\bin" })
    $Clang = $places | Where-Object { Test-Path "$_\clang++.exe" } | Select-Object -First 1
    if (-not $Clang) { throw 'clang++.exe not found: install LLVM (winget install LLVM.LLVM) or give its folder with -Clang' }
}
$vs = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -products * -version '[17,18)' -latest -property installationPath
if (-not $vs) { throw 'Visual Studio 2022 Build Tools not found' }
$env:PATH = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer;$env:PATH"
foreach ($line in (cmd /c "`"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul && set")) {
    $name, $value = $line -split '=', 2
    if ($value) { [Environment]::SetEnvironmentVariable($name, $value, 'Process') }
}
$env:PATH = "$env:ProgramFiles\CMake\bin;$vs\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja;$env:PATH"

if (-not (Test-Path "$Out\build.ninja")) {
    # (the environment and not -D: JUCE configures a helper program of its own, which has to get the same settings)
    $clangPath = $Clang -replace '\\', '/'
    $compat = (Resolve-Path 'cmake\windows-clang\compat.h').Path -replace '\\', '/'
    $common = "-w -mcx16 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -D_CRT_DECLARE_NONSTDC_NAMES=1 -include `"$compat`""
    $env:CC = "$clangPath/clang.exe"
    $env:CXX = "$clangPath/clang++.exe"
    $env:CFLAGS = $common
    $env:CXXFLAGS = "$common -DNOMINMAX -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH -D_ALLOW_KEYWORD_MACROS"
    $options = @('-S', '.', '-B', $Out, '-G', 'Ninja', '-DCMAKE_BUILD_TYPE=Release', '-DLYNX_LTO=OFF', '-DLYNX_BUILD_TOOLS=OFF')
    if ($Juce) { $options += "-DFETCHCONTENT_SOURCE_DIR_JUCE=$($Juce -replace '\\', '/')" }
    cmake @options
    if ($LASTEXITCODE -ne 0) { throw "cmake failed ($LASTEXITCODE)" }
}
ninja -C $Out -k 0 -j $Jobs @Target
exit $LASTEXITCODE
