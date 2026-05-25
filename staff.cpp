#include "staff.h"
#include "flight.h"
#include "booking.h"
#include <iostream>
#include <fstream>
using namespace std;

// Staff menu (Lecture 7 - Polymorphism)
void Staff::showMenu() {
    int choice;

    while (true) {
        cout << "\n=== STAFF MENU ===\n";
        cout << "1. Add new flight\n";
        cout << "2. View all flights\n";
        cout << "3. View all bookings\n";
        cout << "4. Delete flight\n";
        cout << "0. Logout\n";
        cout << "Select: ";
        cin >> choice;

        if      (choice == 1) addFlight();
        else if (choice == 2) showAllFlights();
        else if (choice == 3) viewAllBookings();
        else if (choice == 4) {
            // Delete a flight
            showAllFlights();
            string fn;
            cout << "\nEnter flight number to delete: ";
            cin >> fn;

            vector<Flight> flights = loadFlights();
            bool found = false;

            // Rewrite file without deleted flight (Lecture 10)
            ofstream file("flights.txt");
            for (Flight& f : flights) {
                if (f.getFlightNumber() == fn) {
                    found = true;
                    cout << "Flight " << fn << " deleted!\n";
                    continue;
                }
                file << f.getFlightNumber() << "," << f.getOrigin() << ","
                     << f.getDestination()  << "," << f.getDate()   << ","
                     << f.getTime()         << "," << f.getPrice()  << ","
                     << f.getTotalSeats()   << "\n";
            }
            file.close();
            if (!found) cout << "Flight not found!\n";
        }
        else if (choice == 0) break;
        else cout << "Invalid choice!\n";
    }
}
