@echo off
REM Build Mini Paint Studio (Modular Edition) with MinGW + freeglut
g++ main.cpp state.cpp algorithms.cpp canvas.cpp ui.cpp -o MiniPaint.exe -O2 -Wall -lfreeglut -lopengl32 -lglu32
if %errorlevel% neq 0 (
    echo Build failed. Make sure g++ and freeglut are installed.
    pause
    exit /b 1
)
echo Build successful. Starting MiniPaint...
MiniPaint.exe
