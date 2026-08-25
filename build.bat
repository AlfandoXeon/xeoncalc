@echo off
setlocal enabledelayedexpansion

echo ======================================================================
echo                     XeonCalc Desktop Build System
echo ======================================================================
echo.

:: 1. Detect GCC Toolchain
set GCC_DIR=D:\Coding\gcc\bin
if exist "%GCC_DIR%\g++.exe" (
    set "PATH=%GCC_DIR%;%PATH%"
)

where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] G++ compiler not found. Please install MinGW GCC or add to PATH.
    exit /b 1
)

echo [INFO] Compiler:
g++ --version | findstr /i "g++"

:: 2. Ensure Directories Exist
if not exist "bin" mkdir "bin"
if not exist "obj" mkdir "obj"
if not exist "obj\models" mkdir "obj\models"
if not exist "obj\views" mkdir "obj\views"
if not exist "obj\controllers" mkdir "obj\controllers"

:: 3. Compile Windows Resources (Icon, Version Info)
echo.
echo [1/4] Compiling Windows Resources...
windres -i resource.rc -o obj\resource.o
if %errorlevel% neq 0 (
    echo [ERROR] Failed to compile resource.rc
    exit /b 1
)
echo [OK] Resources compiled.

:: 4. Build LVGL Static Library if needed
echo.
echo [2/4] Checking LVGL Engine Library...
if not exist "liblvgl.a" (
    echo [INFO] liblvgl.a not found. Compiling LVGL v9 engine...
    python compile_lvgl.py
    if not exist "liblvgl.a" (
        echo [ERROR] Failed to build liblvgl.a
        exit /b 1
    )
) else (
    echo [OK] liblvgl.a ready.
)

:: 5. Compile C++ Source Files
echo.
echo [3/4] Compiling XeonCalc C++ MVC Sources...
set CXXFLAGS=-std=c++17 -O2 -I. -Ilvgl -DLV_CONF_INCLUDE_SIMPLE -Wall -Wno-unused-variable -Wno-unused-but-set-variable -Wno-deprecated-declarations

echo - Compiling Models...
g++ %CXXFLAGS% -c src\models\SettingsModel.cpp -o obj\models\SettingsModel.o
g++ %CXXFLAGS% -c src\models\StandardCalcModel.cpp -o obj\models\StandardCalcModel.o
g++ %CXXFLAGS% -c src\models\ScientificModel.cpp -o obj\models\ScientificModel.o
g++ %CXXFLAGS% -c src\models\ChemistryModel.cpp -o obj\models\ChemistryModel.o
g++ %CXXFLAGS% -c src\models\PhysicsModel.cpp -o obj\models\PhysicsModel.o
g++ %CXXFLAGS% -c src\models\GeographyModel.cpp -o obj\models\GeographyModel.o
g++ %CXXFLAGS% -c src\models\CurrencyModel.cpp -o obj\models\CurrencyModel.o

echo - Compiling Views...
g++ %CXXFLAGS% -c src\views\ThemeManager.cpp -o obj\views\ThemeManager.o
g++ %CXXFLAGS% -c src\views\StandardView.cpp -o obj\views\StandardView.o
g++ %CXXFLAGS% -c src\views\ScientificView.cpp -o obj\views\ScientificView.o
g++ %CXXFLAGS% -c src\views\ChemistryView.cpp -o obj\views\ChemistryView.o
g++ %CXXFLAGS% -c src\views\PhysicsView.cpp -o obj\views\PhysicsView.o
g++ %CXXFLAGS% -c src\views\GeographyView.cpp -o obj\views\GeographyView.o
g++ %CXXFLAGS% -c src\views\CurrencyView.cpp -o obj\views\CurrencyView.o
g++ %CXXFLAGS% -c src\views\SettingsView.cpp -o obj\views\SettingsView.o
g++ %CXXFLAGS% -c src\views\MainView.cpp -o obj\views\MainView.o

echo - Compiling Controllers and Main...
g++ %CXXFLAGS% -c src\controllers\AppController.cpp -o obj\controllers\AppController.o
g++ %CXXFLAGS% -c src\main.cpp -o obj\main.o

if %errorlevel% neq 0 (
    echo [ERROR] Compilation failed!
    exit /b 1
)

:: 6. Link Binary
echo.
echo [4/4] Linking XeonCalc.exe...
set MODEL_OBJS=obj\models\SettingsModel.o obj\models\StandardCalcModel.o obj\models\ScientificModel.o obj\models\ChemistryModel.o obj\models\PhysicsModel.o obj\models\GeographyModel.o obj\models\CurrencyModel.o
set VIEW_OBJS=obj\views\ThemeManager.o obj\views\StandardView.o obj\views\ScientificView.o obj\views\ChemistryView.o obj\views\PhysicsView.o obj\views\GeographyView.o obj\views\CurrencyView.o obj\views\SettingsView.o obj\views\MainView.o
set CTRL_OBJS=obj\controllers\AppController.o
set ALL_OBJS=obj\main.o %CTRL_OBJS% %VIEW_OBJS% %MODEL_OBJS% obj\resource.o

set LIBS=liblvgl.a -lgdi32 -luser32 -lwinmm -lwininet -lcomctl32 -lshlwapi -static-libgcc -static-libstdc++ -mwindows

g++ %ALL_OBJS% %LIBS% -o bin\XeonCalc.exe
if %errorlevel% neq 0 (
    echo [ERROR] Linking failed!
    exit /b 1
)

strip bin\XeonCalc.exe

echo.
echo ======================================================================
echo [SUCCESS] XeonCalc.exe has been built successfully!
echo Binary Location: bin\XeonCalc.exe
echo ======================================================================
echo.

if "%1"=="--run" (
    echo [INFO] Launching XeonCalc...
    start "" "bin\XeonCalc.exe"
)
