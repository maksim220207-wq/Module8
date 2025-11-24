#include <iostream>
#include <string>
#include <cstring> 
#include <stdexcept>

class Book {
private:
    std::string title;
    std::string author;
    int year;
    char* isbn;

public:
    // Constructor
    Book(const std::string& title, const std::string& author, int year, const char* isbn_str)
        : title(title), author(author), year(year) {

        if (isbn_str == nullptr) {
            this->isbn = new char[1];
            this->isbn[0] = '\0';
        }
        else {
            size_t len = std::strlen(isbn_str);
            this->isbn = new char[len + 1];

            // Using strcpy_s to avoid the C4996 warning and ensure buffer safety
            strcpy_s(this->isbn, len + 1, isbn_str);
        }

        std::cout << "[Constructor] Book created: " << title << std::endl;
    }

    // Copy Constructor (Deep Copy)
    Book(const Book& other)
        : title(other.title), author(other.author), year(other.year) {

        size_t len = std::strlen(other.isbn);
        this->isbn = new char[len + 1];

        // Using strcpy_s for deep copy safety
        strcpy_s(this->isbn, len + 1, other.isbn);

        std::cout << "[Copy Constructor] Book copied: " << title << std::endl;
    }

    // Destructor
    ~Book() {
        delete[] this->isbn;
        std::cout << "[Destructor] Book destroyed: " << title << std::endl;
    }

    // Getters (Accessors)
    const std::string& getTitle() const {
        return title;
    }

    const std::string& getAuthor() const {
        return author;
    }

    int getYear() const {
        return year;
    }

    const char* getISBN() const {
        return isbn;
    }

    // printInfo() method
    void printInfo() const {
        std::cout << "\n--- Book Information ---" << std::endl;
        std::cout << "Title: " << title << std::endl;
        std::cout << "Author: " << author << std::endl;
        std::cout << "Year: " << year << std::endl;
        std::cout << "ISBN: " << isbn << std::endl;
    }
};

// Helper function to demonstrate Copy Constructor
void processBook(Book book) {
    std::cout << "\n--- Demo: Entering processBook function (Copy Made) ---" << std::endl;
    book.printInfo();
    std::cout << "--- Demo: Exiting processBook function ---" << std::endl;
}

int main() {
    std::cout << "Start" << std::endl;
    

    // 1. Demonstrate Constructor
    std::cout << "\n[MAIN] Creating originalBook..." << std::endl;
    Book originalBook(
        "War and Peace",
        "Leo Tolstoy",
        1869,
        "978-5-17-092284-9"
    );
    originalBook.printInfo();

    // 2. Demonstrate Getters
    std::cout << "\n[MAIN] Demonstrating Getters:" << std::endl;
    std::cout << "Title (via getTitle()): " << originalBook.getTitle() << std::endl;
    std::cout << "ISBN (via getISBN()): " << originalBook.getISBN() << std::endl;

    // 3. Demonstrate Copy Constructor
    std::cout << "\n[MAIN] Creating copy: copiedBook = originalBook;" << std::endl;
    Book copiedBook = originalBook;
    copiedBook.printInfo();

    // 4. Demonstrate Copy Constructor via pass-by-value
    processBook(originalBook);

    std::cout << "\n end" << std::endl;
    

    return 0;
}