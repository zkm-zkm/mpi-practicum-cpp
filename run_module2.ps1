# 2-модуль: барлық тапсырмаларды дайын деректермен кезекпен іске қосу
# VS Code терминалында:  powershell -ExecutionPolicy Bypass -File .\run_module2.ps1
# Бір тапсырма:          powershell -ExecutionPolicy Bypass -File .\run_module2.ps1 MPIBegin7
param([string]$Only = "")
chcp 65001 > $null
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$env:PATH = "C:\Program Files\Microsoft MPI\Bin;" + $env:PATH
$env:PT_ECHO = "1"          # енгізілген сандар экранда көрінеді
$dir = Join-Path $PSScriptRoot "module2"
$tmp = Join-Path $env:TEMP "mpi_input.txt"

$runs = @(
    @{ Name = "MPIBegin7"; K = 5; In = "15 -4 8 23" },
    @{ Name = "MPIBegin11"; K = 4; In = "1.5 -2.25 3.75" },
    @{ Name = "MPIBegin15"; K = 5; In = "0 3 2.5 -1 7.25 0 0" },
    @{ Name = "MPIBegin20"; K = 4; In = "1 2 3 4 5 6 7 8" },
    @{ Name = "MPIBegin21"; K = 4; In = "1.1 2 2.2 0 3.3 3 4.4 1" },
    @{ Name = "MPIBegin25"; K = 5; In = "1.5 2.5 3.5 4.5 5.5" },
    @{ Name = "MPIBegin26"; K = 5; In = "10.5 3 20.5 1 30.5 4 40.5 2" },
    @{ Name = "MPIBegin29"; K = 4; In = "0 3 1 2 3 1 2 1.5 2.5 0 1 -7" }
)

foreach ($r in $runs) {
    if ($Only -and $r.Name -ne $Only) { continue }
    Write-Host ""
    Write-Host ">>> mpiexec -n $($r.K) module2\$($r.Name).exe" -ForegroundColor Yellow
    $nums = ($r.In -split '\s+' | Where-Object { $_ }) -join "`r`n"
    [IO.File]::WriteAllText($tmp, $nums + "`r`n", [Text.Encoding]::ASCII)
    $exe = Join-Path $dir "$($r.Name).exe"
    cmd /c "mpiexec -n $($r.K) `"$exe`" < `"$tmp`""
}
Remove-Item Env:PT_ECHO
