param(
    [string]$MySqlRoot = 'C:\Users\baxte\Downloads\DrePack\mysql',
    [switch]$Fresh
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$coreRoot = Join-Path $projectRoot '.local\azerothcore-wotlk'
$dependencyRoot = Join-Path $projectRoot '.local\vcpkg'
$sslRoot = Join-Path $dependencyRoot 'installed\x64-windows'
$buildRoot = Join-Path $projectRoot '.local\build'
$installRoot = Join-Path $projectRoot '.local\server'
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vsRoot = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vsRoot) { throw 'Visual Studio C++ Build Tools were not found.' }
$cmake = Join-Path $vsRoot 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
if (-not (Test-Path -LiteralPath $cmake)) { throw "CMake was not found: $cmake" }
if (-not (Test-Path -LiteralPath (Join-Path $sslRoot 'include\openssl\ssl.h'))) {
    throw 'Install the project-local vcpkg dependencies before configuring.'
}

# Copy only our authored module. All writes remain inside the project-local core.
$sourceModule = Join-Path $projectRoot 'modules\mod-ambient-bot-stories'
$targetModule = Join-Path $coreRoot 'modules\mod-ambient-bot-stories'
New-Item -ItemType Directory -Path $targetModule -Force | Out-Null
Copy-Item -LiteralPath (Join-Path $sourceModule 'src') -Destination $targetModule -Recurse -Force
Copy-Item -LiteralPath (Join-Path $sourceModule 'mod-ambient-bot-stories.cmake') -Destination $targetModule -Force

$arguments = @(
    '-S', $coreRoot, '-B', $buildRoot,
    '-G', 'Visual Studio 18 2026', '-A', 'x64',
    "-DCMAKE_TOOLCHAIN_FILE=$dependencyRoot\scripts\buildsystems\vcpkg.cmake",
    '-DVCPKG_TARGET_TRIPLET=x64-windows-static-md',
    '-DCMAKE_TRY_COMPILE_CONFIGURATION=Release',
    '-DAMBIENT_TEST_MODULE_PCH=ON',
    "-DOPENSSL_INCLUDE_DIR=$sslRoot\include",
    "-DLIB_EAY_RELEASE=$sslRoot\lib\libcrypto.lib",
    "-DLIB_EAY_DEBUG=$sslRoot\debug\lib\libcrypto.lib",
    "-DSSL_EAY_RELEASE=$sslRoot\lib\libssl.lib",
    "-DSSL_EAY_DEBUG=$sslRoot\debug\lib\libssl.lib",
    "-DMYSQL_ROOT_DIR=$MySqlRoot",
    "-DCMAKE_INSTALL_PREFIX=$installRoot",
    '-DSCRIPTS=minimal-static', '-DMODULES=static',
    '-DAPPS_BUILD=all', '-DTOOLS_BUILD=none', '-DBUILD_TESTING=OFF'
)
if ($Fresh) { $arguments += '--fresh' }
& $cmake @arguments
if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed ($LASTEXITCODE)." }

