#pragma once
#include <string>
#include <vector>
#include "ticket.h"
using namespace std;

// Function template - print any list (Lecture 9)
template <typename T>
void printList(vector<T>& items) {
    for (T& item : items) {
        cout << item << "\n";
    }
}

// Booking functions
void           bookFlight(string username, string passengerName);
void           cancelBooking(string username);
void           viewMyBookings(string username);
void           viewAllBookings();
vector<Ticket> loadBookings();
string         generateBookingId();
