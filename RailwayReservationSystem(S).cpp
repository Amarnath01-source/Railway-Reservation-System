#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <ctime>
#include <stdexcept>
#include <filesystem>
using namespace std;

namespace railway {

// ABSTRACT BASE CLASS: shared details for passengers and administrators.
class Person {
protected:
    string name, phone;
    int age = 0;
public:
    Person() = default;
    Person(string n, int a, string p) : name(n), phone(p), age(a) {}
    virtual ~Person() = default;
    string getName() const { return name; }
    int getAge() const { return age; }
    string getPhone() const { return phone; }
    virtual void displayDetails() const = 0; // Pure virtual: makes Person abstract.
};

class Passenger : public Person {
    int id = 0;
    string gender;
public:
    Passenger() = default;
    Passenger(int i, string n, int a, string p, string g)
        : Person(n, a, p), id(i), gender(g) {}
    int getPassengerId() const { return id; }
    string getGender() const { return gender; }
    void displayDetails() const override {
        cout << "\nPassenger ID: " << id << "\nName: " << name
             << "\nAge: " << age << "\nPhone: " << phone
             << "\nGender: " << gender << '\n';
    }
};

class Admin : public Person {
    const string username = "Amarnath", password = "Amar@#4430";
public:
    Admin() : Person("System Administrator", 0, "") {}
    bool login(const string& u, const string& p) const {
        return u == username && p == password;
    }
    void displayDetails() const override { cout << "Administrator: " << name << '\n'; }
};

class Train {
    int number = 0, totalSeats = 0, availableSeats = 0;
    string name, source, destination;
    double fare = 0;
public:
    Train() = default;
    Train(int no, string n, string from, string to, int seats, double f)
        : number(no), totalSeats(seats), availableSeats(seats),
          name(n), source(from), destination(to), fare(f) {}
    int getTrainNumber() const { return number; }
    int getTotalSeats() const { return totalSeats; }
    int getAvailableSeats() const { return availableSeats; }
    string getTrainName() const { return name; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    double getFare() const { return fare; }

    void setAvailableSeats(int n) { availableSeats = max(0, min(n, totalSeats)); }
    bool reserveSeat() {
        if (availableSeats == 0) return false;
        --availableSeats;
        return true;
    }
    void releaseSeat() { if (availableSeats < totalSeats) ++availableSeats; }
    void setTotalSeats(int n) {
        int booked = totalSeats - availableSeats;
        totalSeats = n;
        availableSeats = totalSeats - booked;
    }
    void display() const {
        cout << left << setw(10) << number << setw(22) << name
             << setw(18) << source << setw(18) << destination
             << setw(10) << availableSeats << "Rs. "
             << fixed << setprecision(2) << fare << '\n';
    }
};

class Ticket {
protected:
    string pnr;
    int trainNumber = 0, passengerId = 0;
    double fare = 0;
public:
    Ticket() = default;
    Ticket(string p, int t, int id, double f)
        : pnr(p), trainNumber(t), passengerId(id), fare(f) {}
    virtual ~Ticket() = default;
    virtual void printTicket() const {
        cout << "\n------ RAILWAY TICKET ------\nPNR: " << pnr
             << "\nTrain Number: " << trainNumber << "\nPassenger ID: "
             << passengerId << "\nFare: Rs. " << fixed << setprecision(2)
             << fare << '\n';
    }
    virtual string ticketType() const { return "General"; }
};

class ReservedTicket : public Ticket {
public:
    using Ticket::Ticket; // Reuse Ticket's constructor.
    string ticketType() const override { return "Reserved"; }
    void printTicket() const override {
        Ticket::printTicket();
        cout << "Ticket Type: " << ticketType() << '\n';
    }
};

class Reservation {
    string pnr, passengerName;
    int trainNumber = 0, passengerId = 0;
    double amount = 0;
    bool active = true;
public:
    Reservation() = default;
    Reservation(string p, int t, int id, string n, double a)
        : pnr(p), passengerName(n), trainNumber(t), passengerId(id), amount(a) {}
    string getPNR() const { return pnr; }
    int getTrainNumber() const { return trainNumber; }
    int getPassengerId() const { return passengerId; }
    string getPassengerName() const { return passengerName; }
    double getAmount() const { return amount; }
    bool isActive() const { return active; }
    void cancel() { active = false; }
    void setCancelledIfNeeded(bool value) { active = value; }
    void display() const {
        cout << left << setw(16) << pnr << setw(10) << trainNumber
             << setw(22) << passengerName << setw(12)
             << (active ? "Confirmed" : "Cancelled")
             << "Rs. " << fixed << setprecision(2) << amount << '\n';
    }

    // FRIEND + OPERATOR OVERLOADING: out << booking writes a pipe-separated record.
    friend ostream& operator<<(ostream& out, const Reservation& r) {
        return out << r.pnr << '|' << r.trainNumber << '|' << r.passengerId
                   << '|' << r.passengerName << '|' << r.amount << '|'
                   << (r.active ? 1 : 0);
    }
};

// FUNCTION TEMPLATE: T lets this helper work with int, double, etc.
template <typename T>
T findMinimum(const vector<T>& values) {
    if (values.empty()) throw runtime_error("List is empty");
    return *min_element(values.begin(), values.end());
}

class RailwaySystem {
    vector<Train> trains;
    vector<Passenger> passengers;
    vector<Reservation> bookings;
    int nextPassengerId = 1001;
    const string trainFile = "data/trains.txt", passengerFile = "data/passengers.txt";
    const string bookingFile = "data/bookings.txt", paymentFile = "data/payments.txt";

    // Input helpers prevent invalid numeric input from breaking the menus.
    int readInt(const string& prompt) const {
        int n;
        while (true) {
            cout << prompt;
            if (cin >> n) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return n; }
            cout << "Please enter a valid number.\n";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    double readDouble(const string& prompt) const {
        double n;
        while (true) {
            cout << prompt;
            if (cin >> n && n >= 0) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return n; }
            cout << "Enter a valid non-negative amount.\n";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    string readLine(const string& prompt) const {
        string s; cout << prompt; getline(cin, s); return s;
    }

    // Return pointers to matching objects; nullptr means no match.
    Train* findTrain(int no) {
        for (auto& t : trains) if (t.getTrainNumber() == no) return &t;
        return nullptr;
    }
    Passenger* findPassenger(int id) {
        for (auto& p : passengers) if (p.getPassengerId() == id) return &p;
        return nullptr;
    }
    string generatePNR() const {
        static int serial = 1000; // static value is retained between calls.
        return to_string(static_cast<long long>(time(nullptr))) + to_string(++serial);
    }

    // LOAD: read saved pipe-separated records when the application starts.
    void loadAll() {
        string line, a, b, c, d, e, f, g;
        ifstream tin(trainFile);
        while (getline(tin, line)) {
            stringstream s(line);
            if (getline(s,a,'|') && getline(s,b,'|') && getline(s,c,'|') &&
                getline(s,d,'|') && getline(s,e,'|') && getline(s,f,'|') && getline(s,g)) {
                try {
                    Train t(stoi(a),b,c,d,stoi(e),stod(g));
                    t.setAvailableSeats(stoi(f)); trains.push_back(t);
                } catch (...) { /* Ignore damaged records and continue loading. */ }
            }
        }
        ifstream pin(passengerFile);
        while (getline(pin, line)) {
            stringstream s(line);
            if (getline(s,a,'|') && getline(s,b,'|') && getline(s,c,'|') &&
                getline(s,d,'|') && getline(s,e)) {
                try {
                    int id = stoi(a);
                    passengers.emplace_back(id,b,stoi(c),d,e);
                    nextPassengerId = max(nextPassengerId,id+1);
                } catch (...) {}
            }
        }
        ifstream bin(bookingFile);
        while (getline(bin, line)) {
            stringstream s(line);
            if (getline(s,a,'|') && getline(s,b,'|') && getline(s,c,'|') &&
                getline(s,d,'|') && getline(s,e,'|') && getline(s,f)) {
                try {
                    Reservation r(a,stoi(b),stoi(c),d,stod(e));
                    r.setCancelledIfNeeded(f == "1"); bookings.push_back(r);
                } catch (...) {}
            }
        }
    }

    // SAVE: overwrite each data file with the current in-memory records.
    void saveTrains() const {
        ofstream out(trainFile);
        if (!out) throw runtime_error("Cannot save train data.");
        for (const auto& t : trains)
            out << t.getTrainNumber() << '|' << t.getTrainName() << '|'
                << t.getSource() << '|' << t.getDestination() << '|'
                << t.getTotalSeats() << '|' << t.getAvailableSeats()
                << '|' << t.getFare() << '\n';
    }
    void savePassengers() const {
        ofstream out(passengerFile);
        if (!out) throw runtime_error("Cannot save passenger data.");
        for (const auto& p : passengers)
            out << p.getPassengerId() << '|' << p.getName() << '|'
                << p.getAge() << '|' << p.getPhone() << '|'
                << p.getGender() << '\n';
    }
    void saveBookings() const {
        ofstream out(bookingFile);
        if (!out) throw runtime_error("Cannot save booking data.");
        for (const auto& b : bookings) out << b << '\n';
    }

    void listTrains() const {
        if (trains.empty()) { cout << "No trains available.\n"; return; }
        cout << left << setw(10) << "Number" << setw(22) << "Train"
             << setw(18) << "Source" << setw(18) << "Destination"
             << setw(10) << "Seats" << "Fare\n";
        for (const auto& t : trains) t.display();
    }
    void searchTrain() const {
        string from = readLine("Enter source: "), to = readLine("Enter destination: ");
        bool found = false;
        for (const auto& t : trains)
            if (t.getSource() == from && t.getDestination() == to) { t.display(); found = true; }
        if (!found) cout << "No matching train found.\n";
    }
    void registerPassenger() {
        string name = readLine("Passenger name: ");
        int age = readInt("Age: ");
        if (age <= 0 || age > 120) throw invalid_argument("Age must be between 1 and 120.");
        string phone = readLine("Phone number: "), gender = readLine("Gender: ");
        passengers.emplace_back(nextPassengerId++,name,age,phone,gender);
        savePassengers();
        cout << "Passenger registered. ID: " << passengers.back().getPassengerId() << '\n';
    }

    // BOOKING: select train/passenger, reserve a seat, create PNR and save payment.
    void bookTicket() {
        if (trains.empty()) { cout << "No trains available.\n"; return; }
        listTrains();
        int no = readInt("Enter train number: ");
        Train* t = findTrain(no);
        if (!t) throw runtime_error("Train number not found.");

        int id = readInt("Enter passenger ID (0 to register new passenger): ");
        Passenger* p = findPassenger(id);
        if (id == 0) { registerPassenger(); p = &passengers.back(); id = p->getPassengerId(); }
        else if (!p) throw runtime_error("Passenger ID not found.");

        if (!t->reserveSeat()) throw runtime_error("No seats available.");
        string pnr = generatePNR();
        double amount = t->getFare();
        bookings.emplace_back(pnr,no,id,p->getName(),amount);
        saveTrains(); saveBookings();

        ofstream payment(paymentFile,ios::app);
        if (payment) payment << pnr << '|' << amount << "|PAID\n";

        ReservedTicket ticket(pnr,no,id,amount);
        ticket.printTicket();
    }
    void cancelTicket() {
        string pnr = readLine("Enter PNR to cancel: ");
        for (auto& b : bookings) if (b.getPNR() == pnr && b.isActive()) {
            b.cancel();
            if (Train* t = findTrain(b.getTrainNumber())) t->releaseSeat();
            saveBookings(); saveTrains();
            cout << "Booking cancelled. Refund is only simulated.\n"; return;
        }
        cout << "Active booking not found.\n";
    }
    void checkPNR() const {
        string pnr = readLine("Enter PNR: ");
        for (const auto& b : bookings) if (b.getPNR() == pnr) { b.display(); return; }
        cout << "PNR not found.\n";
    }
    void viewPassenger() const {
        int id = readInt("Enter passenger ID: ");
        for (const auto& p : passengers)
            if (p.getPassengerId() == id) { p.displayDetails(); return; }
        cout << "Passenger not found.\n";
    }
    void viewBookings() const {
        if (bookings.empty()) { cout << "No bookings found.\n"; return; }
        cout << left << setw(16) << "PNR" << setw(10) << "Train"
             << setw(22) << "Passenger" << setw(12) << "Status" << "Fare\n";
        for (const auto& b : bookings) b.display();
    }

    // ADMIN TRAIN MANAGEMENT.
    void addTrain() {
        int no = readInt("Train number: ");
        if (findTrain(no)) throw runtime_error("Train number already exists.");
        string name = readLine("Train name: "), from = readLine("Source: ");
        string to = readLine("Destination: ");
        int seats = readInt("Total seats: ");
        if (seats <= 0) throw invalid_argument("Seats must be greater than zero.");
        trains.emplace_back(no,name,from,to,seats,readDouble("Fare: "));
        saveTrains(); cout << "Train added.\n";
    }
    void updateTrain() {
        Train* t = findTrain(readInt("Train number to update: "));
        if (!t) { cout << "Train not found.\n"; return; }
        int seats = readInt("New total seat capacity: ");
        int booked = t->getTotalSeats() - t->getAvailableSeats();
        if (seats <= 0 || seats < booked)
            throw invalid_argument("Capacity cannot be less than booked seats.");
        t->setTotalSeats(seats); saveTrains(); cout << "Train capacity updated.\n";
    }
    void deleteTrain() {
        int no = readInt("Train number to delete: ");
        for (const auto& b : bookings)
            if (b.getTrainNumber() == no && b.isActive())
                throw runtime_error("Cannot delete a train with active bookings.");
        size_t old = trains.size();
        trains.erase(remove_if(trains.begin(),trains.end(),
            [no](const Train& t) { return t.getTrainNumber() == no; }),trains.end());
        if (old == trains.size()) cout << "Train not found.\n";
        else { saveTrains(); cout << "Train deleted.\n"; }
    }

    // Shared menu error handling keeps the menu loops short and readable.
    void passengerMenu() {
        int choice;
        do {
            cout << "\n------ PASSENGER MENU ------\n"
                 << "1. View trains\n2. Search train\n3. Register passenger\n"
                 << "4. Book ticket\n5. Cancel ticket\n6. Check PNR\n"
                 << "7. View passenger details\n8. View all bookings\n0. Back\n";
            choice = readInt("Enter choice: ");
            try {
                switch (choice) {
                    case 1: listTrains(); break; case 2: searchTrain(); break;
                    case 3: registerPassenger(); break; case 4: bookTicket(); break;
                    case 5: cancelTicket(); break; case 6: checkPNR(); break;
                    case 7: viewPassenger(); break; case 8: viewBookings(); break;
                    case 0: break; default: cout << "Invalid choice.\n";
                }
            } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
        } while (choice != 0);
    }
    void adminMenu() {
        Admin admin;
        if (!admin.login(readLine("Username: "),readLine("Password: "))) {
            cout << "Login failed.\n"; return;
        }
        int choice;
        do {
            cout << "\n------ ADMIN MENU ------\n"
                 << "1. Add train\n2. Update train capacity\n3. Delete train\n"
                 << "4. View trains\n5. View bookings\n6. View passenger\n0. Logout\n";
            choice = readInt("Enter choice: ");
            try {
                switch (choice) {
                    case 1: addTrain(); break; case 2: updateTrain(); break;
                    case 3: deleteTrain(); break; case 4: listTrains(); break;
                    case 5: viewBookings(); break; case 6: viewPassenger(); break;
                    case 0: cout << "Logged out.\n"; break;
                    default: cout << "Invalid choice.\n";
                }
            } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
        } while (choice != 0);
    }

public:
    RailwaySystem() {
        filesystem::create_directories("data"); // Ensure the save folder exists.
        loadAll();
    }
    void run() {
        int choice;
        do {
            cout << "\n====================================\n"
                 << "     RAILWAY RESERVATION SYSTEM\n"
                 << "====================================\n"
                 << "1. Admin login\n2. Passenger services\n3. View trains\n0. Exit\n";
            choice = readInt("Enter choice: ");
            try {
                switch (choice) {
                    case 1: adminMenu(); break;
                    case 2: passengerMenu(); break;
                    case 3: listTrains(); break;
                    case 0:
                        saveTrains(); savePassengers(); saveBookings();
                        cout << "Thank you for using the system.\n"; break;
                    default: cout << "Invalid choice.\n";
                }
            } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
        } while (choice != 0);
    }
};
} // namespace railway

int main() {
    try {
        railway::RailwaySystem system;
        system.run();
    } catch (const exception& e) {
        cerr << "Application error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
