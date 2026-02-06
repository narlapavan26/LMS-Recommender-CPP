#include "lms/User.h"
#include <iostream>

User::User(int id, const std::string& name, const std::string& email)
    : id_(id), name_(name), email_(email) {
}

void User::display() const {
    std::cout << "User ID: " << id_ 
              << " | Name: " << name_ 
              << " | Email: " << email_ 
              << std::endl;
}
