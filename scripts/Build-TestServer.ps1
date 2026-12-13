param(
    [ValidateSet('Release', 'RelWithDebInfo', 'Debug')]
    [string]$Configuration = 'Release',
    [ValidateRange(1, 16)]
    [int]$Jobs = 4,
    [string]$Target = 'worldserver'
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vsRoot = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vsRoot) { throw 'Visual Studio C++ Build Tools were not found.' }
$cmake = Join-Path $vsRoot 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
$previousCompilerOptions = $env:_CL_
try {
    # The core enables /MP without a limit. Append a limit to keep each compiler batch bounded.
    $env:_CL_ = "$previousCompilerOptions /MP$Jobs"
    & $cmake --build (Join-Path $projectRoot '.local\build') --config $Configuration --target $Target --parallel $Jobs
    if ($LASTEXITCODE -ne 0) { throw "Build failed ($LASTEXITCODE)." }
} finally {
    $env:_CL_ = $previousCompilerOptions
}

