#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Simplified Book class
class Book {
public:
    int id;
    string title;
    string author;
    bool available;
    
    Book(int id, string title, string author) 
        : id(id), title(title), author(author), available(true) {}
};

// Simplified User class
class User {
public:
    int id;
    string name;
    
    User(int id, string name) : id(id), name(name) {}
};

// Simple LMS functionality
class SimpleLMS {
private:
    vector<Book> books;
    vector<User> users;
    int nextBookId = 1;
    int nextUserId = 1;

public:
    void addBook(string title, string author) {
        books.push_back(Book(nextBookId++, title, author));
        cout << "Book added: " << title << " by " << author << endl;
    }
    
    void addUser(string name) {
        users.push_back(User(nextUserId++, name));
        cout << "User added: " << name << endl;
    }
    
    void listBooks() {
        cout << "\n=== Books ===\n";
        for (const auto& book : books) {
            cout << "ID: " << book.id << " | " << book.title 
                 << " by " << book.author 
                 << " [" << (book.available ? "Available" : "Borrowed") << "]\n";
        }
    }
    
    void listUsers() {
        cout << "\n=== Users ===\n";
        for (const auto& user : users) {
            cout << "ID: " << user.id << " | " << user.name << endl;
        }
    }
};

int main() {
    cout << "==========================================\n";
    cout << "  LMS-Recommender-CPP (Demo Version)\n";
    cout << "==========================================\n\n";
    cout << "This demo shows the LMS works!\n";
    cout << "(Full ML features need dependencies installed)\n\n";
    
    SimpleLMS lms;
    
    // Add sample data
    lms.addBook("The C++ Programming Language", "Bjarne Stroustrup");
    lms.addBook("Clean Code", "Robert C. Martin");
    lms.addBook("Design Patterns", "Gang of Four");
    
    lms.addUser("Alice");
    lms.addUser("Bob");
    
    lms.listBooks();
    lms.listUsers();
    
    cout << "\n==========================================\n";
    cout << "Demo complete! Install dependencies for full features.\n";
    cout << "See INSTALL_HELP.md for instructions.\n";
    cout << "==========================================\n";
    
    return 0;
}
