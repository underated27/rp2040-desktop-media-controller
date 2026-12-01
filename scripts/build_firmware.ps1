$ErrorActionPreference = "Stop"
$ProjectDir = Split-Path -Parent $PSScriptRoot
$BuildDir = Join-Path $ProjectDir "build"
if (-not (Test-Path (Join-Path $BuildDir "CMakeCache.txt"))) {
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot "configure.ps1")
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}
cmake --build $BuildDir
exit $LASTEXITCODE
