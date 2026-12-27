@echo off
setlocal
cd /d "%~dp0"
if not exist "PetControl.exe" (
    echo Executavel nao encontrado. Execute compilar.bat primeiro.
    pause
    exit /b 1
)
"%~dp0PetControl.exe" --demo
if errorlevel 1 (
    echo.
    echo O programa informou um erro. Confira a mensagem acima e o LEIA-ME.md.
    pause
    exit /b 1
)
