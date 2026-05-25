#include "person.h"
#include "flight.h"
#include "booking.h"
#include "passenger.h"
#include "staff.h"
using namespace std;

// Check if username already exists in passengers.txt
bool isUsernameTaken(string username) {
    ifstream file("passengers.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string saved;
        getline(ss, saved, ',');
        if (saved == username) return true;
    }
    return false;
}

// Register a new passenger
void registerUser() {
    string username, password, name;
    cout << "\n=== REGISTER ===\n";
    cout << "Enter username: ";
    cin >> username;

    if (isUsernameTaken(username)) {
        cout << "Username already taken!\n";
        return;
    }

    cout << "Enter password: ";
    cin >> password;
    cout << "Enter full name: ";
    cin.ignore();
    getline(cin, name);

    // Save to file (Lecture 10)
    ofstream file("passengers.txt", ios::app);
    file << username << "," << password << ",passenger," << name << "\n";
    file.close();
    cout << "Registration successful!\n";
}

// Login - returns Passenger* or Staff* (Lecture 6, 7)
Person* loginUser() {
    string username, password;
    cout << "\n=== LOGIN ===\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    // Exception handling for file open (Lecture 11)
    try {
        ifstream file("passengers.txt");
        if (!file) throw runtime_error("Cannot open passengers.txt!");

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string u, p, r, name;
            getline(ss, u, ',');
            getline(ss, p, ',');
            getline(ss, r, ',');
            getline(ss, name, ',');

            if (u == username && p == password) {
                cout << "Welcome, " << name << "!\n";
                // Return correct derived class (Lecture 6)
                if (r == "staff") return new Staff(u, p, name);
                else              return new Passenger(u, p, name);
            }
        }
    } catch (exception& e) {
        cout << "Login error: " << e.what() << "\n";
        return nullptr;
    }

    cout << "Invalid username or password!\n";
    return nullptr;
}
