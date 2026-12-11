# 5-модуль: барлық тапсырмаларды дайын деректермен кезекпен іске қосу
# VS Code терминалында:  .\run_module5.ps1      (бір тапсырма:  .\run_module5.ps1 MPIBegin93)
param([string]$Only = "")
chcp 65001 > $null
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$env:PATH = "C:\Program Files\Microsoft MPI\Bin;" + $env:PATH
$env:PT_ECHO = "1"          # енгізілген сандар экранда көрінеді
$dir = Join-Path $PSScriptRoot "module5"
$tmp = Join-Path $env:TEMP "mpi_input.txt"

$runs = @(
    @{ Name = "MPIBegin83"; K = 6;  In = "4 3" },
    @{ Name = "MPIBegin88"; K = 9;  In = "10 11 12  20 21 22  30 31 32" },
    @{ Name = "MPIBegin92"; K = 8;  In = "1 2 3 4 5 6 7 8" },
    @{ Name = "MPIBegin93"; K = 7;  In = "2 3  0 0  1 2  2 1  -1 0  0 3  1 -1" },
    @{ Name = "MPIBegin97"; K = 12; In = "1 2 3 4 5 6 7 8 9 10 11 12" },
    @{ Name = "MPIBegin98"; K = 7;  In = "5 11 12 13 14 15 16" }
)

foreach ($r in $runs) {
    if ($Only -and $r.Name -ne $Only) { continue }
    Write-Host ""
    Write-Host ">>> mpiexec -n $($r.K) module5\$($r.Name).exe" -ForegroundColor Yellow
    # енгізуді уақытша файлға (ASCII) жазып, cmd арқылы беру
    $nums = ($r.In -split '\s+' | Where-Object { $_ }) -join "`r`n"
    [IO.File]::WriteAllText($tmp, $nums + "`r`n", [Text.Encoding]::ASCII)
    $exe = Join-Path $dir "$($r.Name).exe"
    cmd /c "mpiexec -n $($r.K) `"$exe`" < `"$tmp`""
}
Remove-Item Env:PT_ECHO
