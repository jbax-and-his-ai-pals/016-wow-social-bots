param(
    [ValidateSet('Release', 'RelWithDebInfo', 'Debug')]
    [string]$Configuration = 'Release',
    [string]$MySqlRoot = 'C:\Users\baxte\Downloads\DrePack\mysql'
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$runtimeRoot = Join-Path $projectRoot '.local\runtime'
$buildBin = Join-Path $projectRoot ".local\build\bin\$Configuration"
$sslRoot = Join-Path $projectRoot '.local\vcpkg\installed\x64-windows'
$sslBin = if ($Configuration -eq 'Debug') { Join-Path $sslRoot 'debug\bin' } else { Join-Path $sslRoot 'bin' }
$legacyFiles = @(Get-ChildItem -LiteralPath $sslRoot -Filter legacy.dll -Recurse | Where-Object {
    if ($Configuration -eq 'Debug') { $_.FullName -match '\\debug\\' } else { $_.FullName -notmatch '\\debug\\' }
})
if ($legacyFiles.Count -ne 1) { throw "Expected one matching OpenSSL legacy provider, found $($legacyFiles.Count)." }

$files = @(
    (Join-Path $buildBin 'worldserver.exe'),
    (Join-Path $buildBin 'authserver.exe'),
    (Join-Path $MySqlRoot 'lib\libmysql.dll'),
    (Join-Path $sslBin 'libcrypto-3-x64.dll'),
    (Join-Path $sslBin 'libssl-3-x64.dll'),
    $legacyFiles[0].FullName
)
foreach ($file in $files) {
    if (-not (Test-Path -LiteralPath $file)) { throw "Missing runtime file: $file" }
}
New-Item -ItemType Directory -Path $runtimeRoot -Force | Out-Null
foreach ($file in $files) { Copy-Item -LiteralPath $file -Destination $runtimeRoot -Force }
Write-Output "Staged matching executables and DLLs in $runtimeRoot"
