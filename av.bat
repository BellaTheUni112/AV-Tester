@echo off
setlocal enabledelayedexpansion
echo this will test your av by downloading the eicar test file.
timeout 3 >nul
echo testing connection to server
echo please wait...
ping turkey112.online >nul 2>&1
if errorlevel 1 (
echo cannot reach turkey112.online
pause
exit /b
)
set "hascurl=undefined"
set "haswget=undefined"
echo checking for curl
where curl >nul 2>&1
if errorlevel 1 (
set "hascurl=false"
echo you may not have curl
) else (
set "hascurl=true"
)
echo checking for wget
where wget >nul 2>&1
if errorlevel 1 (
set "haswget=false"
echo you may not have wget
) else (
set "haswget=true"
)
if "!haswget!"=="false" if "!hascurl!"=="true" (
curl -f -o eicar.txt https://turkey112.online/files/eicar.txt
)
if errorlevel 1 (
echo download failed
pause
exit /b
)
if "!haswget!"=="true" if "!hascurl!"=="false" (
wget -O eicar.txt https://turkey112.online/files/eicar.txt
)
if errorlevel 1 (
echo download failed
pause
exit /b
)
if "!haswget!"=="true" if "!hascurl!"=="true" (
curl -f -o eicar.txt https://turkey112.online/files/eicar.txt
)
if errorlevel 1 (
echo download failed
pause
exit /b
)
if "!haswget!"=="false" if "!hascurl!"=="false" (
echo you do not have curl or wget. script cannot continue.
pause
exit /b
)