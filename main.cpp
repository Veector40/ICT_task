/*
    Simple Book Dictionary
    Version 2.0.0.2

    Author: Colin J.D. Stewart

    TODO:
        * Update all legacy code to C++ standards (remove all C).
        * Fix and add anything that is missing.
        * Compile and run the program.
        * Create a simple makefile that builds your program
        * Test the program thoroughly to make sure there are no hidden bugs.
            -> Add these exact books (copy the names 1:1) to the collection using the add command:
                * 1984 by George Orwell, 1949
                * Frankenstein; or, The Modern Prometheus - by Mary Shelley, 1818
                * To Kill a Mockingbird by Harper Lee, 1960
        * Describe in short:
            -> What is the purpose of the program.
               A basic command line CRUD app to load, view, and save book records from a CSV file.
            -> What could be improved if this program was extended.
               Better string parsing so commas inside titles don't break the CSV format, and duplicate checking.
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>

const char DELIMINATOR = ',';
const int MAX_LINE = 1024;

struct Book {
    std::string title;
    std::string author;
    int year;

    friend std::ostream& operator<<(std::ostream& os, const Book& b) {
        os << b.title << " by " << b.author << ", " << b.year;
        return os;
    }
};

class Books {
private:
    std::vector<Book> data;
    std::string filename;

public:
    Books(const std::string& file) : filename(file) {}

    void addBook(const Book& b) {
        data.push_back(b);
        std::cout << "Book added successfully!\n";
    }

    void addBook(const std::string& title, const std::string& author, int year) {
        data.push_back({title, author, year});
        std::cout << "Book added successfully!\n";
    }

    void listBooks() const {
        if (data.empty()) {
            std::cout << "No books in the collection.\n";
            return;
        }
        for (size_t i = 0; i < data.size(); ++i) {
            std::cout << i + 1 << ". " << data[i] << "\n";
        }
    }

    void empty() {
        data.clear();
    }

    void loadBooks() {
        std::ifstream ifs(filename);
        if (!ifs.is_open()) return;

        empty();
        std::string line;
        while (std::getline(ifs, line)) {
            if (line.empty()) continue;
            
            std::stringstream ss(line);
            std::string title, author, year_str;
            
            // std::find(stringitself, begin, end)
            // std::slice(here, thre)
            // author, title ready, year
            if (std::getline(ss, title, DELIMINATOR) &&
                std::getline(ss, author, DELIMINATOR) &&
                std::getline(ss, year_str)) {
                try {
                    int year = std::stoi(year_str);
                    data.push_back({title, author, year});
                } catch (...) {}
            }
        }
        std::cout << "Loaded " << data.size() << " books from " << filename << ".\n";
    }

    void saveBooks() const {
        std::ofstream ofs(filename);
        if (!ofs.is_open()) return;
        
        for (const auto& b : data) {
            ofs << b.title << DELIMINATOR << b.author << DELIMINATOR << b.year << "\n";
        }
        std::cout << "Books saved to " << filename << ".\n";
    }
    
    void removeBook(int idx) {
        if (idx >= 0 && idx < static_cast<int>(data.size())) {
            data.erase(data.begin() + idx);
            std::cout << "Book removed.\n";
        } else {
            std::cout << "Invalid book index.\n";
        }
    }
};

// update the following main to be C++ compliant and use the new c++ class etc
//
int main() {
    // print message "Book Management System"
    std::cout << "=== Book Management System ===\n";
    
    Books collection("books.txt");
    
    // load books
    collection.loadBooks();
    
    // display books to user
    std::cout << "\n--- Current Books ---\n";
    collection.listBooks();
    std::cout << "---------------------\n";

    int choice = 0;
    
    // input loop
    while (true) {
        std::cout << "\n1. Add Book\n"
                  << "2. List Books\n"
                  << "3. Save Books\n"
                  << "4. Reload Books\n"
                  << "5. Exit\n"
                  << "Enter your choice: ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 

        switch (choice) {
            case 1: {
                std::string title, author;
                int year;
                std::cout << "Enter title: ";
                std::getline(std::cin, title);
                std::cout << "Enter author: ";
                std::getline(std::cin, author);
                std::cout << "Enter year: ";
                if (std::cin >> year) {
                    collection.addBook(title, author, year);
                } else {
                    std::cout << "Error: Invalid year entered.\n";
                    std::cin.clear();
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            case 2:
                std::cout << "\n--- Book List ---\n";
                collection.listBooks();
                break;
            case 3:
                collection.saveBooks();
                break;
            case 4:
                collection.loadBooks();
                break;
            case 5:
                std::cout << "Exiting...\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
}
