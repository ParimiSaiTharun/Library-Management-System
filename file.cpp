#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Book {
    string title;
    string author;
    int year;
};

vector<Book> library;

void addBook() {
    Book newBook;
    cout << "Enter title: ";
    getline(cin, newBook.title);
    cout << "Enter author: ";
    getline(cin, newBook.author);
    cout << "Enter year: ";
    cin >> newBook.year;
    cin.ignore(); 
    library.push_back(newBook);
    cout << "Book added successfully!" << endl;
}

void deleteBook() {
    string title;
    cout << "Enter title of book to delete: ";
    getline(cin, title);
    for (int i = 0; i < library.size(); i++) {
        if (library[i].title == title) {
            library.erase(library.begin() + i);
            cout << "Book deleted successfully!" << endl;
            return;
        }
    }
    cout << "Book not found!" << endl;
}

void searchBook() {
    string title;
    cout << "Enter title of book to search: ";
    getline(cin, title);
    for (Book book : library) {
        if (book.title == title) {
            cout << "Book found!" << endl;
            cout << "Title: " << book.title << endl;
            cout << "Author: " << book.author << endl;
            cout << "Year: " << book.year << endl;
            return;
        }
    }
    cout << "Book not found!" << endl;
}

void displayBooks() {
    if (library.empty()) {
        cout << "No books in the library!" << endl;
    } else {
        cout << "Books in the library:" << endl;
        for (Book book : library) {
            cout << "Title: " << book.title << endl;
            cout << "Author: " << book.author << endl;
            cout << "Year: " << book.year << endl;
            cout << "------------------------" << endl;
        }
    }
}

int main() {
    int choice;
    while (true) {
        cout << "Library Management System" << endl;
        cout << "1. Add book" << endl;
        cout << "2. Delete book" << endl;
        cout << "3. Search book" << endl;
        cout << "4. Display books" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                deleteBook();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                displayBooks();
                break;
            case 5:
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}