# 3-модуль: барлық тапсырмаларды дайын деректермен кезекпен іске қосу
# VS Code терминалында:  powershell -ExecutionPolicy Bypass -File .\run_module3.ps1
# Бір тапсырма:          powershell -ExecutionPolicy Bypass -File .\run_module3.ps1 MPIBegin76
param([string]$Only = "")
chcp 65001 > $null
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$env:PATH = "C:\Program Files\Microsoft MPI\Bin;" + $env:PATH
$env:PT_ECHO = "1"          # енгізілген сандар экранда көрінеді
$dir = Join-Path $PSScriptRoot "module3"
$tmp = Join-Path $env:TEMP "mpi_input.txt"

$runs = @(
    @{ Name = "MPIBegin49"; K = 4; In = "5 2.5 8 -1 3 7 4 6 0.5  3 4 1 2 9 -2 5 7 1  6 1.5 2 0 4 3 -3 8 2  4 3 5 1 2 1 6 -4 3" },
    @{ Name = "MPIBegin50"; K = 4; In = "5 2 8 -1 3 7 4 6 0  3 9 1 2 9 -2 5 7 1  6 1 2 0 4 3 10 8 2  4 9 5 1 2 1 6 9 3" },
    @{ Name = "MPIBegin54"; K = 4; In = "1 5 3 7 2 8 4 6  4 2 6 1 9 3 5 0  2 8 1 5 3 4 7 2  3 1 4 9 1 6 2 8" },
    @{ Name = "MPIBegin57"; K = 4; In = "5 2 8 -1 3 7 4 6 0  3 9 1 2 9 -2 5 7 1  6 1 2 0 4 3 10 8 2  4 9 5 1 2 1 6 9 3" },
    @{ Name = "MPIBegin60"; K = 4; In = "10 20 30  -1 -2 -3  7 8 9" },
    @{ Name = "MPIBegin63"; K = 4; In = "1.5 10 11  2.5 20 21  -3.25 30 31" },
    @{ Name = "MPIBegin65"; K = 4; In = "1 2 0.5  3 4 1.5 5 6 2.5  7 8 3.5 9 10 4.5 11 12 5.5" },
    @{ Name = "MPIBegin66"; K = 4; In = "10 20 30 40 1.1 2.2 3.3 4.4" },
    @{ Name = "MPIBegin70"; K = 4; In = "1.5 10  2.5 20 21  3.5 30 31 32" }
)

foreach ($r in $runs) {
    if ($Only -and $r.Name -ne $Only) { continue }
    Write-Host ""
    Write-Host ">>> mpiexec -n $($r.K) module3\$($r.Name).exe" -ForegroundColor Yellow
    $nums = ($r.In -split '\s+' | Where-Object { $_ }) -join "`r`n"
    [IO.File]::WriteAllText($tmp, $nums + "`r`n", [Text.Encoding]::ASCII)
    $exe = Join-Path $dir "$($r.Name).exe"
    cmd /c "mpiexec -n $($r.K) `"$exe`" < `"$tmp`""
}
Remove-Item Env:PT_ECHO
