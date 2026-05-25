#pragma once
#include <string>
#include <iostream>
using namespace std;

// ── SEAT CLASS (Lecture 1, 2) ──────────────────────────────
class Seat {
private:
    string seatNumber;   // e.g. "A1", "B2"
    bool   isBooked;     // true if seat is taken

public:
    // Constructor (Lecture 2)
    Seat(string num = "", bool booked = false) {
        seatNumber = num;
        isBooked   = booked;
    }

    // Getters (Lecture 2)
    string getSeatNumber() { return seatNumber; }
    bool   getIsBooked()   { return isBooked; }

    // Setter
    void setBooked(bool b) { isBooked = b; }
};
