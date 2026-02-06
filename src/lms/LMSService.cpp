#include "lms/LMSService.h"
#include <iostream>
#include <fstream>
#include <algorithm>

LMSService::LMSService(const std::string& csvPath)
    : csvPath_(csvPath), nextUserId_(1), nextBookId_(1) {
    // Initialize CSV file if it doesn't exist
    std::ifstream testFile(csvPath_);
    if (!testFile.good()) {
        std::ofstream outFile(csvPath_);
        if (outFile.is_open()) {
            outFile << "user_id,book_id,rating\n";
            outFile.close();
        }
    }
}

int LMSService::addUser(const std::string& name, const std::string& email) {
    if (name.empty() || email.empty()) {
        std::cerr << "Error: User name and email cannot be empty." << std::endl;
        return -1;
    }

    int userId = nextUserId_++;
    users_.emplace(userId, User(userId, name, email));
    std::cout << "User added successfully with ID: " << userId << std::endl;
    return userId;
}

int LMSService::addBook(const std::string& title, const std::string& author) {
    if (title.empty() || author.empty()) {
        std::cerr << "Error: Book title and author cannot be empty." << std::endl;
        return -1;
    }

    int bookId = nextBookId_++;
    books_.emplace(bookId, Book(bookId, title, author, true));
    std::cout << "Book added successfully with ID: " << bookId << std::endl;
    return bookId;
}

bool LMSService::issueBook(int userId, int bookId) {
    // Check if user exists
    auto userIt = users_.find(userId);
    if (userIt == users_.end()) {
        std::cerr << "Error: User ID " << userId << " not found." << std::endl;
        return false;
    }

    // Check if book exists
    auto bookIt = books_.find(bookId);
    if (bookIt == books_.end()) {
        std::cerr << "Error: Book ID " << bookId << " not found." << std::endl;
        return false;
    }

    // Check if book is available
    if (!bookIt->second.isAvailable()) {
        std::cerr << "Error: Book is already issued." << std::endl;
        return false;
    }

    // Issue the book
    bookIt->second.setAvailable(false);
    transactions_.emplace_back(userId, bookId);

    // Log to CSV
    if (!logBorrowToCSV(userId, bookId)) {
        std::cerr << "Warning: Failed to log transaction to CSV." << std::endl;
    }

    std::cout << "Book issued successfully to user " << userId << std::endl;
    return true;
}

bool LMSService::returnBook(int userId, int bookId) {
    // Check if user exists
    auto userIt = users_.find(userId);
    if (userIt == users_.end()) {
        std::cerr << "Error: User ID " << userId << " not found." << std::endl;
        return false;
    }

    // Check if book exists
    auto bookIt = books_.find(bookId);
    if (bookIt == books_.end()) {
        std::cerr << "Error: Book ID " << bookId << " not found." << std::endl;
        return false;
    }

    // Find the active transaction
    Transaction* transaction = findActiveTransaction(userId, bookId);
    if (transaction == nullptr) {
        std::cerr << "Error: No active transaction found for this user and book." << std::endl;
        return false;
    }

    // Return the book
    transaction->markReturned();
    bookIt->second.setAvailable(true);

    std::cout << "Book returned successfully." << std::endl;
    return true;
}

void LMSService::listUsers() const {
    if (users_.empty()) {
        std::cout << "No users in the system." << std::endl;
        return;
    }

    std::cout << "\n=== Users ===" << std::endl;
    for (const auto& pair : users_) {
        pair.second.display();
    }
    std::cout << std::endl;
}

void LMSService::listBooks() const {
    if (books_.empty()) {
        std::cout << "No books in the system." << std::endl;
        return;
    }

    std::cout << "\n=== Books ===" << std::endl;
    for (const auto& pair : books_) {
        pair.second.display();
    }
    std::cout << std::endl;
}

void LMSService::listTransactions() const {
    if (transactions_.empty()) {
        std::cout << "No transactions in the system." << std::endl;
        return;
    }

    std::cout << "\n=== Transactions ===" << std::endl;
    for (const auto& transaction : transactions_) {
        transaction.display();
    }
    std::cout << std::endl;
}

const User* LMSService::getUser(int userId) const {
    auto it = users_.find(userId);
    if (it != users_.end()) {
        return &(it->second);
    }
    return nullptr;
}

const Book* LMSService::getBook(int bookId) const {
    auto it = books_.find(bookId);
    if (it != books_.end()) {
        return &(it->second);
    }
    return nullptr;
}

bool LMSService::logBorrowToCSV(int userId, int bookId) {
    std::ofstream outFile(csvPath_, std::ios::app);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open CSV file for writing: " << csvPath_ << std::endl;
        return false;
    }

    // Log as: user_id, book_id, rating (1 for borrowed)
    outFile << userId << "," << bookId << ",1\n";
    outFile.close();
    return true;
}

Transaction* LMSService::findActiveTransaction(int userId, int bookId) {
    // Find the most recent non-returned transaction for this user and book
    for (auto it = transactions_.rbegin(); it != transactions_.rend(); ++it) {
        if (it->getUserId() == userId && it->getBookId() == bookId && !it->isReturned()) {
            return &(*it);
        }
    }
    return nullptr;
}
