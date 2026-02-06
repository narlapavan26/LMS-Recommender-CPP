# LMS-Recommender-CPP

A **Library Management System** with **Machine Learning-based Book Recommendations** built in modern C++17.

This project combines traditional library management features with collaborative filtering using **mlpack** and **Armadillo** to provide intelligent book recommendations based on borrowing patterns.

## Features

### Library Management System (LMS)
- ✅ Add users and books
- ✅ Issue books to users
- ✅ Return books
- ✅ List all users, books, and transactions
- ✅ Automatic logging of borrow actions to CSV

### Machine Learning Recommendations
- ✅ Collaborative filtering using mlpack
- ✅ Train recommendation model from borrow history
- ✅ Get top-N book recommendations for any user
- ✅ Persistent model storage

### Engineering
- ✅ Clean, readable C++17 code
- ✅ Cross-platform (Windows & Linux)
- ✅ CMake build system
- ✅ GitHub Actions CI/CD pipeline

## Project Structure

```
LMS-Recommender-CPP/
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # This file
├── .github/
│   └── workflows/
│       └── ci.yml              # GitHub Actions CI pipeline
├── data/
│   └── borrow_log.csv          # Borrow history (user_id, book_id, rating)
├── models/
│   └── recommender.bin         # Trained model (generated)
└── src/
    ├── main.cpp                # Console application entry point
    ├── lms/                    # Library Management System
    │   ├── Book.h/.cpp         # Book entity
    │   ├── User.h/.cpp         # User entity
    │   ├── Transaction.h/.cpp  # Transaction entity
    │   └── LMSService.h/.cpp   # Main LMS service
    └── recommender/            # ML Recommendation Engine
        ├── DatasetBuilder.h/.cpp   # CSV to Armadillo matrix
        ├── Trainer.h/.cpp          # Model training
        └── Recommender.h/.cpp      # Recommendation generation
```

## Prerequisites

### Required Dependencies
- **C++17 compiler** (GCC 7+, Clang 5+, or MSVC 2017+)
- **CMake** 3.15 or higher
- **Armadillo** (Linear algebra library)
- **mlpack 4.x** (Machine learning library, header-only)

## Building on Windows

### Option 1: Using MSYS2 (Recommended — Fastest Setup)

MSYS2 provides a Linux-like package manager on Windows with pre-built binaries, so you don't need to compile dependencies from source.

1. **Install MSYS2** (if not already installed):
   - Download from: https://www.msys2.org/
   - Run the installer, use default path `C:\msys64`

2. **Install CMake** (if not already installed):
   - Download from: https://cmake.org/download/
   - During installation: ✅ Check **"Add CMake to system PATH"**
   - Or install via MSYS2: see step 3

3. **Install all dependencies** (open PowerShell):
   ```powershell
   C:\msys64\usr\bin\pacman.exe -S --noconfirm `
       mingw-w64-ucrt-x86_64-mlpack `
       mingw-w64-ucrt-x86_64-armadillo `
       mingw-w64-ucrt-x86_64-cmake `
       mingw-w64-ucrt-x86_64-make
   ```
   This installs mlpack 4.x, Armadillo, CMake, and Make in ~2 minutes.

4. **Build the project**:
   ```powershell
   cd D:\projects\LMS-Recommender-CPP

   # Add MSYS2 to PATH for this session
   $env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH

   # Configure & build
   cmake -G "MinGW Makefiles" -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"
   cmake --build build --config Release
   ```

5. **Run the application**:
   ```powershell
   # MSYS2 must be in PATH so the app can find its DLLs
   $env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH
   .\build\bin\lms_recommender.exe
   ```

### Option 2: Using vcpkg + Visual Studio

Requires **Visual Studio** with "Desktop development with C++" workload.

1. **Install vcpkg** (if not already installed):
   ```powershell
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg integrate install
   ```

2. **Install dependencies** (takes 30-60 minutes — builds from source):
   ```powershell
   .\vcpkg install armadillo:x64-windows mlpack:x64-windows
   ```

3. **Build the project**:
   ```powershell
   cd D:\projects\LMS-Recommender-CPP
   cmake -B build -DCMAKE_TOOLCHAIN_FILE="./vcpkg/scripts/buildsystems/vcpkg.cmake"
   cmake --build build --config Release
   ```

4. **Run the application**:
   ```powershell
   .\build\bin\Release\lms_recommender.exe
   ```

## Building on Linux

### Ubuntu/Debian

1. **Install dependencies**:
   ```bash
   sudo apt-get update
   sudo apt-get install -y cmake g++ libarmadillo-dev libmlpack-dev
   ```

2. **Clone and build the project**:
   ```bash
   git clone <repository-url>
   cd LMS-Recommender-CPP
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```

3. **Run the application**:
   ```bash
   ./build/bin/lms_recommender
   ```

### Fedora/RHEL

1. **Install dependencies**:
   ```bash
   sudo dnf install cmake gcc-c++ armadillo-devel mlpack-devel
   ```

2. **Build** (same as Ubuntu)

### Arch Linux

1. **Install dependencies**:
   ```bash
   sudo pacman -S cmake gcc armadillo mlpack
   ```

2. **Build** (same as Ubuntu)

## Usage

### Console Menu

When you run the application, you'll see an interactive menu:

```
========================================
   Library Management System + ML
========================================
1. Add User
2. Add Book
3. Issue Book
4. Return Book
5. List All Users
6. List All Books
7. List All Transactions
8. Train Recommendation Model
9. Get Book Recommendations
0. Exit
========================================
```

### Sample Workflow

1. **Start the application** - Sample users and books are automatically added
2. **Issue books** (Option 3) - Borrow some books for different users
3. **Train the model** (Option 8) - Generate the recommendation model
4. **Get recommendations** (Option 9) - See personalized book suggestions

### Example Session

```
1. Issue book ID 1 to user ID 1
2. Issue book ID 2 to user ID 1
3. Issue book ID 3 to user ID 2
4. Issue book ID 1 to user ID 3
5. Train model (Option 8)
6. Get recommendations for user 2 (Option 9)
   → The system will recommend books similar to what user 2 has borrowed
```

## How It Works

### Data Flow

1. **Borrow Action** → Logged to `data/borrow_log.csv` as `(user_id, book_id, 1)`
2. **Training** → CSV loaded into Armadillo matrix → mlpack CF model trained → Saved to `models/recommender.bin`
3. **Recommendation** → Model loaded → User ID provided → Top-N books returned

### Machine Learning

The system uses **Collaborative Filtering** (CF) from mlpack:
- **Algorithm**: Matrix Factorization
- **Input**: User-Item interaction matrix (who borrowed what)
- **Output**: Predicted ratings for all user-book pairs
- **Recommendation**: Top-N items with highest predicted ratings

### CSV Format

The borrow log follows this format:
```csv
user_id,book_id,rating
1,1,1
1,2,1
2,3,1
```

Where `rating=1` indicates a borrow action (implicit feedback).

## CI/CD Pipeline

GitHub Actions automatically:
- ✅ Builds on **Ubuntu** and **Windows**
- ✅ Installs dependencies
- ✅ Compiles the project
- ✅ Validates build artifacts
- ✅ Fails on compilation errors

See [.github/workflows/ci.yml](.github/workflows/ci.yml) for details.

## Architecture

### Design Principles
- **Separation of Concerns**: LMS and ML modules are independent
- **RAII**: Automatic resource management
- **Const-correctness**: Immutable data where appropriate
- **Error Handling**: Graceful error messages for invalid operations
- **Cross-platform**: No OS-specific code

### Key Classes

| Class | Purpose |
|-------|---------|
| `LMSService` | Manages users, books, and transactions |
| `DatasetBuilder` | Loads CSV data into Armadillo matrices |
| `Trainer` | Trains and saves CF models |
| `Recommender` | Loads models and generates recommendations |

## Limitations & Future Enhancements

### Current Limitations
- In-memory storage (no database persistence)
- Simple collaborative filtering (no content-based features)
- No user authentication
- No concurrent access handling

### Potential Enhancements
- Add SQLite for persistent storage
- Implement hybrid recommendation (collaborative + content-based)
- Add book search and filtering
- Export recommendations to file
- Add model evaluation metrics (RMSE, Precision@K)
- Web GUI with REST API

## Troubleshooting

### Build Errors

**Error: "mlpack not found" or "Could not find mlpack headers"**
- Windows (MSYS2): Run `C:\msys64\usr\bin\pacman.exe -S mingw-w64-ucrt-x86_64-mlpack`
- Windows (vcpkg): Run `vcpkg install mlpack:x64-windows` (requires Visual Studio)
- Linux: Install `libmlpack-dev` (Ubuntu) or `mlpack` (Arch)
- Make sure to pass `-DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"` when using MSYS2

**Error: "armadillo not found"**
- Windows (MSYS2): Run `C:\msys64\usr\bin\pacman.exe -S mingw-w64-ucrt-x86_64-armadillo`
- Windows (vcpkg): Run `vcpkg install armadillo:x64-windows`
- Linux: `sudo apt-get install libarmadillo-dev`

**Error: "Unable to find a valid Visual Studio instance"**
- This happens when using vcpkg without Visual Studio installed
- **Fix:** Use the MSYS2 method instead (Option 1 above), or install Visual Studio with C++ workload

**Error: "M_SQRT2 was not declared" / math constant errors**
- The CMakeLists.txt already adds `_USE_MATH_DEFINES` on Windows. If you modified the build, ensure this define is present.

### Runtime Errors

**Error: "Could not open CSV file"**
- Solution: Ensure `data/` directory exists with `borrow_log.csv`
- The program creates this automatically on first run

**Error: "Model not found"**
- Solution: Train the model first using option 8 in the menu
- Ensure you have issued at least a few books before training

**Error: "No recommendations available" or "chol(): decomposition failed"**
- Solution: Issue books to at least 2-3 different users before training
- The ML model needs enough data points to find patterns
- The system auto-caps the rank to dataset size, but very small datasets may still fail

**DLL errors when running the .exe ("missing libstdc++-6.dll" etc.)**
- Solution (MSYS2 build): Add MSYS2 to PATH before running:
  ```powershell
  $env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH
  .\build\bin\lms_recommender.exe
  ```

## Contributing

Contributions are welcome! This project is designed to be educational and easy to understand. When contributing:
- Follow the existing code style
- Keep code simple and well-commented
- Ensure cross-platform compatibility
- Add tests for new features

## License

This project is provided as-is for educational purposes.

## Author

Created as a demonstration of C++17, CMake, mlpack, and modern software engineering practices.

## Acknowledgments

- **mlpack**: Fast, flexible machine learning library
- **Armadillo**: Linear algebra library for C++
- **vcpkg**: C++ package manager for Windows

---

**Happy Coding! 📚🤖**
