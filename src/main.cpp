/**
 * @file main.cpp
 * @brief Main entry point for LMS-Recommender-CPP
 * 
 * A Library Management System with Machine Learning recommendations
 * using collaborative filtering (mlpack + Armadillo)
 */

#include <iostream>
#include <string>
#include <limits>
#include "recommender/DatasetBuilder.h"
#include "recommender/Trainer.h"
#include "recommender/Recommender.h"
#include "lms/LMSService.h"

// Constants
const std::string CSV_PATH = "data/borrow_log.csv";
const std::string MODEL_PATH = "models/recommender.bin";

/**
 * @brief Display the main menu
 */
void displayMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "   Library Management System + ML" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Add User" << std::endl;
    std::cout << "2. Add Book" << std::endl;
    std::cout << "3. Issue Book" << std::endl;
    std::cout << "4. Return Book" << std::endl;
    std::cout << "5. List All Users" << std::endl;
    std::cout << "6. List All Books" << std::endl;
    std::cout << "7. List All Transactions" << std::endl;
    std::cout << "8. Train Recommendation Model" << std::endl;
    std::cout << "9. Get Book Recommendations" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Enter your choice: ";
}

/**
 * @brief Clear input buffer
 */
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/**
 * @brief Get string input from user
 */
std::string getStringInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

/**
 * @brief Get integer input from user
 */
int getIntInput(const std::string& prompt) {
    std::cout << prompt;
    int value;
    while (!(std::cin >> value)) {
        std::cout << "Invalid input. Please enter a number: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    return value;
}

/**
 * @brief Handle adding a user
 */
void handleAddUser(LMSService& lms) {
    std::string name = getStringInput("Enter user name: ");
    std::string email = getStringInput("Enter user email: ");
    lms.addUser(name, email);
}

/**
 * @brief Handle adding a book
 */
void handleAddBook(LMSService& lms) {
    std::string title = getStringInput("Enter book title: ");
    std::string author = getStringInput("Enter book author: ");
    lms.addBook(title, author);
}

/**
 * @brief Handle issuing a book
 */
void handleIssueBook(LMSService& lms) {
    int userId = getIntInput("Enter user ID: ");
    int bookId = getIntInput("Enter book ID: ");
    lms.issueBook(userId, bookId);
}

/**
 * @brief Handle returning a book
 */
void handleReturnBook(LMSService& lms) {
    int userId = getIntInput("Enter user ID: ");
    int bookId = getIntInput("Enter book ID: ");
    lms.returnBook(userId, bookId);
}

/**
 * @brief Handle training the recommendation model
 */
void handleTrainModel() {
    std::cout << "\n--- Training Recommendation Model ---" << std::endl;
    
    // Load dataset
    arma::mat data;
    if (!DatasetBuilder::loadFromCSV(CSV_PATH, data)) {
        std::cerr << "Failed to load dataset." << std::endl;
        return;
    }

    // Get and display statistics
    int numUsers, numBooks, numRatings;
    DatasetBuilder::getDatasetStats(data, numUsers, numBooks, numRatings);
    std::cout << "Dataset statistics:" << std::endl;
    std::cout << "  Users: " << numUsers << std::endl;
    std::cout << "  Books: " << numBooks << std::endl;
    std::cout << "  Ratings: " << numRatings << std::endl;

    if (numRatings == 0) {
        std::cerr << "Cannot train model with no data. Please issue some books first." << std::endl;
        return;
    }

    // Train model
    if (Trainer::trainModel(data, MODEL_PATH, 5)) {
        std::cout << "Model training completed successfully!" << std::endl;
    } else {
        std::cerr << "Model training failed." << std::endl;
    }
}

/**
 * @brief Handle getting recommendations
 */
void handleGetRecommendations(LMSService& lms) {
    std::cout << "\n--- Get Book Recommendations ---" << std::endl;
    
    // Check if model exists
    if (!Trainer::modelExists(MODEL_PATH)) {
        std::cerr << "Model not found. Please train the model first (option 8)." << std::endl;
        return;
    }

    int userId = getIntInput("Enter user ID: ");

    // Verify user exists
    const User* user = lms.getUser(userId);
    if (user == nullptr) {
        std::cerr << "Error: User ID " << userId << " not found." << std::endl;
        return;
    }

    // Load model and get recommendations
    Recommender recommender;
    if (!recommender.loadModel(MODEL_PATH)) {
        std::cerr << "Failed to load model." << std::endl;
        return;
    }

    int numRecs = getIntInput("Enter number of recommendations (default 5): ");
    if (numRecs <= 0) numRecs = 5;

    std::vector<int> recommendations = recommender.getRecommendations(userId, numRecs);

    if (recommendations.empty()) {
        std::cout << "No recommendations available for this user." << std::endl;
        return;
    }

    std::cout << "\nTop " << recommendations.size() << " recommended books for " 
              << user->getName() << ":" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    for (size_t i = 0; i < recommendations.size(); ++i) {
        int bookId = recommendations[i];
        const Book* book = lms.getBook(bookId);
        
        if (book != nullptr) {
            std::cout << (i + 1) << ". ";
            book->display();
        } else {
            std::cout << (i + 1) << ". Book ID: " << bookId 
                      << " (details not found)" << std::endl;
        }
    }
    std::cout << "----------------------------------------" << std::endl;
}

/**
 * @brief Main function
 */
int main() {
    std::cout << "Initializing Library Management System..." << std::endl;
    
    // Initialize LMS
    LMSService lms(CSV_PATH);

    // Add some sample data for demonstration
    std::cout << "\nAdding sample data..." << std::endl;
    lms.addUser("Alice Johnson", "alice@example.com");
    lms.addUser("Bob Smith", "bob@example.com");
    lms.addUser("Charlie Brown", "charlie@example.com");
    
    lms.addBook("Introduction to Algorithms", "Cormen et al.");
    lms.addBook("Clean Code", "Robert Martin");
    lms.addBook("Design Patterns", "Gang of Four");
    lms.addBook("The Pragmatic Programmer", "Hunt & Thomas");
    lms.addBook("Refactoring", "Martin Fowler");

    std::cout << "Sample data added successfully!" << std::endl;

    // Main menu loop
    bool running = true;
    while (running) {
        displayMenu();
        
        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                handleAddUser(lms);
                break;
            case 2:
                handleAddBook(lms);
                break;
            case 3:
                handleIssueBook(lms);
                break;
            case 4:
                handleReturnBook(lms);
                break;
            case 5:
                lms.listUsers();
                break;
            case 6:
                lms.listBooks();
                break;
            case 7:
                lms.listTransactions();
                break;
            case 8:
                handleTrainModel();
                break;
            case 9:
                handleGetRecommendations(lms);
                break;
            case 0:
                std::cout << "Exiting... Thank you for using LMS!" << std::endl;
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }

    return 0;
}
