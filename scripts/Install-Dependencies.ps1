$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$inputs = Get-Content -LiteralPath (Join-Path $projectRoot 'build-inputs.json') -Raw | ConvertFrom-Json
$vcpkg = Join-Path $projectRoot '.local\vcpkg\vcpkg.exe'
if (-not (Test-Path -LiteralPath $vcpkg)) {
    throw 'Check out the pinned vcpkg repository and run bootstrap-vcpkg.bat -disableMetrics first.'
}
$previousDownloads = $env:VCPKG_DOWNLOADS
$previousSources = $env:VCPKG_BINARY_SOURCES
$previousConcurrency = $env:VCPKG_MAX_CONCURRENCY
try {
    $env:VCPKG_DOWNLOADS = Join-Path $projectRoot '.local\downloads'
    $env:VCPKG_BINARY_SOURCES = 'clear'
    $env:VCPKG_MAX_CONCURRENCY = '4'
    $arguments = @('install') + @($inputs.vcpkg.packages) + @('--triplet', $inputs.vcpkg.triplet, '--disable-metrics')
    & $vcpkg @arguments
    if ($LASTEXITCODE -ne 0) { throw "Dependency installation failed ($LASTEXITCODE)." }
    $dynamicArguments = @('install') + @($inputs.vcpkg.dynamicPackages) + @('--triplet', $inputs.vcpkg.dynamicTriplet, '--disable-metrics')
    & $vcpkg @dynamicArguments
    if ($LASTEXITCODE -ne 0) { throw "Dynamic dependency installation failed ($LASTEXITCODE)." }
} finally {
    $env:VCPKG_DOWNLOADS = $previousDownloads
    $env:VCPKG_BINARY_SOURCES = $previousSources
    $env:VCPKG_MAX_CONCURRENCY = $previousConcurrency
}
