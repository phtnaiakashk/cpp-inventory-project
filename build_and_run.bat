@echo off
REM Build and Run Script for Windows

echo ================================================
echo Building Inventory Management System
echo ================================================

REM Check if g++ is available
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ not found. Please install MinGW or similar C++ compiler.
    echo You can download it from: https://sourceforge.net/projects/mingw/
    pause
    exit /b 1
)

REM Create obj directory if it doesn't exist
if not exist obj mkdir obj

echo.
echo Compiling source files...
g++ -std=c++17 -Wall -Iinclude -c src/Product.cpp -o obj/Product.o
g++ -std=c++17 -Wall -Iinclude -c src/Order.cpp -o obj/Order.o
g++ -std=c++17 -Wall -Iinclude -c src/InventoryService.cpp -o obj/InventoryService.o
g++ -std=c++17 -Wall -Iinclude -c src/Utils.cpp -o obj/Utils.o
g++ -std=c++17 -Wall -Iinclude -c src/main.cpp -o obj/main.o

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Compilation failed!
    pause
    exit /b 1
)

echo.
echo Linking...
g++ -std=c++17 -o inventory_app.exe obj/Product.o obj/Order.o obj/InventoryService.o obj/Utils.o obj/main.o

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo.
echo ================================================
echo Build successful! Running application...
echo ================================================
echo.

inventory_app.exe

echo.
echo ================================================
echo Application finished
echo ================================================
pause

