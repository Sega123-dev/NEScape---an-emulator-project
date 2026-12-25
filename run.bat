@echo off
set PATH=C:\msys64\ucrt64\bin;%PATH%

cmake -B build -DNESCAPE_DEVKIT=OFF

if errorlevel 1 (
    echo CMake configuration failed
    pause
    exit /b 1
)

cmake --build build

if errorlevel 1 (
    echo Build failed
    pause
    exit /b 1
)

build\nescape.exe %*
echo.
echo NEScape exited with code: %errorlevel%
pause
