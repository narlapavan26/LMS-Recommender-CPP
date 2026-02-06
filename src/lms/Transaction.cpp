#include "lms/Transaction.h"
#include <iostream>
#include <iomanip>

Transaction::Transaction(int userId, int bookId)
    : userId_(userId), bookId_(bookId), returned_(false) {
    issueDate_ = std::time(nullptr);
}

void Transaction::markReturned() {
    returned_ = true;
}

void Transaction::display() const {
    std::tm* timeinfo = std::localtime(&issueDate_);
    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    std::cout << "Transaction | User ID: " << userId_ 
              << " | Book ID: " << bookId_ 
              << " | Issue Date: " << buffer
              << " | Status: " << (returned_ ? "Returned" : "Borrowed")
              << std::endl;
}
