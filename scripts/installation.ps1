Set-Location (Split-Path -Parent $PSScriptRoot)
$ErrorActionPreference = "Stop"
Write-Host "================================"
Write-Host "       Installing OQubit"
Write-Host "================================"
$Python = Get-Command python -ErrorAction SilentlyContinue
if (-not $Python) {
    throw "Python not found."
}
python -m pip install .
if ($LASTEXITCODE -ne 0) {
    throw "OQubit installation failed."
}
Write-Host ""
Write-Host "OQubit installation completed successfully!"