#pragma once

#include <string>
#include <ctime>

/**
 * @brief Represents a book borrowing transaction
 */
class Transaction {
public:
    /**
     * @brief Construct a new Transaction object
     * @param userId User who borrowed the book
     * @param bookId Book that was borrowed
     */
    Transaction(int userId, int bookId);

    // Getters
    int getUserId() const { return userId_; }
    int getBookId() const { return bookId_; }
    std::time_t getIssueDate() const { return issueDate_; }
    bool isReturned() const { return returned_; }

    /**
     * @brief Mark the book as returned
     */
    void markReturned();

    /**
     * @brief Display transaction information
     */
    void display() const;

private:
    int userId_;
    int bookId_;
    std::time_t issueDate_;
    bool returned_;
};
