#include "recommender/Recommender.h"
#include <iostream>
#include <algorithm>

Recommender::Recommender() : modelLoaded_(false) {
}

Recommender::~Recommender() = default;

bool Recommender::loadModel(const std::string& modelPath) {
    try {
        std::cout << "Loading model from: " << modelPath << std::endl;
        
        model_ = std::make_unique<mlpack::CFType<>>();
        mlpack::data::Load(modelPath, "cf_model", *model_, false);
        
        modelLoaded_ = true;
        std::cout << "Model loaded successfully." << std::endl;
        return true;

    } catch (const std::exception& e) {
        std::cerr << "Error loading model: " << e.what() << std::endl;
        modelLoaded_ = false;
        return false;
    }
}

std::vector<int> Recommender::getRecommendations(int userId, size_t numRecommendations) {
    std::vector<int> recommendations;

    if (!modelLoaded_) {
        std::cerr << "Error: Model not loaded. Please train or load a model first." << std::endl;
        return recommendations;
    }

    try {
        // Convert 1-based userId to 0-based index for mlpack
        size_t userIndex = static_cast<size_t>(userId - 1);

        // Get recommendations from the model
        // mlpack 4.x: GetRecommendations takes Mat<size_t> and Col<size_t> for users
        arma::Mat<size_t> recommendationMatrix;
        arma::Col<size_t> users = { userIndex };
        model_->GetRecommendations(numRecommendations, recommendationMatrix, users);

        // Convert to vector of ints (0-based item IDs → 1-based book IDs)
        // recommendationMatrix has shape (numRecommendations x numUsers)
        // We queried for 1 user, so column 0 has the recommendations
        // Filter out invalid IDs (mlpack may return placeholder IDs beyond dataset range)
        size_t numItems = model_->CleanedData().n_rows;
        for (size_t i = 0; i < recommendationMatrix.n_rows; ++i) {
            size_t itemIndex = recommendationMatrix(i, 0);
            if (itemIndex < numItems) {
                recommendations.push_back(static_cast<int>(itemIndex) + 1);
            }
        }

        std::cout << "Generated " << recommendations.size() 
                  << " recommendations for user " << userId << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error generating recommendations: " << e.what() << std::endl;
    }

    return recommendations;
}
