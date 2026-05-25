#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

// ── ABSTRACT BASE CLASS (Lecture 1, 9) ─────────────────────
// Person is the base for all users in the system
class Person {
protected:
    string username;
    string password;
    string role;      // "passenger" or "staff"

public:
    // Constructor (Lecture 2)
    Person(string u = "", string p = "", string r = "") {
        username = u;
        password = p;
        role     = r;
    }

    // Getters (Lecture 2)
    string getUsername() { return username; }
    string getPassword() { return password; }
    string getRole()     { return role; }

    // Pure virtual function - forces derived classes to implement (Lecture 9)
    virtual void showMenu() = 0;

    // Virtual destructor for proper cleanup (Lecture 7)
    virtual ~Person() {}
};

// Free functions
bool isUsernameTaken(string username);
void registerUser();
Person* loginUser();
