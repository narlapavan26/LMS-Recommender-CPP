@echo off
REM Build script using Visual Studio Developer Command Prompt

echo ==========================================
echo   LMS-Recommender-CPP Build Script
echo ==========================================
echo.

REM Find VS installation
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do (
  set "VS_PATH=%%i"
)

if "%VS_PATH%"=="" (
    echo [X] Visual Studio not found!
    echo Please install Visual Studio with C++ workload
    pause
    exit /b 1
)

echo [OK] Found Visual Studio at: %VS_PATH%
echo.

REM Initialize VS environment
call "%VS_PATH%\Common7\Tools\VsDevCmd.bat"

echo.
echo [1/3] Installing dependencies with vcpkg...
echo This may take 30-60 minutes...
echo.

cd /d "%~dp0"
vcpkg\vcpkg install armadillo:x64-windows mlpack:x64-windows

if %ERRORLEVEL% NEQ 0 (
    echo [X] Failed to install dependencies
    pause
    exit /b 1
)

echo.
echo [2/3] Configuring CMake...
cmake -B build -DCMAKE_TOOLCHAIN_FILE="./vcpkg/scripts/buildsystems/vcpkg.cmake"

if %ERRORLEVEL% NEQ 0 (
    echo [X] CMake configuration failed
    pause
    exit /b 1
)

echo.
echo [3/3] Building project...
cmake --build build --config Release

if %ERRORLEVEL% NEQ 0 (
    echo [X] Build failed
    pause
    exit /b 1
)

echo.
echo ==========================================
echo   [OK] Build successful!
echo ==========================================
echo.
echo To run: .\build\bin\Release\lms_recommender.exe
echo.
pause
