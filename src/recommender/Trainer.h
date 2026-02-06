#pragma once

#include <string>
#include <mlpack.hpp>

/**
 * @brief Trains a collaborative filtering model
 */
class Trainer {
public:
    /**
     * @brief Train a collaborative filtering model
     * @param data Training data matrix (3 rows: user_id, book_id, rating)
     * @param modelPath Path to save the trained model
     * @param rank Rank for matrix factorization (default: 10)
     * @return true if successful, false otherwise
     */
    static bool trainModel(const arma::mat& data, 
                          const std::string& modelPath,
                          size_t rank = 10);

    /**
     * @brief Validate that model file exists
     * @param modelPath Path to the model file
     * @return true if model file exists, false otherwise
     */
    static bool modelExists(const std::string& modelPath);
};
