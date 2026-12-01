param([string]$BuildType = "Release")
$ErrorActionPreference = "Stop"
$ProjectDir = Split-Path -Parent $PSScriptRoot
if (-not $env:PICO_SDK_PATH) {
    Write-Error "Set PICO_SDK_PATH to your Pico SDK checkout (with lib/tinyusb initialized)."
    exit 1
}
cmake -S $ProjectDir -B (Join-Path $ProjectDir "build") -G Ninja -DPICO_BOARD=pico "-DCMAKE_BUILD_TYPE=$BuildType"
exit $LASTEXITCODE
