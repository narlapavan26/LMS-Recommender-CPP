# Quick Setup Guide for LMS-Recommender-CPP

## Current Issue
The project requires Armadillo and mlpack C++ libraries. vcpkg (the package manager) needs Visual Studio Build Tools to compile these.

## Quick Solution (15 minutes)

### Step 1: Install Visual Studio Build Tools
1. Download: https://aka.ms/vs/17/release/vs_BuildTools.exe
2. Run the installer
3. Select "Desktop development with C++"
4. Click Install (takes ~10 minutes)

### Step 2: Build the Project
After installing, run in PowerShell:
```powershell
cd d:\projects\LMS-Recommender-CPP
.\build_vs.bat
```

This will:
- Install dependencies (30-60 min first time, cached after)
- Build the project
- Create the executable

### Step 3: Run
```powershell
.\build\bin\Release\lms_recommender.exe
```

## Alternative: Pre-built Demo (if you want to see it working immediately)
You could download pre-compiled versions of the dependencies, but the above method is cleaner and more reliable for future builds.

## What the project does:
- Library Management: Add users, books, issue/return books
- ML Recommendations: Trains a model on borrowing history to recommend books

