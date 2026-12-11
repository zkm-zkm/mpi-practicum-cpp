# 4-модуль: барлық тапсырмаларды дайын деректермен кезекпен іске қосу
# VS Code терминалында:  powershell -ExecutionPolicy Bypass -File .\run_module4.ps1
# Бір тапсырма:          powershell -ExecutionPolicy Bypass -File .\run_module4.ps1 MPIBegin76
param([string]$Only = "")
chcp 65001 > $null
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$env:PATH = "C:\Program Files\Microsoft MPI\Bin;" + $env:PATH
$env:PT_ECHO = "1"          # енгізілген сандар экранда көрінеді
$dir = Join-Path $PSScriptRoot "module4"
$tmp = Join-Path $env:TEMP "mpi_input.txt"

$runs = @(
    @{ Name = "MPIBegin32"; K = 5; In = "3.5 -1.25 7 0.5 2.75" },
    @{ Name = "MPIBegin35"; K = 4; In = "10.5 20.5 30.5 40.5" },
    @{ Name = "MPIBegin39"; K = 4; In = "11 12 13 14 15 16" },
    @{ Name = "MPIBegin41"; K = 3; In = "1 2 3 4  5 6 7 8  9 10 11 12" },
    @{ Name = "MPIBegin43"; K = 4; In = "11 12 13 14  21 22 23 24  31 32 33 34  41 42 43 44" },
    @{ Name = "MPIBegin47"; K = 4; In = "1 2 3 4 5  11 12 13 14 15  21 22 23 24 25  31 32 33 34 35" },
    @{ Name = "MPIBegin71"; K = 5; In = "100 200 300" },
    @{ Name = "MPIBegin74"; K = 5; In = "3 5 7  1 6 8  4 2 9" },
    @{ Name = "MPIBegin76"; K = 6; In = "3 1.5 2.5 3.5  1 0 1 0 1" },
    @{ Name = "MPIBegin79"; K = 5; In = "1 2.5  0  1 -1.5  1 4  0" },
    @{ Name = "MPIBegin81"; K = 5; In = "1 2.5  0  1 -1.5  1 4  0" }
)

foreach ($r in $runs) {
    if ($Only -and $r.Name -ne $Only) { continue }
    Write-Host ""
    Write-Host ">>> mpiexec -n $($r.K) module4\$($r.Name).exe" -ForegroundColor Yellow
    $nums = ($r.In -split '\s+' | Where-Object { $_ }) -join "`r`n"
    [IO.File]::WriteAllText($tmp, $nums + "`r`n", [Text.Encoding]::ASCII)
    $exe = Join-Path $dir "$($r.Name).exe"
    cmd /c "mpiexec -n $($r.K) `"$exe`" < `"$tmp`""
}
Remove-Item Env:PT_ECHO
