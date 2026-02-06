#pragma once

#include "Book.h"
#include "User.h"
#include "Transaction.h"
#include <vector>
#include <map>
#include <memory>
#include <string>

/**
 * @brief Main service class for Library Management System
 * Manages users, books, and transactions
 */
class LMSService {
public:
    /**
     * @brief Construct a new LMSService object
     * @param csvPath Path to the borrow log CSV file
     */
    explicit LMSService(const std::string& csvPath = "data/borrow_log.csv");

    /**
     * @brief Add a new user to the system
     * @param name User's name
     * @param email User's email
     * @return User ID if successful, -1 otherwise
     */
    int addUser(const std::string& name, const std::string& email);

    /**
     * @brief Add a new book to the system
     * @param title Book title
     * @param author Book author
     * @return Book ID if successful, -1 otherwise
     */
    int addBook(const std::string& title, const std::string& author);

    /**
     * @brief Issue a book to a user
     * @param userId User ID
     * @param bookId Book ID
     * @return true if successful, false otherwise
     */
    bool issueBook(int userId, int bookId);

    /**
     * @brief Return a book from a user
     * @param userId User ID
     * @param bookId Book ID
     * @return true if successful, false otherwise
     */
    bool returnBook(int userId, int bookId);

    /**
     * @brief List all users in the system
     */
    void listUsers() const;

    /**
     * @brief List all books in the system
     */
    void listBooks() const;

    /**
     * @brief List all transactions
     */
    void listTransactions() const;

    /**
     * @brief Get a user by ID
     * @param userId User ID
     * @return Pointer to user if found, nullptr otherwise
     */
    const User* getUser(int userId) const;

    /**
     * @brief Get a book by ID
     * @param bookId Book ID
     * @return Pointer to book if found, nullptr otherwise
     */
    const Book* getBook(int bookId) const;

private:
    std::map<int, User> users_;
    std::map<int, Book> books_;
    std::vector<Transaction> transactions_;
    std::string csvPath_;
    int nextUserId_;
    int nextBookId_;

    /**
     * @brief Log a borrow action to CSV file
     * @param userId User ID
     * @param bookId Book ID
     * @return true if successful, false otherwise
     */
    bool logBorrowToCSV(int userId, int bookId);

    /**
     * @brief Find active transaction for a user and book
     * @param userId User ID
     * @param bookId Book ID
     * @return Pointer to transaction if found, nullptr otherwise
     */
    Transaction* findActiveTransaction(int userId, int bookId);
};
