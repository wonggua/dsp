@echo off
setlocal
cd /d "%~dp0"
for /f "tokens=2 delims=:" %%C in ('chcp') do set "PREV_CP=%%C"
chcp 65001 >nul
set "APP=运行版\DigitalComm.exe"
if exist "源码\build\DigitalComm.exe" goto dev
if exist "%APP%" goto run
call "源码\build.cmd"
if errorlevel 1 goto failed
:dev
set "APP=源码\build\DigitalComm.exe"
set "QTROOT=E:\anaconda\anaconda3\Library"
set "PATH=%QTROOT%\bin;%PATH%"
set "QT_PLUGIN_PATH=%QTROOT%\plugins"
:run
if defined PREV_CP chcp %PREV_CP% >nul
if /i "%~1"=="--verify" goto verify
start "" "%APP%"
exit /b %errorlevel%
:verify
"%APP%" --verify
exit /b %errorlevel%
:failed
if defined PREV_CP chcp %PREV_CP% >nul
exit /b 1
