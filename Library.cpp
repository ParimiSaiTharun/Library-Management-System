#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Book {
public:
    string title;
    string author;
    int totalCopies;
    int availableCopies;

    Book(const string& title, const string& author, int copies)
        : title(title), author(author), totalCopies(copies), availableCopies(copies) {}
};

class User {
public:
    string name;
    unordered_map<string, int> borrowedHistory; // book title -> number of copies

    User(const string& name) : name(name) {}

    void borrowBook(const string& title, int count = 1) {
        borrowedHistory[title] += count;
    }

    bool canReturn(const string& title, int count) const {
        auto it = borrowedHistory.find(title);
        return it != borrowedHistory.end() && it->second >= count;
    }

    void returnBook(const string& title, int count = 1) {
        if (borrowedHistory.find(title) != borrowedHistory.end()) {
            borrowedHistory[title] -= count;
            if (borrowedHistory[title] <= 0)
                borrowedHistory.erase(title);
        }
    }

    void displayBorrowedHistory() const {
        cout << "\nBorrowed History for " << name << ":\n";
        if (borrowedHistory.empty()) {
            cout << "No books borrowed yet.\n";
            return;
        }
        for (const auto& entry : borrowedHistory) {
            cout << "- " << entry.first << ": " << entry.second << " copies\n";
        }
    }
};

// Helper: read int safely from user input
int readInt(const string &prompt, int minVal = numeric_limits<int>::min()) {
    int value;
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        stringstream ss(line);
        if (ss >> value && !(ss >> line) && value >= minVal) {
            return value;
        } else {
            cout << "Invalid input! Please enter a number >= " << minVal << ".\n";
        }
    }
}

class Library {
private:
    vector<Book> books;
    vector<User> users;
    string filename;

public:
    Library(const string& filename) : filename(filename) {
        loadBooksFromFile();
    }

    User& getUser(const string& name) {
        for (auto& user : users) {
            if (user.name == name)
                return user;
        }
        users.emplace_back(name);
        return users.back();
    }

    void addUserBook() {
        string title, author;
        int copies;

        cout << "Enter book title: ";
        getline(cin, title);

        cout << "Enter book author: ";
        getline(cin, author);

        copies = readInt("Enter number of copies: ", 1);

        for (auto& book : books) {
            if (book.title == title && book.author == author) {
                book.totalCopies += copies;
                book.availableCopies += copies;
                cout << "Book already exists. Increased copies by " << copies
                     << ". Available copies: " << book.availableCopies
                     << " / Total copies: " << book.totalCopies << "\n";
                saveBooksToFile();
                return;
            }
        }

        books.push_back(Book(title, author, copies));
        cout << copies << " copies of \"" << title << "\" added successfully!\n";
        saveBooksToFile();
    }

    void deleteUserBook(const string& title) {
        auto it = remove_if(books.begin(), books.end(), [&](const Book& book) {
            return book.title == title;
        });
        if (it != books.end()) {
            books.erase(it, books.end());
            cout << "Book deleted successfully.\n";
            saveBooksToFile();
        } else {
            cout << "Book not found in the collection.\n";
        }
    }

    void borrowBook(const string& title, const string& userName, int count = 1) {
        User& user = getUser(userName);

        bool isNewBook = user.borrowedHistory.find(title) == user.borrowedHistory.end();
        if (isNewBook && user.borrowedHistory.size() >= 2) {
            cout << "Cannot borrow more than 2 different books at a time.\n";
            return;
        }

        for (auto& book : books) {
            if (book.title == title) {
                if (book.availableCopies >= count) {
                    book.availableCopies -= count;
                    user.borrowBook(title, count);
                    saveBooksToFile();
                    cout << "Book borrowed successfully by " << userName
                         << ". Available copies left: " << book.availableCopies
                         << " / Total copies: " << book.totalCopies << "\n";
                } else {
                    cout << "Not enough copies available to borrow. Available: " << book.availableCopies << "\n";
                }
                return;
            }
        }
        cout << "Book not found in library.\n";
    }

    void returnBook(const string& title, const string& userName, int count = 1) {
        User& user = getUser(userName);

        if (!user.canReturn(title, count)) {
            cout << "Cannot return more copies than borrowed. You have "
                 << (user.borrowedHistory.count(title) ? user.borrowedHistory[title] : 0)
                 << " copies borrowed.\n";
            return;
        }

        for (auto& book : books) {
            if (book.title == title) {
                book.availableCopies += count;
                user.returnBook(title, count);
                saveBooksToFile();
                cout << "Book returned successfully. Available copies: "
                     << book.availableCopies << " / Total copies: " << book.totalCopies << "\n";
                return;
            }
        }
        cout << "Book not found in library.\n";
    }

    void displayAllBooks() const {
        cout << "\nAll Books in Library:\n";
        if (books.empty()) {
            cout << "Library is empty.\n";
            return;
        }
        for (const auto& book : books) {
            cout << "- " << book.title << " by " << book.author
                 << " (Available: " << book.availableCopies
                 << " / Total: " << book.totalCopies << ")\n";
        }
    }

    void searchBook(const string& keyword) const {
        cout << "\nSearch Results for '" << keyword << "':\n";
        bool found = false;
        string keyLower = keyword;
        transform(keyLower.begin(), keyLower.end(), keyLower.begin(), ::tolower);

        for (const auto& book : books) {
            string titleLower = book.title;
            string authorLower = book.author;
            transform(titleLower.begin(), titleLower.end(), titleLower.begin(), ::tolower);
            transform(authorLower.begin(), authorLower.end(), authorLower.begin(), ::tolower);

            if (titleLower.find(keyLower) != string::npos || authorLower.find(keyLower) != string::npos) {
                cout << "- " << book.title << " by " << book.author
                     << " (Available: " << book.availableCopies
                     << " / Total: " << book.totalCopies << ")\n";
                found = true;
            }
        }
        if (!found)
            cout << "No matching books found.\n";
    }

    void loadBooksFromFile() {
        books.clear();
        ifstream inFile(filename);
        string line;
        while (getline(inFile, line)) {
            stringstream ss(line);
            string title, author, totalStr, availStr;
            if (getline(ss, title, ',') && getline(ss, author, ',') &&
                getline(ss, totalStr, ',') && getline(ss, availStr)) {
                try {
                    int total = stoi(totalStr);
                    int avail = stoi(availStr);
                    Book book(title, author, total);
                    book.availableCopies = avail;
                    books.push_back(book);
                } catch (const exception& e) {
                    cerr << "Skipping invalid line in file: " << line << "\n";
                }
            } else if (!line.empty()) {
                cerr << "Malformed line in file: " << line << "\n";
            }
        }
        inFile.close();
    }

    void saveBooksToFile() const {
        ofstream outFile(filename);
        for (const auto& book : books) {
            outFile << book.title << "," << book.author << ","
                    << book.totalCopies << "," << book.availableCopies << "\n";
        }
        outFile.close();
    }
};

void displayMenu() {
    cout << "\n=== Library Management System ===\n";
    cout << "1. Add New Books / Increase Copies\n";
    cout << "2. Delete Book\n";
    cout << "3. Borrow Book\n";
    cout << "4. Return Book\n";
    cout << "5. Display All Books\n";
    cout << "6. Search Book\n";
    cout << "7. Display Borrowed History\n";
    cout << "0. Exit\n";
}

int main() {
    Library library("books.txt");
    int choice;

    while (true) {
        displayMenu();
        choice = readInt("Enter your choice: ", 0);

        switch (choice) {
            case 1:
                library.addUserBook();
                break;
            case 2: {
                string title;
                cout << "Enter book title to delete: ";
                getline(cin, title);
                library.deleteUserBook(title);
                break;
            }
            case 3: {
                string title, user;
                cout << "Enter book title to borrow: ";
                getline(cin, title);
                cout << "Enter your name: ";
                getline(cin, user);
                int count = readInt("Enter number of copies to borrow: ", 1);
                library.borrowBook(title, user, count);
                break;
            }
            case 4: {
                string title, user;
                cout << "Enter book title to return: ";
                getline(cin, title);
                cout << "Enter your name: ";
                getline(cin, user);
                int count = readInt("Enter number of copies to return: ", 1);
                library.returnBook(title, user, count);
                break;
            }
            case 5:
                library.displayAllBooks();
                break;
            case 6: {
                string keyword;
                cout << "Enter title or author to search: ";
                getline(cin, keyword);
                library.searchBook(keyword);
                break;
            }
            case 7: {
                string user;
                cout << "Enter your name: ";
                getline(cin, user);
                library.getUser(user).displayBorrowedHistory();
                break;
            }
            case 0:
                cout << "Exiting... Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
}
