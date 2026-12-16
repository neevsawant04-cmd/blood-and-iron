param([switch]$SkipNative)
$ErrorActionPreference='Stop'
$root=$PSScriptRoot
$godot=Get-Command godot.exe -ErrorAction SilentlyContinue
if(-not $godot){throw 'Install Godot 4 standard edition and enable its executable on PATH.'}
$release=Join-Path $root 'release';$dist=Join-Path $root 'dist';New-Item -ItemType Directory -Force -Path $release,$dist|Out-Null
& $godot.Source --headless --path (Join-Path $root 'godot_project') --export-release 'Windows Desktop' (Join-Path $release 'BloodAndIron.exe')
if($LASTEXITCODE -ne 0){throw 'Godot export failed; install matching export templates.'}
if(-not $SkipNative){cmake -S $root -B (Join-Path $root 'build') -DBAI_BUILD_TESTS=OFF;cmake --build (Join-Path $root 'build') --config Release;if($LASTEXITCODE -ne 0){throw 'Native library build failed.'};Copy-Item (Join-Path $root 'build/Release/blood_and_iron_core.dll') $release -ErrorAction SilentlyContinue}
Copy-Item (Join-Path $root 'data') $release -Recurse -Force
Compress-Archive -Path (Join-Path $release '*') -DestinationPath (Join-Path $dist 'BloodAndIron.zip') -Force
$iss=Get-Command ISCC.exe -ErrorAction SilentlyContinue;if($iss){& $iss.Source (Join-Path $root 'installer/BloodAndIron.iss')}
