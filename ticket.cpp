#include "ticket.h"
#include <iomanip>
using namespace std;

// Operator << overloading - print ticket as a receipt (Lecture 4)
ostream& operator<<(ostream& os, Ticket& t) {
    os << "\n==========================================\n";
    os << "              FLIGHT TICKET               \n";
    os << "==========================================\n";
    os << "  Booking ID : " << t.bookingId     << "\n";
    os << "  Passenger  : " << t.passengerName << "\n";
    os << "  Flight     : " << t.flightNumber  << "\n";
    os << "  Seat       : " << t.seatNumber    << "\n";
    os << "  Price      : $" << fixed << setprecision(2) << t.price << "\n";
    os << "  Status     : " << t.status        << "\n";
    os << "------------------------------------------\n";
    return os;
}
