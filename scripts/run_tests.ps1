# Host-only tests; Python and GCC/Clang must be on PATH.
param([string]$Compiler = "gcc")
$ErrorActionPreference = "Stop"
$ProjectDir = Split-Path -Parent $PSScriptRoot
python (Join-Path $ProjectDir "scripts/run_tests.py") --cc $Compiler
exit $LASTEXITCODE
