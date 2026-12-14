#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include "Book.h"
#include "Member.h"
#include "Loan.h"

using namespace std;

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<Loan> loans;

public:
    void addBook();
    void addMember();

    void viewBooks() const;
    void viewMembers() const;

    void searchBook() const;
    void issueBook();
    void returnBook();

    void saveData() const;
    void loadData();
};

#endif