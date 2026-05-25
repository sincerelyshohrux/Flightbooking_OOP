#include <iostream>
#include "person.h"
using namespace std;

int main() {
    int choice;

    while (true) {
        cout << "\n=== FLIGHT BOOKING SYSTEM ===\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Select: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }
        else if (choice == 1) {
            registerUser();
        }
        else if (choice == 2) {
            // loginUser returns Passenger* or Staff* (Lecture 6)
            Person* user = loginUser();

            if (user == nullptr) continue;

            // Polymorphism - correct showMenu() called (Lecture 7)
            user->showMenu();

            // Free memory - virtual destructor called (Lecture 2)
            delete user;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}



