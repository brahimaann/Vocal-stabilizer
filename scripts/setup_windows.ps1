# Ensure execution policy allows scripts: Set-ExecutionPolicy -Scope CurrentUser RemoteSigned
Write-Host "Checking tools..."
$cmake = (cmake --version) 2>$null
if (!$cmake) { Write-Error "CMake not found in PATH. Install CMake and restart PowerShell."; exit 1 }
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (!(Test-Path $vswhere)) { Write-Warning "vswhere.exe not found; ensure VS2022 with C++ workload is installed." }
Write-Host "OK. Run scripts\configure_vs2022.bat next."
