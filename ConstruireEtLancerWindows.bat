@echo off
setlocal
cd /d "%~dp0"

set "MAKE_CMD="

where mingw32-make.exe >nul 2>nul
if %errorlevel% equ 0 (
    set "MAKE_CMD=mingw32-make.exe"
) else (
    where make.exe >nul 2>nul
    if %errorlevel% equ 0 (
        set "MAKE_CMD=make.exe"
    )
)

if not defined MAKE_CMD if exist "%~dp0..\Outils\ucrt64\bin\mingw32-make.exe" (
    set "MAKE_CMD=%~dp0..\Outils\ucrt64\bin\mingw32-make.exe"
)

if not defined MAKE_CMD (
    echo mingw32-make.exe est introuvable.
    echo Installez l'environnement MinGW/MSYS2 configure pour ce projet,
    echo puis relancez ce fichier.
    pause
    exit /b 1
)

"%MAKE_CMD%" rebuild
if %errorlevel% neq 0 (
    echo La compilation Windows a echoue.
    pause
    exit /b %errorlevel%
)

start "" "%~dp0SNAKE.exe"
