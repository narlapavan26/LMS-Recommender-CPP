#pragma once

#include <string>
#include <mlpack/core.hpp>

/**
 * @brief Builds dataset from CSV for machine learning
 */
class DatasetBuilder {
public:
    /**
     * @brief Load borrow log from CSV file
     * @param csvPath Path to the CSV file
     * @param data Output matrix containing the data
     * @return true if successful, false otherwise
     */
    static bool loadFromCSV(const std::string& csvPath, arma::mat& data);

    /**
     * @brief Get statistics about the loaded dataset
     * @param data The dataset matrix
     * @param numUsers Output: number of unique users
     * @param numBooks Output: number of unique books
     * @param numRatings Output: number of ratings
     */
    static void getDatasetStats(const arma::mat& data, int& numUsers, int& numBooks, int& numRatings);

private:
    /**
     * @brief Parse a line from CSV
     * @param line Line to parse
     * @param userId Output: user ID
     * @param bookId Output: book ID
     * @param rating Output: rating value
     * @return true if successful, false otherwise
     */
    static bool parseLine(const std::string& line, int& userId, int& bookId, double& rating);
};
