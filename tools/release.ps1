# Builds the public download (GitHub Releases), ported from UFC's tools\release.ps1:
#   <OutDir>\EAMMA-Recomp-<Version>.zip   launcher + game, no game files
#   tools\release.ps1 [-Version v0.2.0] [-GameBuild <dir with eamma.exe>] [-OutDir E:\ClaudeGame\EAMMA-release\<date>]
# The zip name must match the launcher updater's pattern (launcher\Updater.cs: EAMMA-Recomp-*.zip), and the tag must
# be a version (v0.2.0) for the update check to compare it.
# Inside one EAMMA-Recomp-<Version>\ folder: EA MMA Launcher.exe, eamma.exe, the game DLL (the native renderer lives in
# it), SDK DLLs + app-local VC++ runtime, the shader cache tools the launcher runs on the player's disc files
# (XenosRecomp.exe, eamma_prelink.exe, dxcompiler.dll, dxil.dll), pipelines_seed.bin, README.txt,
# LICENSE.txt, CREDITS.md, empty mods\. No game files, PDB, assets, saves, shader caches or logs.
# The only build is RelWithDebInfo (build.bat native), so its rd/Tracy DLLs ship, as in native-test1.
param(
  [string]$Version = 'v0.2.0',
  [string]$GameBuild,
  [string]$Date = (Get-Date -Format 'yyyy-MM-dd'),
  [string]$OutDir = "E:\ClaudeGame\EAMMA-release\$Date"
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
if (-not $GameBuild) { $GameBuild = "$root\out\build\win-amd64-relwithdebinfo" }
if (-not (Test-Path "$GameBuild\eamma.exe")) { throw "no eamma.exe in $GameBuild : run build.bat native" }
$launcher = "$root\launcher\publish\EA MMA Launcher.exe"
if (-not (Test-Path $launcher)) { throw "no launcher: dotnet publish launcher -c Release -o launcher\publish" }

# The launcher's version must match the tag, or the update check offers this same release again.
$lv = (Get-Item $launcher).VersionInfo.ProductVersion -replace '\+.*$', ''
if ("v$lv" -ne $Version) { throw "launcher is $lv but the tag is $Version : set AppVersion.Launcher / csproj Version and republish" }

$name = "EAMMA-Recomp-$Version"
$stageRoot = Join-Path $OutDir "_release_stage"
$stage = Join-Path $stageRoot $name
$zip = Join-Path $OutDir "$name.zip"
New-Item -ItemType Directory -Force $OutDir | Out-Null
if (Test-Path $stageRoot) { Remove-Item -Recurse -Force $stageRoot }
if (Test-Path $zip) { Remove-Item -Force $zip }
New-Item -ItemType Directory -Force $stage, "$stage\mods" | Out-Null

Copy-Item $launcher $stage
Copy-Item "$GameBuild\eamma.exe" $stage
Get-ChildItem $GameBuild -Filter *.dll | ForEach-Object { Copy-Item $_.FullName $stage }

# Native-only for players (launcher\NativeRenderer.cs): the renderer is in the game DLL and needs the cache tools.
$dllText = [Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes("$stage\eamma_MMADLLzf_xex.dll"))
if (-not $dllText.Contains('eamma_native_scale')) { throw "eamma_MMADLLzf_xex.dll has no native renderer: build.bat native" }
Remove-Variable dllText
if (-not (Get-ChildItem $stage -Filter 'rexgpu-xenos*.dll')) { throw "no rexgpu-xenos*.dll: the native renderer loads its null backend" }
foreach ($f in 'XenosRecomp.exe', 'eamma_prelink.exe', 'dxcompiler.dll', 'dxil.dll') {
  if (-not (Test-Path "$GameBuild\$f")) { throw "no $f in $GameBuild : build.bat native" }
  Copy-Item "$GameBuild\$f" $stage -Force
}
$seed = "$root\config\native\pipelines_seed.bin"
if (-not (Test-Path $seed)) { throw "no $seed (tools\nr_pso_seed.py)" }
Copy-Item $seed $stage -Force

# App-local VC++ runtime so players need no redistributable installer.
$crt = Get-ChildItem 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Redist\MSVC\*\x64\Microsoft.VC143.CRT' -ErrorAction SilentlyContinue |
  Sort-Object Name -Descending | Select-Object -First 1
if ($crt) {
  foreach ($d in 'msvcp140.dll', 'msvcp140_atomic_wait.dll', 'vcruntime140.dll', 'vcruntime140_1.dll') {
    Copy-Item (Join-Path $crt.FullName $d) $stage
  }
} else { Write-Warning 'VC++ redist folder not found: CRT DLLs not bundled' }

# No eamma.toml in the zip (v0.2.0+): unzipping a release over an old folder must not reset settings or move saves.
# The launcher adds the missing keys when it starts (launcher\Defaults.cs: the scale on a new install, mods_root, and
# user_data_root = the game files if native-test1 saves are there, else userdata).

Copy-Item "$PSScriptRoot\release\README.txt" "$stage\README.txt"
Copy-Item "$root\LICENSE" "$stage\LICENSE.txt"
Copy-Item "$root\CREDITS.md" "$stage\CREDITS.md"

Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
[IO.Compression.ZipFile]::CreateFromDirectory($stage, $zip, [IO.Compression.CompressionLevel]::Optimal, $true)
Get-ChildItem -Recurse $stage | Where-Object { -not $_.PSIsContainer } |
  Select-Object @{n = 'File'; e = { $_.FullName.Substring($stage.Length + 1) } }, Length | Format-Table -AutoSize
Remove-Item -Recurse -Force $stageRoot

"GameBuild: $GameBuild"
"ZIP:   $zip  ($([math]::Round((Get-Item $zip).Length / 1MB, 1)) MB)  sha256 $((Get-FileHash -Algorithm SHA256 $zip).Hash.ToLower())"
