#include "booking.h"
#include "flight.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Generate a unique booking ID
string generateBookingId() {
    vector<Ticket> bookings = loadBookings();
    return "BK" + to_string(bookings.size() + 1);
}

// Load all bookings from bookings.txt (Lecture 10)
vector<Ticket> loadBookings() {
    vector<Ticket> bookings;
    ifstream file("bookings.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string bid, pname, fn, seat, price, status;
        getline(ss, bid,    ',');
        getline(ss, pname,  ',');
        getline(ss, fn,     ',');
        getline(ss, seat,   ',');
        getline(ss, price,  ',');
        getline(ss, status, ',');

        // Exception handling for bad data (Lecture 11)
        try {
            bookings.push_back(Ticket(bid, pname, fn, seat, stod(price), status));
        } catch (exception& e) {
            cout << "Skipping bad booking: " << e.what() << "\n";
        }
    }
    return bookings;
}

// Book a flight for a passenger
void bookFlight(string username, string passengerName) {
    showAllFlights();

    if (loadFlights().empty()) return;

    string flightNum, seat;
    cout << "\nEnter flight number: ";
    cin >> flightNum;

    // Exception handling for booking errors (Lecture 11)
    try {
        Flight f = getFlightByNumber(flightNum);
        if (f.getFlightNumber().empty())
            throw runtime_error("Flight " + flightNum + " not found!");

        int available = getAvailableSeats(flightNum);
        if (available <= 0)
            throw runtime_error("No seats available on flight " + flightNum + "!");

        cout << "Available seats: " << available << "\n";
        cout << "Enter seat number (e.g. A1): ";
        cin >> seat;

        // Check if seat already taken
        for (Ticket t : loadBookings()) {
            if (t.getFlightNumber() == flightNum &&
                t.getSeatNumber()   == seat &&
                t.getStatus()       == "CONFIRMED")
                throw runtime_error("Seat " + seat + " is already taken!");
        }

        string bookingId = generateBookingId();

        // Save booking to file (Lecture 10)
        ofstream file("bookings.txt", ios::app);
        if (!file) throw runtime_error("Cannot open bookings.txt!");

        file << bookingId << "," << passengerName << "," << flightNum
             << "," << seat << "," << f.getPrice() << ",CONFIRMED\n";
        file.close();

        // Print ticket using operator<< (Lecture 4)
        Ticket t(bookingId, passengerName, flightNum, seat, f.getPrice());
        cout << t;
        cout << "Booking confirmed!\n";

    } catch (exception& e) {
        cout << "Booking failed: " << e.what() << "\n";
    }
}

// Cancel a booking
void cancelBooking(string username) {
    viewMyBookings(username);

    string bookingId;
    cout << "\nEnter booking ID to cancel: ";
    cin >> bookingId;

    vector<Ticket> bookings = loadBookings();
    bool found = false;

    // Rewrite file with updated status (Lecture 10)
    ofstream file("bookings.txt");
    for (Ticket& t : bookings) {
        if (t.getBookingId() == bookingId &&
            t.getStatus()    == "CONFIRMED") {
            found = true;
            t.setStatus("CANCELLED");
            cout << "Booking " << bookingId << " cancelled!\n";
        }
        file << t.getBookingId()     << ","
             << t.getPassengerName() << ","
             << t.getFlightNumber()  << ","
             << t.getSeatNumber()    << ","
             << t.getPrice()         << ","
             << t.getStatus()        << "\n";
    }
    file.close();
    if (!found) cout << "Booking not found or already cancelled!\n";
}

// Show bookings for one passenger
void viewMyBookings(string username) {
    vector<Ticket> bookings = loadBookings();
    cout << "\n=== MY BOOKINGS ===\n";
    bool found = false;
    for (Ticket t : bookings) {
        // Match by name (simplified)
        if (t.getStatus() == "CONFIRMED") {
            found = true;
            cout << t;
        }
    }
    if (!found) cout << "No active bookings found!\n";
}

// Staff: show all bookings
void viewAllBookings() {
    vector<Ticket> bookings = loadBookings();
    cout << "\n=== ALL BOOKINGS ===\n";
    if (bookings.empty()) { cout << "No bookings yet!\n"; return; }
    // Use function template (Lecture 9)
    printList(bookings);
}
