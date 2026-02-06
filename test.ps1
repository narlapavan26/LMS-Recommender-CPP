# Simple Test Script for LMS-Recommender-CPP
# This script tests basic functionality without interactive input

Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "  LMS-Recommender-CPP Test Script" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

# Check if executable exists
$exePath = ".\build\bin\Release\lms_recommender.exe"
if (-not (Test-Path $exePath)) {
    Write-Host "✗ Executable not found at: $exePath" -ForegroundColor Red
    Write-Host "Please build the project first by running: .\setup.ps1" -ForegroundColor Yellow
    exit 1
}

Write-Host "✓ Executable found" -ForegroundColor Green
Write-Host ""

# Check data directory
if (-not (Test-Path ".\data")) {
    Write-Host "Creating data directory..." -ForegroundColor Yellow
    New-Item -ItemType Directory -Path ".\data" | Out-Null
}

# Check CSV file
if (-not (Test-Path ".\data\borrow_log.csv")) {
    Write-Host "Creating borrow_log.csv..." -ForegroundColor Yellow
    Set-Content -Path ".\data\borrow_log.csv" -Value "user_id,book_id,rating"
}

# Check models directory
if (-not (Test-Path ".\models")) {
    Write-Host "Creating models directory..." -ForegroundColor Yellow
    New-Item -ItemType Directory -Path ".\models" | Out-Null
}

Write-Host "✓ All directories and files ready" -ForegroundColor Green
Write-Host ""

Write-Host "==========================================" -ForegroundColor Green
Write-Host "  Ready to run!" -ForegroundColor Green
Write-Host "==========================================" -ForegroundColor Green
Write-Host ""
Write-Host "Starting the application..." -ForegroundColor Cyan
Write-Host ""
Write-Host "The application will start with sample data." -ForegroundColor Yellow
Write-Host ""
Write-Host "Recommended test workflow:" -ForegroundColor Cyan
Write-Host "  1. Press 5 - View all users (3 sample users)" -ForegroundColor White
Write-Host "  2. Press 6 - View all books (5 sample books)" -ForegroundColor White
Write-Host "  3. Press 3 - Issue book: User ID=1, Book ID=1" -ForegroundColor White
Write-Host "  4. Press 3 - Issue book: User ID=1, Book ID=2" -ForegroundColor White
Write-Host "  5. Press 3 - Issue book: User ID=2, Book ID=1" -ForegroundColor White
Write-Host "  6. Press 3 - Issue book: User ID=2, Book ID=3" -ForegroundColor White
Write-Host "  7. Press 3 - Issue book: User ID=3, Book ID=2" -ForegroundColor White
Write-Host "  8. Press 7 - View transactions" -ForegroundColor White
Write-Host "  9. Press 8 - Train ML model (requires 5+ borrows)" -ForegroundColor White
Write-Host " 10. Press 9 - Get recommendations: User ID=1, Count=3" -ForegroundColor White
Write-Host " 11. Press 0 - Exit" -ForegroundColor White
Write-Host ""
Write-Host "Press Enter to launch the application..." -ForegroundColor Yellow
$null = Read-Host

# Launch the application
& $exePath
