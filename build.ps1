# Builds the game from the player's own disc image. UNTESTED.
# Same order as app\app.ps1: fetch the portable tools, then run scripts\port.sh (which runs setup.sh if needed).
param([Parameter(Mandatory = $true)][string]$Iso)

$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$name = 'dotr'

function Step([string]$at, [string]$text) { Write-Output "progress $at $text" }
function Fail([string]$text, [int]$code) { Write-Output $text; exit $code }

if (-not (Test-Path -LiteralPath $Iso -PathType Leaf)) { Fail 'Disc image not found.' 2 }
if ($root -match '[;%\[\]]') { Fail 'Move the game to a folder whose path has no ; % [ or ] in it.' 3 }
$Iso = (Resolve-Path -LiteralPath $Iso).ProviderPath

$logDir = Join-Path $root 'logs'
New-Item -ItemType Directory -Force -Path $logDir | Out-Null
$log = Join-Path $logDir 'build.log'
Set-Content -LiteralPath $log -Value "Building from: $([IO.Path]::GetFileName($Iso))"

Step 0.02 'Downloading build tools (first time only)'
$ps = Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe'
$ErrorActionPreference = 'Continue'
& $ps -NoProfile -ExecutionPolicy Bypass -File (Join-Path $root 'scripts\portable.ps1') 2>&1 |
    ForEach-Object { Add-Content -LiteralPath $log -Value "$_" }
if ($LASTEXITCODE -ne 0) { Fail 'Could not download the build tools. Check your internet connection. See logs\build.log' 4 }

# only the portable tools and Windows on the PATH
# run it with & and not with a dot: it sets its own $root and $name, which must not replace ours
& (Join-Path $root 'tools\portable\env.ps1') -Quiet
$bash = Join-Path $root 'tools\portable\mingit\usr\bin\bash.exe'
if (-not (Test-Path -LiteralPath $bash)) { Fail "Build tools are incomplete: $bash is missing." 4 }

# forget the disc link from an earlier run, so a newly picked copy is used
$old = Join-Path $root "games\$name\disc.iso"
if ((Test-Path -LiteralPath $old) -and ($old -ne $Iso)) { Remove-Item -LiteralPath $old -Force }

Step 0.15 'Preparing the translator (this takes a while)'
$port = (Join-Path $root 'scripts\port.sh').Replace('\', '/')
$global:LASTEXITCODE = 1   # stays a failure if bash never starts
& $bash $port $name $Iso.Replace('\', '/') --native-only 2>&1 | ForEach-Object {
    $line = "$_"
    Add-Content -LiteralPath $log -Value $line
    if ($line -match '^== \[(\d)/6\] (.*)$') {
        $at = @('0.30', '0.35', '0.40', '0.50', '0.85', '0.90')[[int]$Matches[1] - 1]
        Step $at "Building: $($Matches[2])"
    }
}
if ($LASTEXITCODE -ne 0) { Fail 'The build failed. See logs\build.log' 5 }
# port.sh can end with 0 after a failed compile, and an older ps2run.exe would then pass the check below
if (Select-String -LiteralPath $log -SimpleMatch -Pattern 'ninja: build stopped' -Quiet) { Fail 'The build failed. See logs\build.log' 5 }
if (-not (Test-Path -LiteralPath (Join-Path $root "build\native-$name\ps2run.exe"))) { Fail 'The game program was not made. See logs\build.log' 5 }
Step 1 'Ready'
exit 0
