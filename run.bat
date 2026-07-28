@echo off
setlocal
cd /d "%~dp0"

if not exist binscii_adventure_game.exe call build.bat
if errorlevel 1 exit /b 1

binscii_adventure_game.exe
