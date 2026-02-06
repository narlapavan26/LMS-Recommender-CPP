# Automated Setup Script for LMS-Recommender-CPP
# Run this script in PowerShell

Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "  LMS-Recommender-CPP Setup Script" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

# Check if running as Administrator
$isAdmin = ([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
if (-not $isAdmin) {
    Write-Host "Warning: Not running as Administrator. Some operations may fail." -ForegroundColor Yellow
    Write-Host "Consider running PowerShell as Administrator." -ForegroundColor Yellow
    Write-Host ""
}

# Step 1: Check CMake
Write-Host "[1/5] Checking CMake installation..." -ForegroundColor Green
$cmakeInstalled = Get-Command cmake -ErrorAction SilentlyContinue
if ($cmakeInstalled) {
    $cmakeVersion = cmake --version | Select-Object -First 1
    Write-Host "  [OK] CMake found: $cmakeVersion" -ForegroundColor Green
} else {
    Write-Host "  [X] CMake NOT found!" -ForegroundColor Red
    Write-Host ""
    Write-Host "Please install CMake using one of these methods:" -ForegroundColor Yellow
    Write-Host "  1. Chocolatey: choco install cmake --installargs 'ADD_CMAKE_TO_PATH=System'" -ForegroundColor Yellow
    Write-Host "  2. Direct download: https://cmake.org/download/" -ForegroundColor Yellow
    Write-Host "  3. Or run: winget install Kitware.CMake" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "After installing, RESTART your terminal and run this script again." -ForegroundColor Yellow
    exit 1
}

# Step 2: Check Visual Studio / MSVC
Write-Host ""
Write-Host "[2/5] Checking C++ compiler..." -ForegroundColor Green
$vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (Test-Path $vsWhere) {
    $vsInstances = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64
    if ($vsInstances) {
        Write-Host "  [OK] Visual Studio with C++ tools found" -ForegroundColor Green
    } else {
        Write-Host "  [X] Visual Studio C++ tools NOT found!" -ForegroundColor Red
        Write-Host "  Please install Visual Studio with Desktop development with C++ workload" -ForegroundColor Yellow
        Write-Host "  Download: https://visualstudio.microsoft.com/downloads/" -ForegroundColor Yellow
    }
} else {
    Write-Host "  ? Visual Studio not detected (checking alternative compilers...)" -ForegroundColor Yellow
    $gccInstalled = Get-Command g++ -ErrorAction SilentlyContinue
    if ($gccInstalled) {
        Write-Host "  [OK] GCC compiler found" -ForegroundColor Green
    } else {
        Write-Host "  [X] No C++ compiler found!" -ForegroundColor Red
        Write-Host "  Please install Visual Studio or MinGW" -ForegroundColor Yellow
    }
}

# Step 3: Check vcpkg
Write-Host ""
Write-Host "[3/5] Checking vcpkg..." -ForegroundColor Green
if (Test-Path ".\vcpkg\vcpkg.exe") {
    Write-Host "  [OK] vcpkg found in current directory" -ForegroundColor Green
} else {
    Write-Host "  [X] vcpkg NOT found" -ForegroundColor Yellow
    Write-Host "  Setting up vcpkg..." -ForegroundColor Yellow
    
    if (Test-Path ".\vcpkg") {
        Write-Host "  vcpkg directory exists, skipping clone..." -ForegroundColor Yellow
    } else {
        Write-Host "  Cloning vcpkg repository..." -ForegroundColor Yellow
        git clone https://github.com/Microsoft/vcpkg.git
        if ($LASTEXITCODE -ne 0) {
            Write-Host "  [X] Failed to clone vcpkg. Please check your internet connection." -ForegroundColor Red
            exit 1
        }
    }
    
    Write-Host "  Bootstrapping vcpkg..." -ForegroundColor Yellow
    cd vcpkg
    .\bootstrap-vcpkg.bat
    if ($LASTEXITCODE -ne 0) {
        Write-Host "  [X] Failed to bootstrap vcpkg" -ForegroundColor Red
        cd ..
        exit 1
    }
    cd ..
    Write-Host "  [OK] vcpkg setup complete!" -ForegroundColor Green
}

# Step 4: Check dependencies
Write-Host ""
Write-Host "[4/5] Checking dependencies (Armadillo and mlpack)..." -ForegroundColor Green
$armadilloInstalled = Test-Path ".\vcpkg\installed\x64-windows\include\armadillo"
$mlpackInstalled = Test-Path ".\vcpkg\installed\x64-windows\include\mlpack"

if (-not $armadilloInstalled -or -not $mlpackInstalled) {
    Write-Host "  Installing dependencies (this may take 30-60 minutes)..." -ForegroundColor Yellow
    Write-Host "  Please be patient..." -ForegroundColor Yellow
    
    .\vcpkg\vcpkg install armadillo:x64-windows mlpack:x64-windows
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "  [X] Failed to install dependencies" -ForegroundColor Red
        exit 1
    }
    Write-Host "  [OK] Dependencies installed!" -ForegroundColor Green
} else {
    Write-Host "  [OK] Armadillo found" -ForegroundColor Green
    Write-Host "  [OK] mlpack found" -ForegroundColor Green
}

# Step 5: Build the project
Write-Host ""
Write-Host "[5/5] Building the project..." -ForegroundColor Green

# Clean old build if exists
if (Test-Path ".\build") {
    Write-Host "  Cleaning old build directory..." -ForegroundColor Yellow
    Remove-Item -Recurse -Force .\build -ErrorAction SilentlyContinue
}

Write-Host "  Configuring CMake..." -ForegroundColor Yellow
cmake -B build -DCMAKE_TOOLCHAIN_FILE="./vcpkg/scripts/buildsystems/vcpkg.cmake"

if ($LASTEXITCODE -ne 0) {
    Write-Host "  [X] CMake configuration failed!" -ForegroundColor Red
    exit 1
}

Write-Host "  Building (Release mode)..." -ForegroundColor Yellow
cmake --build build --config Release

if ($LASTEXITCODE -ne 0) {
    Write-Host "  [X] Build failed!" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "==========================================" -ForegroundColor Green
Write-Host "  [OK] Build successful!" -ForegroundColor Green
Write-Host "==========================================" -ForegroundColor Green
Write-Host ""
Write-Host "To run the application:" -ForegroundColor Cyan
Write-Host "  .\build\bin\Release\lms_recommender.exe" -ForegroundColor Yellow
Write-Host ""
Write-Host "Quick test workflow:" -ForegroundColor Cyan
Write-Host "  1. List users (option 5)" -ForegroundColor White
Write-Host "  2. List books (option 6)" -ForegroundColor White
Write-Host "  3. Issue some books (option 3)" -ForegroundColor White
Write-Host "  4. Train model (option 8)" -ForegroundColor White
Write-Host "  5. Get recommendations (option 9)" -ForegroundColor White
Write-Host ""
