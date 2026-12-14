#include "Library.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>

using namespace std;

void Library::addBook() {
    int id;
    string title, author;

    cout << "Enter Book ID: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Book Title: ";
    getline(cin, title);

    cout << "Enter Author Name: ";
    getline(cin, author);

    for (const Book& b : books) {
        if (b.getId() == id) {
            cout << "Book ID already exists!\n";
            return;
        }
    }

    books.push_back(Book(id, title, author));
    cout << "Book added successfully!\n";
}

void Library::addMember() {
    int id;
    string name;

    cout << "Enter Member ID: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Member Name: ";
    getline(cin, name);

    for (const Member& m : members) {
        if (m.getId() == id) {
            cout << "Member ID already exists!\n";
            return;
        }
    }

    members.push_back(Member(id, name));
    cout << "Member added successfully!\n";
}

void Library::viewBooks() const {
    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }

    for (const Book& b : books) {
        b.display();
    }
}

void Library::viewMembers() const {
    if (members.empty()) {
        cout << "No members registered.\n";
        return;
    }

    for (const Member& m : members) {
        m.display();
    }
}

void Library::searchBook() const {
    int id;

    cout << "Enter Book ID to search: ";
    cin >> id;

    for (const Book& b : books) {
        if (b.getId() == id) {
            b.display();
            return;
        }
    }

    cout << "Book not found.\n";
}

void Library::issueBook() {
    int bookId, memberId;

    cout << "Enter Book ID: ";
    cin >> bookId;

    cout << "Enter Member ID: ";
    cin >> memberId;

    auto book = find_if(books.begin(), books.end(),
        [bookId](const Book& b) {
            return b.getId() == bookId;
        });

    auto member = find_if(members.begin(), members.end(),
        [memberId](const Member& m) {
            return m.getId() == memberId;
        });

    if (book == books.end() || member == members.end()) {
        cout << "Book or member not found.\n";
        return;
    }

    if (book->isIssued()) {
        cout << "Book is already issued.\n";
        return;
    }

    book->issueBook();
    loans.push_back(Loan(bookId, memberId));

    cout << "Book issued successfully!\n";
}

void Library::returnBook() {
    int bookId;

    cout << "Enter Book ID to return: ";
    cin >> bookId;

    auto book = find_if(books.begin(), books.end(),
        [bookId](const Book& b) {
            return b.getId() == bookId;
        });

    if (book == books.end() || !book->isIssued()) {
        cout << "No active issue found for this book.\n";
        return;
    }

    for (Loan& loan : loans) {
        if (loan.getBookId() == bookId && loan.isActive()) {
            loan.closeLoan();
            book->returnBook();
            cout << "Book returned successfully!\n";
            return;
        }
    }

    cout << "Loan record not found.\n";
}

void Library::saveData() const {
    ofstream bookFile("data/books.txt");
    ofstream memberFile("data/members.txt");
    ofstream loanFile("data/loans.txt");

    if (!bookFile || !memberFile || !loanFile) {
        cout << "Error saving data!\n";
        return;
    }

    for (const Book& b : books) {
        bookFile << b.getId() << "|"
                 << b.getTitle() << "|"
                 << b.getAuthor() << "|"
                 << b.isIssued() << "\n";
    }

    for (const Member& m : members) {
        memberFile << m.getId() << "|"
                   << m.getName() << "\n";
    }

    for (const Loan& l : loans) {
        loanFile << l.getBookId() << "|"
                 << l.getMemberId() << "|"
                 << l.isActive() << "\n";
    }

    cout << "Data saved successfully!\n";
}

void Library::loadData() {
    string line, idText, title, author, issuedText;

    ifstream bookFile("data/books.txt");

    while (getline(bookFile, line)) {
        stringstream ss(line);

        getline(ss, idText, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issuedText, '|');

        if (idText.empty() || title.empty() || author.empty())
            continue;

        Book b(stoi(idText), title, author);

        if (issuedText == "1")
            b.issueBook();

        books.push_back(b);
    }

    ifstream memberFile("data/members.txt");

    while (getline(memberFile, line)) {
        stringstream ss(line);

        getline(ss, idText, '|');
        getline(ss, title, '|');

        if (!idText.empty() && !title.empty())
            members.push_back(Member(stoi(idText), title));
    }

    ifstream loanFile("data/loans.txt");

    string memberText, activeText;

    while (getline(loanFile, line)) {
        stringstream ss(line);

        getline(ss, idText, '|');
        getline(ss, memberText, '|');
        getline(ss, activeText, '|');

        if (!idText.empty() && !memberText.empty())
            loans.push_back(Loan(stoi(idText), stoi(memberText)));

        if (!activeText.empty() && activeText == "0" && !loans.empty())
            loans.back().closeLoan();
    }

    cout << "Saved records loaded successfully!\n";
}