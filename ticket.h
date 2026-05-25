#pragma once
#include <string>
#include <iostream>
#include "flight.h"
using namespace std;

// TICKET CLASS
class Ticket {
private:
    string bookingId;    // unique booking ID
    string passengerName;
    string flightNumber;
    string seatNumber;
    double price;
    string status;       // "CONFIRMED" or "CANCELLED"

public:
    // Constructor (Lecture 2)
    Ticket(string bid = "", string pname = "", string fn = "",
           string seat = "", double p = 0, string s = "CONFIRMED") {
        bookingId     = bid;
        passengerName = pname;
        flightNumber  = fn;
        seatNumber    = seat;
        price         = p;
        status        = s;
    }

    // Getters 
    string getBookingId()     { return bookingId; }
    string getPassengerName() { return passengerName; }
    string getFlightNumber()  { return flightNumber; }
    string getSeatNumber()    { return seatNumber; }
    double getPrice()         { return price; }
    string getStatus()        { return status; }

    // Setter
    void setStatus(string s)  { status = s; }

    // Operator << to print ticket as receipt (Lecture 4)
    friend ostream& operator<<(ostream& os, Ticket& t);
};
