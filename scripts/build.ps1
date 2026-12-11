Set-Location (Split-Path -Parent $PSScriptRoot)
$ErrorActionPreference = "Stop"
Write-Host "================================"
Write-Host "       Building OQubit"
Write-Host "================================"
make clean
if ($LASTEXITCODE -ne 0) {
    throw "Cleaning failed."
}
make build
if ($LASTEXITCODE -ne 0) {
    throw "Build failed."
}
make python
if ($LASTEXITCODE -ne 0) {
    throw "Installation failed."
}
Write-Host ""
Write-Host "OQubit successfully built and installed!"