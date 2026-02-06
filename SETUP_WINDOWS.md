# LMS-Recommender-CPP - Complete Setup Guide for Windows

## Step 1: Install CMake

### Option A: Using Chocolatey (Recommended - Fast)
# Open PowerShell as Administrator and run:
Set-ExecutionPolicy Bypass -Scope Process -Force
[System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))

# Then install CMake:
choco install cmake --installargs 'ADD_CMAKE_TO_PATH=System'

# Restart your terminal after installation

### Option B: Manual Download
# 1. Download CMake from: https://cmake.org/download/
# 2. Run the installer
# 3. During installation, select "Add CMake to system PATH for all users"
# 4. Restart your terminal

## Step 2: Install Visual Studio with C++ Support

# Download Visual Studio Community (Free): https://visualstudio.microsoft.com/downloads/
# During installation, select:
#   - "Desktop development with C++"
#   - This includes MSVC compiler

## Step 3: Install Dependencies using vcpkg

# Run these commands in PowerShell (in your project directory):

# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Install dependencies (this may take 30-60 minutes)
.\vcpkg install armadillo:x64-windows mlpack:x64-windows

# Go back to project directory
cd ..

## Step 4: Build the Project

# Configure CMake
cmake -B build -DCMAKE_TOOLCHAIN_FILE="./vcpkg/scripts/buildsystems/vcpkg.cmake"

# Build the project
cmake --build build --config Release

## Step 5: Run the Application

.\build\bin\Release\lms_recommender.exe

## Quick Test Commands

# After successful build, test these menu options:
# 1. Press 5 - List all users (should show 3 sample users)
# 2. Press 6 - List all books (should show 5 sample books)
# 3. Press 3 - Issue book (try: User ID: 1, Book ID: 1)
# 4. Press 3 - Issue book (try: User ID: 1, Book ID: 2)
# 5. Press 3 - Issue book (try: User ID: 2, Book ID: 3)
# 6. Press 8 - Train model (should train successfully)
# 7. Press 9 - Get recommendations (try: User ID: 1, Number: 5)
# 8. Press 0 - Exit

## Troubleshooting

# If you get "cmake not found" after installation:
# - Restart your terminal
# - Check PATH: $env:Path -split ';' | Select-String cmake

# If Visual Studio is not found:
# - Open "Visual Studio Installer"
# - Modify your installation
# - Add "Desktop development with C++"

# If vcpkg installation fails:
# - Ensure you have stable internet connection
# - Run PowerShell as Administrator
# - Try installing one package at a time
