#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "seat.h"
using namespace std;

// ── FLIGHT CLASS (Lecture 1, 2, 4) ────────────────────────
class Flight {
private:
    string flightNumber;  // e.g. "FL001"
    string origin;        // departure city
    string destination;   // arrival city
    string date;          // flight date
    string time;          // flight time
    double price;         // ticket price
    int    totalSeats;    // total seats available

public:
    // Constructor (Lecture 2)
    Flight(string fn = "", string o = "", string d = "",
           string dt = "", string t = "", double p = 0, int s = 0) {
        flightNumber = fn;
        origin       = o;
        destination  = d;
        date         = dt;
        time         = t;
        price        = p;
        totalSeats   = s;
    }

    // Getters (Lecture 2)
    string getFlightNumber() { return flightNumber; }
    string getOrigin()       { return origin; }
    string getDestination()  { return destination; }
    string getDate()         { return date; }
    string getTime()         { return time; }
    double getPrice()        { return price; }
    int    getTotalSeats()   { return totalSeats; }

    // Setters
    void setPrice(double p)  { price = p; }
    void setSeats(int s)     { totalSeats = s; }

    // Operator == to compare flights by number (Lecture 4)
    bool operator==(Flight& other) {
        return flightNumber == other.flightNumber;
    }

    // Operator << to print flight info (Lecture 4)
    friend ostream& operator<<(ostream& os, Flight& f);
};

// Function declarations
void           addFlight();
void           showAllFlights();
void           searchFlights(string destination);
vector<Flight> loadFlights();
Flight         getFlightByNumber(string flightNum);
int            getAvailableSeats(string flightNum);
