#include "recommender/Trainer.h"
#include <iostream>
#include <fstream>

bool Trainer::trainModel(const arma::mat& data, const std::string& modelPath, size_t rank) {
    if (data.n_cols == 0) {
        std::cerr << "Error: Cannot train model with empty dataset." << std::endl;
        return false;
    }

    if (data.n_rows != 3) {
        std::cerr << "Error: Data matrix must have 3 rows (user_id, book_id, rating)." << std::endl;
        return false;
    }

    // Convert IDs to 0-based (mlpack CF assumes 0-based user/item indices)
    arma::mat adjustedData = data;
    adjustedData.row(0) -= 1;  // user IDs: 1-based -> 0-based
    adjustedData.row(1) -= 1;  // book IDs: 1-based -> 0-based

    // Determine data dimensions and cap rank to avoid decomposition issues
    size_t numUsers = static_cast<size_t>(adjustedData.row(0).max()) + 1;
    size_t numItems = static_cast<size_t>(adjustedData.row(1).max()) + 1;
    size_t maxRank = std::min(numUsers, numItems);
    if (maxRank > 1) maxRank -= 1;  // rank must be < min dimension
    if (rank > maxRank) {
        std::cout << "Note: Reducing rank from " << rank << " to " << maxRank
                  << " (limited by dataset dimensions: " << numUsers << " users, "
                  << numItems << " items)" << std::endl;
        rank = maxRank;
    }
    if (rank == 0) rank = 1;

    // Cap numUsersForSimilarity to available users
    size_t numUsersForSimilarity = std::min(static_cast<size_t>(5), numUsers);

    std::cout << "Training collaborative filtering model..." << std::endl;
    std::cout << "Dataset size: " << adjustedData.n_cols << " records" << std::endl;
    std::cout << "Users: " << numUsers << ", Items: " << numItems << std::endl;
    std::cout << "Rank: " << rank << std::endl;

    try {
        // Create CF model with specified rank
        // Using mlpack 4.x API: CFType<DecompositionPolicy, NormalizationType>
        // Defaults: NMFPolicy, NoNormalization
        mlpack::CFType<> model(adjustedData,
                               mlpack::NMFPolicy(),
                               numUsersForSimilarity,
                               rank);

        // Save the model
        mlpack::data::Save(modelPath, "cf_model", model, false);

        std::cout << "Model trained and saved to: " << modelPath << std::endl;
        return true;

    } catch (const std::exception& e) {
        std::cerr << "Error during model training: " << e.what() << std::endl;
        return false;
    }
}

bool Trainer::modelExists(const std::string& modelPath) {
    std::ifstream file(modelPath);
    return file.good();
}
