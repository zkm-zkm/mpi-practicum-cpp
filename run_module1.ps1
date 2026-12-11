# 1-модуль: барлық тапсырмаларды дайын деректермен кезекпен іске қосу
# VS Code терминалында:  powershell -ExecutionPolicy Bypass -File .\run_module1.ps1
# Бір тапсырма:          powershell -ExecutionPolicy Bypass -File .\run_module1.ps1 MPIBegin4
param([string]$Only = "")
chcp 65001 > $null
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$env:PATH = "C:\Program Files\Microsoft MPI\Bin;" + $env:PATH
$env:PT_ECHO = "1"          # енгізілген сандар экранда көрінеді
$dir = Join-Path $PSScriptRoot "module1"
$tmp = Join-Path $env:TEMP "mpi_input.txt"

$runs = @(
    @{ Name = "MPIBegin4"; K = 5; In = "7 -3 4.25 12" },
    @{ Name = "MPIBegin5"; K = 4; In = "3 1 2 3 2 4 5 1 10 4 1.5 2.5 3 -1" }
)

foreach ($r in $runs) {
    if ($Only -and $r.Name -ne $Only) { continue }
    Write-Host ""
    Write-Host ">>> mpiexec -n $($r.K) module1\$($r.Name).exe" -ForegroundColor Yellow
    $nums = ($r.In -split '\s+' | Where-Object { $_ }) -join "`r`n"
    [IO.File]::WriteAllText($tmp, $nums + "`r`n", [Text.Encoding]::ASCII)
    $exe = Join-Path $dir "$($r.Name).exe"
    cmd /c "mpiexec -n $($r.K) `"$exe`" < `"$tmp`""
}
Remove-Item Env:PT_ECHO
