@echo off

if "%1"=="--reconfig" (
    rmdir /s /q build 
)

if not exist build (
    cmake -S . -B build
)

cmake --build build --parallel 4

if %errorlevel% neq 0 (
    echo Build Failed. :(
    exit /b 1
)

.\build\tests\Debug\green_load_tests.exe
