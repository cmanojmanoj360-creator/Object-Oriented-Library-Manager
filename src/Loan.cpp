#include "Loan.h"

Loan::Loan() {
    bookId = 0;
    memberId = 0;
    active = false;
}

Loan::Loan(int bId, int mId) {
    bookId = bId;
    memberId = mId;
    active = true;
}

int Loan::getBookId() const {
    return bookId;
}

int Loan::getMemberId() const {
    return memberId;
}

bool Loan::isActive() const {
    return active;
}

void Loan::closeLoan() {
    active = false;
}