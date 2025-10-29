# Requires PowerShell 5+

param(
    [string]$Version = "3460000", # SQLite 3.46.0
    [string]$Year = "2024",
    [string]$DepsDir = "deps",
    [string]$TargetDir = "sqlite"
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

function New-DirectoryIfMissing {
    param([string]$Path)
    if (-not (Test-Path -LiteralPath $Path)) {
        New-Item -ItemType Directory -Path $Path | Out-Null
    }
}

Write-Host "Preparing dependency directories..." -ForegroundColor Cyan
New-DirectoryIfMissing -Path $DepsDir
New-DirectoryIfMissing -Path $TargetDir

$zipName = "sqlite-amalgamation-$Version.zip"
$zipPath = Join-Path $DepsDir $zipName
$extractDir = Join-Path $DepsDir "sqlite-amalgamation-$Version"
$downloadUrl = "https://www.sqlite.org/$Year/sqlite-amalgamation-$Version.zip"

Write-Host "Downloading SQLite amalgamation $Version from $downloadUrl" -ForegroundColor Cyan
if (-not (Test-Path -LiteralPath $zipPath)) {
    Invoke-WebRequest -Uri $downloadUrl -OutFile $zipPath
}
else {
    Write-Host "Zip already exists at $zipPath, skipping download." -ForegroundColor Yellow
}

Write-Host "Extracting $zipName to $extractDir" -ForegroundColor Cyan
if (Test-Path -LiteralPath $extractDir) {
    Write-Host "Removing existing directory $extractDir" -ForegroundColor Yellow
    Remove-Item -Recurse -Force $extractDir
}
Expand-Archive -Path $zipPath -DestinationPath $DepsDir -Force

$sqlite3c = Join-Path $extractDir "sqlite3.c"
$sqlite3h = Join-Path $extractDir "sqlite3.h"

if (-not (Test-Path -LiteralPath $sqlite3c)) { throw "Could not find sqlite3.c at $sqlite3c" }
if (-not (Test-Path -LiteralPath $sqlite3h)) { throw "Could not find sqlite3.h at $sqlite3h" }

Write-Host "Copying sqlite3.c and sqlite3.h into $TargetDir" -ForegroundColor Cyan
Copy-Item -Path $sqlite3c -Destination (Join-Path $TargetDir "sqlite3.c") -Force
Copy-Item -Path $sqlite3h -Destination (Join-Path $TargetDir "sqlite3.h") -Force

Write-Host "Done. Files copied to $TargetDir" -ForegroundColor Green

