@echo off
setlocal
cd /d "%~dp0"
call "E:\VS\VS IDE\VC\Auxiliary\Build\vcvarsall.bat" x64 -vcvars_ver=14.29
if errorlevel 1 exit /b 1
set "QTROOT=E:\anaconda\anaconda3\Library"
set "PATH=%QTROOT%\bin;%PATH%"
if not exist build mkdir build
cd build
qmake ..\DigitalComm.pro CONFIG+=release
if errorlevel 1 exit /b 1
nmake /nologo
if errorlevel 1 exit /b 1
exit /b 0

