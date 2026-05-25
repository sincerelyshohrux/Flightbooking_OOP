#include "passenger.h"
#include "flight.h"
#include "booking.h"
#include <iostream>
using namespace std;

// Passenger menu (Lecture 7 - Polymorphism)
void Passenger::showMenu() {
    int choice;

    while (true) {
        cout << "\n=== PASSENGER MENU ===\n";
        cout << "1. Search flights by destination\n";
        cout << "2. View all flights\n";
        cout << "3. Book a flight\n";
        cout << "4. View my bookings\n";
        cout << "5. Cancel booking\n";
        cout << "0. Logout\n";
        cout << "Select: ";
        cin >> choice;

        if (choice == 1) {
            string dest;
            cout << "Enter destination: ";
            cin.ignore();
            getline(cin, dest);
            searchFlights(dest);
        }
        else if (choice == 2) showAllFlights();
        else if (choice == 3) bookFlight(username, fullName);
        else if (choice == 4) viewMyBookings(username);
        else if (choice == 5) cancelBooking(username);
        else if (choice == 0) break;
        else cout << "Invalid choice!\n";
    }
}
