param([string]$destination)

$ErrorActionPreference = 'Stop'
$qtRoot = 'E:\anaconda\anaconda3\Library'
if (!$destination) { $destination = Join-Path (Split-Path -Parent $PSScriptRoot) '运行版' }
if (!(Test-Path -LiteralPath (Join-Path $PSScriptRoot 'build\DigitalComm.exe'))) {
    & (Join-Path $PSScriptRoot 'build.cmd')
    if ($LASTEXITCODE -ne 0) { throw '编译失败，未更新运行版。' }
}
$plugins = Join-Path $destination 'platforms'
New-Item -ItemType Directory -Force -Path $plugins | Out-Null
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'build\DigitalComm.exe') -Destination $destination
$fonts = Join-Path $destination 'fonts'
New-Item -ItemType Directory -Force -Path $fonts | Out-Null
Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot 'fonts') -File | Copy-Item -Destination $fonts
$runtimeFiles = @(
    'Qt5Core_conda.dll', 'Qt5Gui_conda.dll', 'Qt5Widgets_conda.dll', 'Qt5Concurrent_conda.dll',
    'icudt73.dll', 'icuin73.dll', 'icuuc73.dll', 'libpng16.dll', 'zlib.dll', 'zstd.dll',
    'msvcp140.dll', 'msvcp140_1.dll', 'vcruntime140.dll', 'vcruntime140_1.dll'
)
foreach ($file in $runtimeFiles) {
    Copy-Item -LiteralPath (Join-Path $qtRoot "bin\$file") -Destination $destination
}
Copy-Item -LiteralPath (Join-Path $qtRoot 'plugins\platforms\qwindows.dll') -Destination $plugins
Set-Content -LiteralPath (Join-Path $destination 'qt.conf') -Encoding ascii -Value "[Paths]`nPrefix=.`nPlugins=."
