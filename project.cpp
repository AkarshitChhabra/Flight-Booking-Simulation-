#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Date {
    int day;
    int month;
    int year;

    string toString() {
        return to_string(day) + "/" + to_string(month) + "/" + to_string(year);
    }
};

struct Flight {
    string flightNo;
    string from;
    string to;
    string departureTime;
    float price;
    int totalSeats;
    int availableSeats;
    int nextSeat;
    bool isValid;

    Flight() { isValid = false; }
};

class User {
protected:
    string name;
    int age;

public:
    User() {}

    void inputUserDetails() {
        cout << "  Enter your Full Name  : ";
        cin.ignore();
        getline(cin, name);
        cout << "  Enter your Age        : ";
        cin >> age;
    }

    void displayUser() {
        cout << "  Name  : " << name << endl;
        cout << "  Age   : " << age << endl;
    }
};

class Booking : public User {
private:
    Flight selectedFlight;
    Date travelDate;
    int seatNo;

   

public:
    Booking() {}

    void setBookingDetails(Flight f, Date d, int seat, int bookingNum) {
        selectedFlight = f;
        travelDate = d;
        seatNo = seat;
    }

 

    void saveToFile() {
        ofstream file("bookings.txt", ios::app);
        if (!file) {
            cout << "  Could not save booking." << endl;
            return;
        }
        file << "Flight No     : " << selectedFlight.flightNo << endl;
        file << "Passenger     : " << name << endl;
        file << "Age           : " << age << endl;
        file << "From          : " << selectedFlight.from << endl;
        file << "To            : " << selectedFlight.to << endl;
        file << "Departure     : " << selectedFlight.departureTime << endl;
        file << "Date          : " << travelDate.toString() << endl;
        file << "Seat No       : " << seatNo << endl;
        file << "Price         : Rs. " << selectedFlight.price << endl<<endl;
        file.close();
    }
};

class FlightDatabase {
private:
    Flight flights[50];
    int count;

public:
    FlightDatabase() {
        count = 0;
    }

    bool loadFromFile() {
        ifstream file("flights.txt");
     
        Flight f;
        while (file >> f.flightNo >> f.from >> f.to >> f.departureTime
                    >> f.price >> f.totalSeats >> f.availableSeats >> f.nextSeat) {
            f.isValid = true;
            flights[count] = f;
            count++;
        }
        file.close();
        return true;
    }

    int searchFlights(string from, string to, Flight results[], int maxResults) {
        int found = 0;
        for (int i = 0; i < count && found < maxResults; i++) {
            if (flights[i].from == from && flights[i].to == to && flights[i].availableSeats > 0) {
                results[found] = flights[i];
                found++;
            }
        }
        return found;
    }

    void updateSeats(string flightNo) {
        for (int i = 0; i < count; i++) {
            if (flights[i].flightNo == flightNo) {
                flights[i].availableSeats--;
                flights[i].nextSeat++;
                break;
            }
        }
        ofstream file("flights.txt");
        for (int i = 0; i < count; i++) {
            file << flights[i].flightNo << " "<< flights[i].from << " "<< flights[i].to << " "<< flights[i].departureTime << " "<< flights[i].price << " "<< flights[i].totalSeats << " "<< flights[i].availableSeats << " "<< flights[i].nextSeat << endl;
        }
        file.close();
    }
};

int getBookingCount() {
    int count = 0;
    ifstream file("bookings.txt");
    if (!file) return 1;
    string line;
    while (getline(file, line)) {
        if (line.find("Booking ID") != string::npos)
            count++;
    }
    file.close();
    return count + 1;
}

int main() {
    cout << " FLIGHT RESERVATION SYSTEM  " << endl;


    FlightDatabase db;
    if (!db.loadFromFile()) {
        cout << "  Exiting. Please check flights.txt" << endl;
        return 1;
    }

    string from, to;
    Date travelDate;

    cout << "  Enter Source City: ";
    cin >> from;
    cout << "  Enter Destination City: ";
    cin >> to;
    cout << "  Enter Travel Date (DD MM YYYY): ";
    cin >> travelDate.day >> travelDate.month >> travelDate.year;
    cout << endl;

    Flight results[10];
    int found = db.searchFlights(from, to, results, 10);

    if (found == 0) {
        cout << "  No flights available from " << from << " to " << to << "." << endl;
        return 0;
    }

    cout << "  No.  Flight    Departs   Seats Left   Price" << endl;
    for (int i = 0; i < found; i++) {
        cout << "  " << (i + 1) << ".   "<< results[i].flightNo << "     "<< results[i].departureTime << "    "<< results[i].availableSeats << "           "<< "Rs." << results[i].price << endl;
    }
    cout << endl;

    int choice;
    cout << "  Select a Flight (1-" << found << ") : ";
    cin >> choice;

    if (choice < 1 || choice > found) {
        cout << "  Invalid choice." << endl;
        return 0;
    }

    Flight chosen = results[choice - 1];

    Booking myBooking;
    myBooking.inputUserDetails();

    int assignedSeat = chosen.nextSeat;
    int bookingNum = getBookingCount();
    myBooking.setBookingDetails(chosen, travelDate, assignedSeat, bookingNum);

    db.updateSeats(chosen.flightNo);

    myBooking.saveToFile();

    cout << endl;
    cout << "  Thank you" << endl;
    cout << endl;

    return 0;
}