#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>

const std::string BOOK_FILE = "books.dat";

class Book {
private:
    int bookID;
    char title[50];
    char author[50];
    bool isIssued;

public:
    void addBook() {
        std::cout << "\nEnter Book ID: ";
        std::cin >> bookID;
        std::cin.ignore();
        std::cout << "Enter Book Title: ";
        std::cin.getline(title, 50);
        std::cout << "Enter Author Name: ";
        std::cin.getline(author, 50);
        isIssued = false;
        std::cout << "\n📚 Book added successfully!";
    }

    void displayBook() const {
        std::cout << std::left << std::setw(10) << bookID 
                  << std::setw(25) << title 
                  << std::setw(20) << author 
                  << std::setw(12) << (isIssued ? "Issued" : "Available") << "\n";
    }

    int getBookID() const { return bookID; }
    const char* getTitle() const { return title; }
    const char* getAuthor() const { return author; }
    bool getIssuedStatus() const { return isIssued; }
    
    void setIssuedStatus(bool status) { isIssued = status; }
};

// =================================================================
// BACKEND FILE OPERATIONS
// =================================================================

void saveBook() {
    Book book;
    std::ofstream outFile(BOOK_FILE, std::ios::binary | std::ios::app);
    book.addBook();
    outFile.write(reinterpret_cast<char*>(&book), sizeof(Book));
    outFile.close();
}

void displayAllBooks() {
    Book book;
    std::ifstream inFile(BOOK_FILE, std::ios::binary);
    if (!inFile) {
        std::cout << "\nNo books found in the library catalog.";
        return;
    }
    std::cout << "\n===================================================================\n";
    std::cout << std::left << std::setw(10) << "Book ID" << std::setw(25) << "Title" << std::setw(20) << "Author" << std::setw(12) << "Status" << "\n";
    std::cout << "===================================================================\n";
    while (inFile.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
        book.displayBook();
    }
    std::cout << "===================================================================\n";
    inFile.close();
}

void searchBook() {
    Book book;
    std::ifstream inFile(BOOK_FILE, std::ios::binary);
    if (!inFile) return;

    int choice;
    std::cout << "\nSearch by:\n1. Title\n2. Author\nEnter choice (1-2): ";
    std::cin >> choice;
    std::cin.ignore();

    char query[50];
    std::cout << "Enter search query: ";
    std::cin.getline(query, 50);

    bool found = false;
    while (inFile.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
        if ((choice == 1 && strstr(book.getTitle(), query)) || (choice == 2 && strstr(book.getAuthor(), query))) {
            if (!found) {
                std::cout << "\nMatches Found:\n";
            }
            book.displayBook();
            found = true;
        }
    }
    if (!found) std::cout << "\n❌ No matching books found.";
    inFile.close();
}

void updateIssueStatus(int id, bool issueAction) {
    Book book;
    std::fstream file(BOOK_FILE, std::ios::binary | std::ios::in | std::ios::out);
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
        if (book.getBookID() == id) {
            found = true;
            if (issueAction && book.getIssuedStatus()) {
                std::cout << "\n❌ Error: This book is already issued to someone else.";
            } else if (!issueAction && !book.getIssuedStatus()) {
                std::cout << "\n❌ Error: This book is already marked as available.";
            } else {
                book.setIssuedStatus(issueAction);
                int pos = (-1) * static_cast<int>(sizeof(Book));
                file.seekp(pos, std::ios::cur);
                file.write(reinterpret_cast<char*>(&book), sizeof(Book));
                std::cout << (issueAction ? "\n📖 Book issued successfully!" : "\n🔄 Book returned successfully!");
            }
            break;
        }
    }
    if (!found) std::cout << "\n❌ Book ID not found.";
    file.close();
}

// =================================================================
// MAIN ROUTINE INTERFACE
// =================================================================

int main() {
    int choice, id;
    do {
        std::cout << "\n\n=========================================";
        std::cout << "\n📚     CAMPUS LIBRARY SYSTEM (OOP)       ";
        std::cout << "\n=========================================";
        std::cout << "\n1. Add New Book Asset";
        std::cout << "\n2. View Entire Catalog";
        std::cout << "\n3. Search Book by Title/Author";
        std::cout << "\n4. Issue a Book";
        std::cout << "\n5. Return a Book";
        std::cout << "\n6. Exit Catalog";
        std::cout << "\n=========================================";
        std::cout << "\nEnter Choice (1-6): ";
        std::cin >> choice;

        switch (choice) {
            case 1: saveBook(); break;
            case 2: displayAllBooks(); break;
            case 3: searchBook(); break;
            case 4: 
                std::cout << "\nEnter Book ID to Issue: "; std::cin >> id;
                updateIssueStatus(id, true);
                break;
            case 5: 
                std::cout << "\nEnter Book ID to Return: "; std::cin >> id;
                updateIssueStatus(id, false);
                break;
            case 6: std::cout << "\nClosing catalog system. Goodbye!\n"; break;
            default: std::cout << "\n❌ Invalid Choice.";
        }
    } while (choice != 6);
    return 0;
}