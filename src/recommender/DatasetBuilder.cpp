#include "recommender/DatasetBuilder.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <set>

bool DatasetBuilder::loadFromCSV(const std::string& csvPath, arma::mat& data) {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open CSV file: " << csvPath << std::endl;
        return false;
    }

    std::vector<int> userIds;
    std::vector<int> bookIds;
    std::vector<double> ratings;

    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        // Skip header line
        if (firstLine) {
            firstLine = false;
            continue;
        }

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        int userId, bookId;
        double rating;

        if (parseLine(line, userId, bookId, rating)) {
            userIds.push_back(userId);
            bookIds.push_back(bookId);
            ratings.push_back(rating);
        }
    }

    file.close();

    if (userIds.empty()) {
        std::cerr << "Warning: No data found in CSV file." << std::endl;
        data = arma::mat(3, 0); // Empty matrix with 3 rows
        return true;
    }

    // Create matrix: 3 rows (user_id, book_id, rating), N columns (number of records)
    data = arma::mat(3, userIds.size());
    
    for (size_t i = 0; i < userIds.size(); ++i) {
        data(0, i) = static_cast<double>(userIds[i]);
        data(1, i) = static_cast<double>(bookIds[i]);
        data(2, i) = ratings[i];
    }

    std::cout << "Loaded " << userIds.size() << " records from CSV." << std::endl;
    return true;
}

void DatasetBuilder::getDatasetStats(const arma::mat& data, int& numUsers, int& numBooks, int& numRatings) {
    if (data.n_cols == 0) {
        numUsers = 0;
        numBooks = 0;
        numRatings = 0;
        return;
    }

    std::set<int> uniqueUsers;
    std::set<int> uniqueBooks;

    for (size_t i = 0; i < data.n_cols; ++i) {
        uniqueUsers.insert(static_cast<int>(data(0, i)));
        uniqueBooks.insert(static_cast<int>(data(1, i)));
    }

    numUsers = static_cast<int>(uniqueUsers.size());
    numBooks = static_cast<int>(uniqueBooks.size());
    numRatings = static_cast<int>(data.n_cols);
}

bool DatasetBuilder::parseLine(const std::string& line, int& userId, int& bookId, double& rating) {
    std::stringstream ss(line);
    std::string token;
    std::vector<std::string> tokens;

    // Parse CSV line
    while (std::getline(ss, token, ',')) {
        tokens.push_back(token);
    }

    if (tokens.size() < 3) {
        return false;
    }

    try {
        userId = std::stoi(tokens[0]);
        bookId = std::stoi(tokens[1]);
        rating = std::stod(tokens[2]);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Warning: Failed to parse line: " << line << std::endl;
        return false;
    }
}
