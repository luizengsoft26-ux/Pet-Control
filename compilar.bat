@echo off
setlocal
cd /d "%~dp0"
set "PETCONTROL_CXX=g++.exe"
where g++.exe >nul 2>nul
if errorlevel 1 (
    if exist "D:\MinGW\bin\g++.exe" (
        set "PETCONTROL_CXX=D:\MinGW\bin\g++.exe"
    ) else (
        echo Compilador g++ nao encontrado. Configure o MinGW no PATH.
        echo Tambem e possivel compilar em um projeto de console C++11 na sua IDE.
        pause
        exit /b 1
    )
)
echo Compilando Pet Control em C++11...
"%PETCONTROL_CXX%" -std=c++11 -Wall -Wextra -Wpedantic -Werror -O2 -static -mconsole PetControl.cpp -o PetControl.exe
if errorlevel 1 (
    echo Falha na compilacao. Feche PetControl.exe e confira as mensagens acima.
    pause
    exit /b 1
)
echo Compilacao concluida. Abra iniciar.bat ou demonstrar.bat.
pause

