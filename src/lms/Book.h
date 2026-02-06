#pragma once

#include <string>

/**
 * @brief Represents a book in the library system
 */
class Book {
public:
    /**
     * @brief Construct a new Book object
     * @param id Unique identifier for the book
     * @param title Title of the book
     * @param author Author of the book
     * @param available Availability status
     */
    Book(int id, const std::string& title, const std::string& author, bool available = true);

    // Getters
    int getId() const { return id_; }
    std::string getTitle() const { return title_; }
    std::string getAuthor() const { return author_; }
    bool isAvailable() const { return available_; }

    // Setters
    void setAvailable(bool available) { available_ = available; }

    /**
     * @brief Display book information
     */
    void display() const;

private:
    int id_;
    std::string title_;
    std::string author_;
    bool available_;
};
