# Sync thurman_plate.dll into the .vst3 bundle that Reaper loads.
#
# Manual:
#   powershell -ExecutionPolicy Bypass -File .\scripts\sync-vst3-bundle.ps1
#   powershell -ExecutionPolicy Bypass -File .\scripts\sync-vst3-bundle.ps1 -Configuration Release
#
# Auto: Visual Studio runs this after every VST3 build via Directory.Build.targets

param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',

    # When set (post-build), do not throw on lock -- just warn so the VS build stays green.
    [switch]$WarnOnly
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$outDir = Join-Path $root "Builds\VisualStudio2026\x64\$Configuration\VST3"
$src = Join-Path $outDir 'thurman_plate.dll'
$dstDir = Join-Path $outDir 'thurman_plate.vst3\Contents\x86_64-win'
$dst = Join-Path $dstDir 'thurman_plate.vst3'

if (-not (Test-Path -LiteralPath $src)) {
    $msg = "Missing built DLL: $src -- build thurman_plate_VST3 ($Configuration|x64) first."
    if ($WarnOnly) {
        Write-Host $msg
        exit 0
    }
    Write-Error $msg
}

New-Item -ItemType Directory -Force -Path $dstDir | Out-Null

$copied = $false
$errMsg = ''
try {
    Copy-Item -LiteralPath $src -Destination $dst -Force
    $copied = $true
}
catch {
    $errMsg = $_.Exception.Message
}

if (-not $copied) {
    Write-Host ''
    Write-Host 'COPY FAILED -- the .vst3 is locked (usually Reaper still has it open).' -ForegroundColor Red
    Write-Host '  - Remove Thurman Plate from all tracks, OR quit Reaper'
    Write-Host '  - Build again (or re-run this script)'
    Write-Host "  Detail: $errMsg"
    Write-Host ''
    if ($WarnOnly) { exit 0 }
    exit 1
}

$s = Get-Item -LiteralPath $src
$d = Get-Item -LiteralPath $dst
Write-Host ''
Write-Host "Synced $Configuration VST3 bundle:" -ForegroundColor Green
Write-Host ("  DLL    {0}  {1} bytes" -f $s.LastWriteTime, $s.Length)
Write-Host ("  Bundle {0}  {1} bytes" -f $d.LastWriteTime, $d.Length)
if ($s.Length -ne $d.Length) {
    Write-Host 'WARNING: sizes differ -- copy may be incomplete.' -ForegroundColor Yellow
}
else {
    Write-Host 'Bundle is up to date. Re-add the FX in Reaper to load it.'
}
Write-Host ''
