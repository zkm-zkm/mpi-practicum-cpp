# Барлық тапсырмаларды компиляциялау
$env:PATH = "$env:LOCALAPPDATA\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin;C:\Program Files\Microsoft MPI\Bin;" + $env:PATH
$root = $PSScriptRoot
Get-ChildItem "$root\module1\*.cpp", "$root\module2\*.cpp", "$root\module3\*.cpp", "$root\module4\*.cpp", "$root\module5\*.cpp" | ForEach-Object {
    $exe = [IO.Path]::ChangeExtension($_.FullName, ".exe")
    Write-Host "g++ $($_.Name)"
    g++ -std=c++17 -O2 -Wall $_.FullName -o $exe -I "$root\common" -I "C:\Program Files (x86)\Microsoft SDKs\MPI\Include" -L "C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64" -lmsmpi -static-libstdc++ -static-libgcc
}
