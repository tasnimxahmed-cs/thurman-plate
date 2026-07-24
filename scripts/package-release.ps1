# Package Thurman Plate Release VST3 into a downloadable zip.
# Run from repo root after a successful Release|x64 VST3 build:
#   powershell -ExecutionPolicy Bypass -File .\scripts\package-release.ps1

param(
    [string]$Version = "1.0.0",
    [string]$Configuration = "Release"
)

$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$vst3Src = Join-Path $root "Builds\VisualStudio2026\x64\$Configuration\VST3\thurman_plate.vst3"
$outDir = Join-Path $root "release"
$stage = Join-Path $outDir "_stage"
$zipName = "ThurmanPlate-$Version-Win-VST3.zip"
$zipPath = Join-Path $outDir $zipName
$siteDl = Join-Path $root "site\downloads"

if (-not (Test-Path $vst3Src)) {
    Write-Error "VST3 not found at:`n  $vst3Src`nBuild thurman_plate_VST3 ($Configuration|x64) first."
}

New-Item -ItemType Directory -Force -Path $outDir | Out-Null
New-Item -ItemType Directory -Force -Path $siteDl | Out-Null

if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
New-Item -ItemType Directory -Force -Path $stage | Out-Null

Copy-Item -Path $vst3Src -Destination (Join-Path $stage "thurman_plate.vst3") -Recurse -Force
Copy-Item -Path (Join-Path $PSScriptRoot "INSTALL.txt") -Destination (Join-Path $stage "INSTALL.txt") -Force

# Refresh version line in staged install notes
$install = Get-Content (Join-Path $stage "INSTALL.txt") -Raw
$install = $install -replace "Version: [\d.]+", "Version: $Version"
Set-Content -Path (Join-Path $stage "INSTALL.txt") -Value $install -NoNewline

if (Test-Path $zipPath) { Remove-Item $zipPath -Force }

Compress-Archive -Path (Join-Path $stage "*") -DestinationPath $zipPath -CompressionLevel Optimal
Copy-Item $zipPath (Join-Path $siteDl $zipName) -Force
Copy-Item $zipPath (Join-Path $siteDl "ThurmanPlate-latest-Win-VST3.zip") -Force

Remove-Item $stage -Recurse -Force

Write-Host ""
Write-Host "Packaged: $zipPath"
Write-Host "Site copy: $siteDl\$zipName"
Write-Host "Latest alias: $siteDl\ThurmanPlate-latest-Win-VST3.zip"
Write-Host ""
Write-Host "Upload the zip to a GitHub Release (recommended) and point the site download button at that URL."
