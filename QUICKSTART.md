# 🚀 Quick Start Guide - LMS-Recommender-CPP

Get this project **built and running in under 5 minutes** using MSYS2 (pre-built packages).

---

## 📋 Prerequisites

### 1️⃣ Install MSYS2 (C++ toolchain & package manager)

- Download from: https://www.msys2.org/
- Run the installer → use default path **`C:\msys64`**
- No Visual Studio required!

### 2️⃣ Install CMake

If you don't have CMake yet:
- Download from: https://cmake.org/download/
- Select "Windows x64 Installer"
- During installation: ✅ Check **"Add CMake to system PATH for all users"**
- **Restart your terminal after installation**

Verify: `cmake --version` should print the version.

---

## 🔧 Build in 3 Steps

Open **PowerShell** and run:

### Step 1: Install dependencies (~2 minutes)
```powershell
C:\msys64\usr\bin\pacman.exe -S --noconfirm `
    mingw-w64-ucrt-x86_64-mlpack `
    mingw-w64-ucrt-x86_64-armadillo `
    mingw-w64-ucrt-x86_64-cmake `
    mingw-w64-ucrt-x86_64-make
```

### Step 2: Configure & Build
```powershell
cd D:\projects\LMS-Recommender-CPP

# Add MSYS2 compilers to PATH
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH

# Configure
cmake -G "MinGW Makefiles" -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"

# Build
cmake --build build --config Release
```

### Step 3: Run
```powershell
# Must set PATH so the app finds its DLLs
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH
.\build\bin\lms_recommender.exe
```

> **Note:** The `$env:PATH` line is needed each time you open a new terminal.
> The executable is at `build\bin\lms_recommender.exe` (not in a `Release` subfolder).

---

## 🧪 How to Test Every Feature

When you run the app, you see this interactive menu:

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

The app auto-loads **3 sample users** and **5 sample books** on startup.

### Complete Test Walkthrough

#### 1. View Sample Data
- Press `5` → Lists 3 users (Alice, Bob, Charlie)
- Press `6` → Lists 5 books (Algorithms, Clean Code, Design Patterns, Pragmatic Programmer, Refactoring)

#### 2. Add New User
- Press `1` → Enter name: `David Lee`, email: `david@example.com`
- Press `5` → Verify 4 users now shown

#### 3. Add New Book
- Press `2` → Enter title: `The Art of Programming`, author: `Donald Knuth`
- Press `6` → Verify 6 books now shown

#### 4. Issue Books (create training data for ML)
Issue several books to different users:

| Press | User ID | Book ID | What happens |
|-------|---------|---------|-------------|
| `3` | `1` | `1` | Alice borrows "Intro to Algorithms" |
| `3` | `1` | `2` | Alice borrows "Clean Code" |
| `3` | `1` | `3` | Alice borrows "Design Patterns" |
| `3` | `2` | `3` | ❌ **Error: Book already issued** (correct!) |
| `3` | `2` | `4` | Bob borrows "Pragmatic Programmer" |
| `3` | `2` | `5` | Bob borrows "Refactoring" |
| `3` | `3` | `5` | ❌ **Error: Book already issued** (correct!) |
| `3` | `3` | `6` | Charlie borrows "Art of Programming" |
| `3` | `4` | `1` | ❌ **Error: Book already issued** (correct!) |
| `3` | `4` | `2` | ❌ **Error: Book already issued** (correct!) |
| `3` | `99`| `1` | ❌ **Error: User ID 99 not found** (correct!) |

> **Tip:** Issue at least 3-5 books across multiple users for the ML model to work well.

#### 5. Return a Book
- Press `4` → User ID: `1`, Book ID: `1`
- See: **"Book returned successfully."**
- Press `6` → Book 1 now shows **Available: Yes**

#### 6. View All Transactions
- Press `7` → Shows every issue/return with timestamps and status

#### 7. Train the ML Recommendation Model
- Press `8`
- Expected output:
  ```
  Loaded N records from CSV.
  Dataset statistics:
    Users: X
    Books: Y
    Ratings: N
  Training collaborative filtering model...
  Model trained and saved to: models/recommender.bin
  Model training completed successfully!
  ```

#### 8. Get Book Recommendations
- Press `9` → User ID: `1`, Number of recommendations: `3`
- Alice (who borrowed books 1,2,3) should get recommendations for books she **hasn't** read (e.g., books 4, 5, 6)
- Try again for User ID: `2` and `3` — each gets **different** personalized results!

#### 9. Exit
- Press `0` → Clean exit

### Feature Checklist

| # | Feature | Menu | Expected Result |
|---|---------|------|-----------------|
| 1 | List Users | `5` | Shows all users with ID, name, email |
| 2 | List Books | `6` | Shows all books with availability status |
| 3 | Add User | `1` | New user gets next available ID |
| 4 | Add Book | `2` | New book gets next available ID |
| 5 | Issue Book | `3` | Success → book marked unavailable |
| 6 | Duplicate Issue | `3` | Error: "Book is already issued" |
| 7 | Invalid User | `3` | Error: "User ID not found" |
| 8 | Return Book | `4` | Success → book marked available again |
| 9 | Transactions | `7` | All borrow/return records with dates |
| 10 | Train Model | `8` | Loads CSV, trains CF model, saves .bin |
| 11 | Recommendations | `9` | Personalized book suggestions per user |
| 12 | Exit | `0` | Clean shutdown |

---

## 📊 What the Code Does

### Library Management System (LMS)
- Manages users, books, and borrow transactions
- Stores data in-memory (std::map, std::vector)
- Logs every borrow action to `data/borrow_log.csv`

### Machine Learning Recommender
- **Algorithm:** Collaborative Filtering (Matrix Factorization)
- **Library:** mlpack (C++ ML library)
- **Process:**
  1. Reads CSV: `(user_id, book_id, 1)` → Armadillo matrix
  2. Trains CF model using mlpack
  3. Saves model to `models/recommender.bin`
  4. Loads model to predict top-N books for any user

### Data Flow
```
User issues book → CSV log → Train model → Get recommendations
```

---

## 🔍 Verify Installation

Check if everything is installed:

```powershell
# Check CMake
cmake --version
# Should show: cmake version 3.x.x or 4.x.x

# Check MSYS2 g++ compiler
& "C:\msys64\ucrt64\bin\g++.exe" --version
# Should show: g++ (Rev..., Built by MSYS2 project) 14.x.x

# Check mlpack is installed
Test-Path "C:\msys64\ucrt64\include\mlpack"
# Should show: True

# Check armadillo is installed
Test-Path "C:\msys64\ucrt64\include\armadillo"
# Should show: True

# Check the built executable
Test-Path ".\build\bin\lms_recommender.exe"
# Should show: True
```

---

## ❌ Troubleshooting

### "cmake not recognized"
- CMake not in PATH. Restart terminal after installing CMake.

### "Unable to find a valid Visual Studio instance" (vcpkg error)
- This means you don't have Visual Studio installed.
- **Fix:** Use the **MSYS2 method** above instead of vcpkg — no Visual Studio needed!

### Build fails with "mlpack not found"
- Ensure you passed `-DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"` to cmake
- Verify: `Test-Path "C:\msys64\ucrt64\include\mlpack"` → True

### DLL errors when running (`libstdc++-6.dll` not found, etc.)
- You forgot to add MSYS2 to PATH. Run this first:
  ```powershell
  $env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:PATH
  ```

### "Model training failed" or "chol(): decomposition failed"
- Issue books to at least **2-3 different users** before training
- The collaborative filtering model needs enough data to find patterns

### "No recommendations available"
- Train the model first (option `8`)
- Make sure different users have borrowed different books

---

## 📝 Summary

| Step | Command | Time |
|------|---------|------|
| 1. Install MSYS2 | msys2.org installer | 2 min |
| 2. Install deps | `pacman -S ...` (see above) | 2 min |
| 3. Build | `cmake -G "MinGW Makefiles" ...` | 1 min |
| 4. Run | `.\build\bin\lms_recommender.exe` | instant |

**Total setup time: ~5 minutes** (no Visual Studio needed!)

---

**Happy Coding! 🚀**
