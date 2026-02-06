#include "lms/Book.h"
#include <iostream>

Book::Book(int id, const std::string& title, const std::string& author, bool available)
    : id_(id), title_(title), author_(author), available_(available) {
}

void Book::display() const {
    std::cout << "Book ID: " << id_ 
              << " | Title: " << title_ 
              << " | Author: " << author_ 
              << " | Available: " << (available_ ? "Yes" : "No") 
              << std::endl;
}
