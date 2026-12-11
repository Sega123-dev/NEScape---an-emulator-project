@echo off
set PATH=C:\msys64\ucrt64\bin;%PATH%
cmake --build build
if errorlevel 1 (
    echo Build failed
    pause
    exit /b 1
)
build\nescape.exe %*