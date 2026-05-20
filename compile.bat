@echo off
echo Compiling solar_elevation_calc...
clang++ -std=c++17 -O2 -Wall -Wextra ^
  -o solar_elevation_calc.exe ^
  src\main.cpp ^
  src\solarcalculator.cpp ^
  -lcomctl32 -luser32 -lgdi32 -luuid -lkernel32

if %errorlevel% equ 0 (
    echo Build succeeded.
    echo Run: solar_elevation_calc.exe
) else (
    echo Build failed. Check if clang++ is in your PATH.
)
