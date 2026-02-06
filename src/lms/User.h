#pragma once

#include <string>

/**
 * @brief Represents a user in the library system
 */
class User {
public:
    /**
     * @brief Construct a new User object
     * @param id Unique identifier for the user
     * @param name Name of the user
     * @param email Email address of the user
     */
    User(int id, const std::string& name, const std::string& email);

    // Getters
    int getId() const { return id_; }
    std::string getName() const { return name_; }
    std::string getEmail() const { return email_; }

    /**
     * @brief Display user information
     */
    void display() const;

private:
    int id_;
    std::string name_;
    std::string email_;
};
