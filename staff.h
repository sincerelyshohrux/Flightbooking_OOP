#pragma once
#include "person.h"
using namespace std;

// ── STAFF CLASS (Lecture 6 - Inheritance) ─────────────────
// Staff inherits from Person
class Staff : public Person {
private:
    string fullName;

public:
    // Constructor - calls base class constructor (Lecture 6)
    Staff(string u, string p, string name)
        : Person(u, p, "staff") {
        fullName = name;
    }

    string getFullName() { return fullName; }

    // Override pure virtual function (Lecture 7 - Polymorphism)
    void showMenu() override;
};
