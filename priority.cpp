#include <iostream>
#include <queue>
#include <string>
#include <cstdlib>
using namespace std;

// Auto seat generator
int seatRow = 1;
char seatCol = 'A';

// Auto Ticket ID
int globalTicketID = 1000;

// Generate PNR
string generatePNR() {
    string pnr = "";
    for (int i = 0; i < 6; i++)
        pnr += 'A' + rand() % 26;
    return pnr;
}

// Calculate fare
int calculateFare(string dest, bool vip) {
    int baseFare;

    if (dest == "Delhi") baseFare = 5000;
    else if (dest == "Mumbai") baseFare = 4500;
    else if (dest == "Bangalore") baseFare = 4000;
    else if (dest == "Goa") baseFare = 3500;
    else baseFare = 3000;

    if (vip)
        baseFare += 2000; // VIP charge

    return baseFare;
}

// Ticket structure
struct Ticket {
    string name;
    string destination;
    string type; // VIP or Normal
    string pnr;
    string seat;
    int ticketID;
    int fare;
};

// VIP comparator
class Compare {
public:
    bool operator()(Ticket a, Ticket b) {
        return a.type < b.type; // VIP first
    }
};

int main() {
    queue<Ticket> normalQueue;
    priority_queue<Ticket, vector<Ticket>, Compare> vipQueue;

    int choice;
    Ticket t;

    while (true) {
        cout << "\n================= AIRLINE BOOKING WEBSITE =================\n";
        cout << "1. Book a Ticket\n";
        cout << "2. View All Bookings\n";
        cout << "3. Process Next Booking (Check-in)\n";
        cout << "4. Exit\n";
        cout << "============================================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            cout << "\n----- BOOK A FLIGHT TICKET -----\n";
            cout << "Passenger Name: ";
            cin >> t.name;

            cout << "\nAvailable Destinations: Delhi | Mumbai | Bangalore | Goa\n";
            cout << "Enter Destination: ";
            cin >> t.destination;

            cout << "\nTicket Type:\n1. Normal\n2. VIP\nChoice: ";
            int typeChoice;
            cin >> typeChoice;

            t.type = (typeChoice == 1) ? "Normal" : "VIP";
            t.ticketID = globalTicketID++;
            t.pnr = generatePNR();
            t.fare = calculateFare(t.destination, (t.type == "VIP"));

            // Seat assignment
            t.seat = to_string(seatRow) + seatCol;
            seatCol++;
            if (seatCol > 'F') { seatCol = 'A'; seatRow++; }

            // Add to queue
            if (t.type == "VIP") {
                vipQueue.push(t);
                cout << "\nVIP Ticket Booked Successfully!\n";
            } else {
                normalQueue.push(t);
                cout << "\nNormal Ticket Booked Successfully!\n";
            }

            // Display confirmation ONCE
            cout << "\n----- TICKET CONFIRMATION -----\n";
            cout << "Name: " << t.name << endl;
            cout << "Destination: " << t.destination << endl;
            cout << "Seat No: " << t.seat << endl;
            cout << "Ticket ID: " << t.ticketID << endl;
            cout << "PNR: " << t.pnr << endl;
            cout << "Fare: Rs. " << t.fare << endl;
            cout << "--------------------------------\n";

            break;
        }

        case 2: {
            cout << "\n----- CURRENT BOOKINGS -----\n";

            cout << "\nVIP Bookings:\n";
            if (vipQueue.empty()) cout << "  None\n";
            else {
                auto temp = vipQueue;
                while (!temp.empty()) {
                    Ticket x = temp.top();
                    temp.pop();
                    cout << "  " << x.name << " | " 
                         << x.destination << " | Seat: " << x.seat
                         << " | PNR: " << x.pnr
                         << " | Fare: Rs. " << x.fare << endl;
                }
            }

            cout << "\nNormal Bookings:\n";
            if (normalQueue.empty()) cout << "  None\n";
            else {
                auto temp2 = normalQueue;
                while (!temp2.empty()) {
                    Ticket x = temp2.front();
                    temp2.pop();
                    cout << "  " << x.name << " | "
                         << x.destination << " | Seat: " << x.seat
                         << " | PNR: " << x.pnr
                         << " | Fare: Rs. " << x.fare << endl;
                }
            }

            break;
        }

        case 3: {
            cout << "\n===== CHECK-IN PROCESSING =====\n";

            if (!vipQueue.empty()) {
                Ticket x = vipQueue.top();
                vipQueue.pop();
                cout << "\nServing VIP Passenger:\n";
                cout << "Name: " << x.name << endl;
                cout << "Destination: " << x.destination << endl;
                cout << "Seat: " << x.seat << endl;
                cout << "PNR: " << x.pnr << endl;
            }
            else if (!normalQueue.empty()) {
                Ticket x = normalQueue.front();
                normalQueue.pop();
                cout << "\nServing Passenger:\n";
                cout << "Name: " << x.name << endl;
                cout << "Destination: " << x.destination << endl;
                cout << "Seat: " << x.seat << endl;
                cout << "PNR: " << x.pnr << endl;
            }
            else {
                cout << "No pending bookings!\n";
            }

            break;
        }

        case 4:
            cout << "\nExiting Airline Website Simulation...\n";
            return 0;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    }
}
