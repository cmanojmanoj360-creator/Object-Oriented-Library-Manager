
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Book class
class Book {
private:
    int id;
    string title;
    string author;
    bool issued;

public:
    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        issued = false;
    }

    int getId() {
        return id;
    }

    void display() {
        cout << "\nBook ID: " << id;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available");
        cout << "\n-------------------------\n";
    }

    void issueBook() {
        if (!issued) {
            issued = true;
            cout << "Book issued successfully!\n";
        } else {
            cout << "Book is already issued.\n";
        }
    }

    void returnBook() {
        if (issued) {
            issued = false;
            cout << "Book returned successfully!\n";
        } else {
            cout << "Book was not issued.\n";
        }
    }
};

// Library class
class Library {
private:
    vector<Book> books;

public:
    void addBook() {
        int id;
        string title, author;

        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));
        cout << "Book added successfully!\n";
    }

    void viewBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }

        for (auto &book : books) {
            book.display();
        }
    }

    void searchBook() {
        int id;
        cout << "Enter Book ID to search: ";
        cin >> id;

        for (auto &book : books) {
            if (book.getId() == id) {
                book.display();
                return;
            }
        }

        cout << "Book not found.\n";
    }

    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: ";
        cin >> id;

        for (auto &book : books) {
            if (book.getId() == id) {
                book.issueBook();
                return;
            }
        }

        cout << "Book not found.\n";
    }

    void returnBook() {
        int id;
        cout << "Enter Book ID to return: ";
        cin >> id;

        for (auto &book : books) {
            if (book.getId() == id) {
                book.returnBook();
                return;
            }
        }

        cout << "Book not found.\n";
    }
};

// Main function
int main() {
    Library library;
    int choice;

    do {
        cout << "\n===== OBJECT ORIENTED LIBRARY MANAGER =====\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: library.addBook(); break;
            case 2: library.viewBooks(); break;
            case 3: library.searchBook(); break;
            case 4: library.issueBook(); break;
            case 5: library.returnBook(); break;
            case 6: cout << "Thank you for using Library Manager!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
