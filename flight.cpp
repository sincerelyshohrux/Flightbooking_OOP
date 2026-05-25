#include "flight.h"
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Operator << overloading - print flight details (Lecture 4)
ostream& operator<<(ostream& os, Flight& f) {
    os << "  [" << f.flightNumber << "] "
       << f.origin << " -> " << f.destination
       << " | Date: " << f.date
       << " | Time: " << f.time
       << " | Price: $" << fixed << setprecision(2) << f.price
       << " | Seats: " << f.totalSeats;
    return os;
}

// Load all flights from flights.txt (Lecture 10)
vector<Flight> loadFlights() {
    vector<Flight> flights;
    ifstream file("flights.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string fn, o, d, dt, t, price, seats;
        getline(ss, fn,    ',');
        getline(ss, o,     ',');
        getline(ss, d,     ',');
        getline(ss, dt,    ',');
        getline(ss, t,     ',');
        getline(ss, price, ',');
        getline(ss, seats, ',');

        // Exception handling for bad data (Lecture 11)
        try {
            flights.push_back(Flight(fn, o, d, dt, t, stod(price), stoi(seats)));
        } catch (exception& e) {
            cout << "Skipping bad flight data: " << e.what() << "\n";
        }
    }
    return flights;
}

// Show all available flights
void showAllFlights() {
    vector<Flight> flights = loadFlights();
    cout << "\n=== ALL FLIGHTS ===\n";
    if (flights.empty()) { cout << "No flights available!\n"; return; }
    for (Flight f : flights) cout << f << "\n";
}

// Search flights by destination
void searchFlights(string destination) {
    vector<Flight> flights = loadFlights();
    cout << "\n=== FLIGHTS TO " << destination << " ===\n";
    bool found = false;
    for (Flight f : flights) {
        if (f.getDestination() == destination) {
            found = true;
            cout << f << "\n";
        }
    }
    if (!found) cout << "No flights found to " << destination << "!\n";
}

// Staff adds a new flight
void addFlight() {
    string fn, o, d, dt, t;
    double price;
    int seats;

    cout << "\n=== ADD FLIGHT ===\n";
    cout << "Flight number (e.g. FL001): "; cin >> fn;
    cout << "Origin city: ";      cin.ignore(); getline(cin, o);
    cout << "Destination city: "; getline(cin, d);
    cout << "Date (DD/MM/YYYY): "; getline(cin, dt);
    cout << "Time (HH:MM): ";     getline(cin, t);
    cout << "Price: $";           cin >> price;
    cout << "Total seats: ";      cin >> seats;

    // Save to file (Lecture 10)
    ofstream file("flights.txt", ios::app);
    file << fn << "," << o << "," << d << "," << dt << "," << t
         << "," << price << "," << seats << "\n";
    file.close();
    cout << "Flight " << fn << " added!\n";
}

// Find a flight by its number
Flight getFlightByNumber(string flightNum) {
    for (Flight f : loadFlights()) {
        if (f.getFlightNumber() == flightNum) return f;
    }
    return Flight(); // empty flight if not found
}

// Get available seat count for a flight
int getAvailableSeats(string flightNum) {
    Flight f = getFlightByNumber(flightNum);
    if (f.getFlightNumber().empty()) return 0;

    // Count booked seats from bookings.txt
    ifstream file("bookings.txt");
    string line;
    int booked = 0;
    while (getline(file, line)) {
        stringstream ss(line);
        string dummy, fn;
        getline(ss, dummy, ','); // booking id
        getline(ss, dummy, ','); // username
        getline(ss, fn, ',');    // flight number
        if (fn == flightNum && line.find("CANCELLED") == string::npos) booked++;
    }
    return f.getTotalSeats() - booked;
}
