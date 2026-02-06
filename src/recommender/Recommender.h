#pragma once

#include <string>
#include <vector>
#include <mlpack.hpp>
#include <memory>

/**
 * @brief Provides book recommendations using trained model
 */
class Recommender {
public:
    /**
     * @brief Construct a new Recommender object
     */
    Recommender();

    /**
     * @brief Destructor
     */
    ~Recommender();

    /**
     * @brief Load a trained model from file
     * @param modelPath Path to the model file
     * @return true if successful, false otherwise
     */
    bool loadModel(const std::string& modelPath);

    /**
     * @brief Get top-N book recommendations for a user
     * @param userId User ID
     * @param numRecommendations Number of recommendations to return
     * @return Vector of recommended book IDs
     */
    std::vector<int> getRecommendations(int userId, size_t numRecommendations = 5);

    /**
     * @brief Check if model is loaded
     * @return true if model is loaded, false otherwise
     */
    bool isModelLoaded() const { return modelLoaded_; }

private:
    std::unique_ptr<mlpack::CFType<>> model_;
    bool modelLoaded_;
};
