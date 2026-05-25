#pragma once
#include "person.h"
using namespace std;

// ── PASSENGER CLASS (Lecture 6 - Inheritance) ─────────────
// Passenger inherits from Person
class Passenger : public Person {
private:
    string fullName;

public:
    // Constructor - calls base class constructor (Lecture 6)
    Passenger(string u, string p, string name)
        : Person(u, p, "passenger") {
        fullName = name;
    }

    string getFullName() { return fullName; }

    // Override pure virtual function (Lecture 7 - Polymorphism)
    void showMenu() override;
};
