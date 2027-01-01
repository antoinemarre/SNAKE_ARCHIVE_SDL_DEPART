@echo off
setlocal
cd /d "%~dp0"

where make.exe >nul 2>nul
if %errorlevel% neq 0 (
    echo La commande make est introuvable.
    echo Ouvrez le projet avec l'environnement Windows SDL3 configure,
    echo puis lancez la tache "Lancer le jeu" dans VS Code.
    pause
    exit /b 1
)

make rebuild
if %errorlevel% neq 0 (
    echo La compilation Windows a echoue.
    pause
    exit /b %errorlevel%
)

start "" "%~dp0SNAKE.exe"
