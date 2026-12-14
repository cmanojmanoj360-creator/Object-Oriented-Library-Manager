#include "Member.h"
#include <iostream>

using namespace std;

Member::Member() {
    id = 0;
    name = "";
}

Member::Member(int memberId, string memberName) {
    id = memberId;
    name = memberName;
}

int Member::getId() const {
    return id;
}

string Member::getName() const {
    return name;
}

void Member::display() const {
    cout << "Member ID: " << id
         << " | Name: " << name << endl;
}