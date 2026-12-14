#include "Book.h"
#include <iostream>

using namespace std;

Book::Book() {
    id = 0;
    title = "";
    author = "";
    issued = false;
}

Book::Book(int bookId, string bookTitle, string bookAuthor) {
    id = bookId;
    title = bookTitle;
    author = bookAuthor;
    issued = false;
}

int Book::getId() const {
    return id;
}

string Book::getTitle() const {
    return title;
}

string Book::getAuthor() const {
    return author;
}

bool Book::isIssued() const {
    return issued;
}

void Book::issueBook() {
    issued = true;
}

void Book::returnBook() {
    issued = false;
}

void Book::display() const {
    cout << "ID: " << id
         << " | Title: " << title
         << " | Author: " << author
         << " | Status: " << (issued ? "Issued" : "Available")
         << endl;
}