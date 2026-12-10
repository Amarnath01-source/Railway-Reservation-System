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
#include <cctype>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

namespace railway {

// -------------------- PERSON --------------------
class Person {
protected:
    string name, phone;
    int age = 0;
public:
    Person() = default;
    Person(string n, int a, string p) : name(n), phone(p), age(a) {}
    virtual ~Person() = default;

    string getName() const { return name; }
    string getPhone() const { return phone; }
    int getAge() const { return age; }

    void setName(const string& n) { name = n; }
    void setPhone(const string& p) { phone = p; }
    void setAge(int a) { age = a; }
    virtual void displayDetails() const = 0;
};

// Passenger inherits common details from Person.
class Passenger : public Person {
    int passengerId = 0;
    string gender, seatPreference;
public:
    Passenger() = default;
    Passenger(int id, string n, int a, string p, string g, string seat = "No preference")
        : Person(n, a, p), passengerId(id), gender(g), seatPreference(seat) {}

    int getPassengerId() const { return passengerId; }
    string getGender() const { return gender; }
    string getSeatPreference() const { return seatPreference; }
    void setGender(const string& g) { gender = g; }
    void setSeatPreference(const string& s) { seatPreference = s; }

    void displayDetails() const override {
        cout << "Passenger ID: " << passengerId << "\nName: " << name
             << "\nAge: " << age << "\nGender: " << gender
             << "\nPhone: " << phone << "\nSeat preference: " << seatPreference << '\n';
    }
};

// -------------------- ADMIN --------------------
class Admin : public Person {
    string username = "Amarnath";
    string password = "Amar@#4430";
public:
    Admin() : Person("System Administrator", 0, "") {}
    bool login(const string& u, const string& p) const { return u == username && p == password; }
    void displayDetails() const override { cout << "Administrator: " << name << '\n'; }
};

// -------------------- COACH TYPES --------------------
struct Coach {
    string code, name;
    double multiplier;
};

const vector<Coach>& coachTypes() {
    // Multipliers are sample rates applied to the train's base fare.
    static const vector<Coach> coaches = {
        {"GN", "General", 0.50}, {"SL", "Sleeper Class", 1.00},
        {"3A", "AC 3 Tier", 1.80}, {"2A", "AC 2 Tier", 2.50},
        {"1A", "AC First Class", 4.00}, {"CC", "Chair Car", 1.30}
    };
    return coaches;
}

const Coach* findCoach(const string& code) {
    for (const auto& c : coachTypes()) if (c.code == code) return &c;
    return nullptr;
}

// -------------------- TRAIN --------------------
class Train {
    string number, name, source, destination, arrival, departure;
    int platform = 1, totalSeats = 0, availableSeats = 0;
    double baseFare = 0;
public:
    Train() = default;
    Train(string no, string n, string from, string to, int seats, double fare,
          int pf = 1, string arr = "Not set", string dep = "Not set")
        : number(no), name(n), source(from), destination(to), arrival(arr), departure(dep),
          platform(pf), totalSeats(seats), availableSeats(seats), baseFare(fare) {}

    string getTrainNumber() const { return number; }
    string getTrainName() const { return name; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    string getArrival() const { return arrival; }
    string getDeparture() const { return departure; }
    int getPlatform() const { return platform; }
    int getTotalSeats() const { return totalSeats; }
    int getAvailableSeats() const { return availableSeats; }
    double getFare() const { return baseFare; }

    void setAvailableSeats(int n) { availableSeats = max(0, min(n, totalSeats)); }
    void setTotalSeats(int n) {
        int booked = totalSeats - availableSeats;
        totalSeats = n;
        availableSeats = totalSeats - booked;
    }
    bool reserveSeats(int count) {
        if (count <= 0 || availableSeats < count) return false;
        availableSeats -= count;
        return true;
    }
    void releaseSeats(int count) { availableSeats = min(totalSeats, availableSeats + count); }
    double fareFor(const string& coachCode) const {
        const Coach* c = findCoach(coachCode);
        return c ? baseFare * c->multiplier : 0;
    }

    void display() const {
        cout << "\nTrain Number: " << number << "\nTrain Name: " << name
             << "\nFrom: " << source << "\nTo: " << destination
             << "\nPlatform: " << platform << "\nArrival: " << arrival
             << "\nDeparture: " << departure << "\nAvailable seats: " << availableSeats
             << "\nBase fare: Rs. " << fixed << setprecision(2) << baseFare << '\n';
        cout << "Coach fares per passenger:\n";
        for (const auto& c : coachTypes())
            cout << "  " << c.code << " - " << c.name << ": Rs. " << fareFor(c.code) << '\n';
    }
};

// -------------------- TICKET --------------------
class Ticket {
protected:
    string pnr, coachCode;
    string trainNumber;
    double amount = 0;
public:
    Ticket() = default;
    Ticket(string p, string t, string coach, double fare)
        : pnr(p), coachCode(coach), trainNumber(t), amount(fare) {}
    virtual ~Ticket() = default;
    virtual string ticketType() const { return "Ticket"; }
    virtual void printTicket() const {
        cout << "\n========== RAILWAY E-TICKET ==========\n"
             << "PNR: " << pnr << "\nTrain Number: " << trainNumber
             << "\nCoach: " << coachCode << "\nPassengers: ";
    }
};

class ReservedTicket : public Ticket {
    const vector<Passenger>& passengers;
    const Train& train;
public:
    ReservedTicket(string p, string t, string coach, double fare,
                   const vector<Passenger>& people, const Train& tr)
        : Ticket(p, t, coach, fare), passengers(people), train(tr) {}
    string ticketType() const override { return "Confirmed reservation"; }
    void printTicket() const override {
        Ticket::printTicket();
        cout << passengers.size() << "\nTrain: " << train.getTrainName()
             << "\nJourney: " << train.getSource() << " to " << train.getDestination()
             << "\nPlatform: " << train.getPlatform() << "\nArrival: " << train.getArrival()
             << "\nDeparture: " << train.getDeparture()
             << "\nCoach type: " << (findCoach(coachCode) ? findCoach(coachCode)->name : coachCode)
             << "\nPassenger details:\n";
        for (size_t i = 0; i < passengers.size(); ++i) {
            cout << i + 1 << ". " << passengers[i].getName() << ", Age: " << passengers[i].getAge()
                 << ", Gender: " << passengers[i].getGender()
                 << ", Phone: " << passengers[i].getPhone()
                 << ", Seat preference: " << passengers[i].getSeatPreference() << '\n';
        }
        cout << "Total fare: Rs. " << fixed << setprecision(2) << amount
             << "\nStatus: " << ticketType() << "\n======================================\n";
    }
};

// -------------------- RESERVATION --------------------
class Reservation {
    string pnr, trainNumber, coachCode;
    vector<Passenger> passengers;
    double amount = 0;
    bool active = true;
public:
    Reservation() = default;
    Reservation(string p, string train, string coach, vector<Passenger> people, double total)
        : pnr(p), trainNumber(train), coachCode(coach), passengers(move(people)), amount(total) {}

    string getPNR() const { return pnr; }
    string getTrainNumber() const { return trainNumber; }
    string getCoachCode() const { return coachCode; }
    double getAmount() const { return amount; }
    bool isActive() const { return active; }
    size_t passengerCount() const { return passengers.size(); }
    vector<Passenger>& getPassengers() { return passengers; }
    const vector<Passenger>& getPassengers() const { return passengers; }
    void cancel() { active = false; }
    void setActive(bool value) { active = value; }

    void display() const {
        cout << left << setw(18) << pnr << setw(10) << trainNumber
             << setw(18) << coachCode << setw(12) << passengers.size()
             << setw(14) << (active ? "Confirmed" : "Cancelled")
             << "Rs. " << fixed << setprecision(2) << amount << '\n';
    }
};

// -------------------- RAILWAY MANAGEMENT --------------------
class RailwaySystem {
    vector<Train> trains;
    vector<Passenger> passengers;
    vector<Reservation> bookings;
    int nextPassengerId = 1001;
    const string trainFile = "data/trains.txt";
    const string passengerFile = "data/passengers.txt";
    const string bookingFile = "data/bookings.txt";
    const string paymentFile = "data/payments.txt";

    string readLine(const string& prompt) const {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }
    int readInt(const string& prompt, int minValue = numeric_limits<int>::min(),
                int maxValue = numeric_limits<int>::max()) const {
        while (true) {
            string s = readLine(prompt);
            stringstream ss(s);
            int value; char extra;
            if ((ss >> value) && !(ss >> extra) && value >= minValue && value <= maxValue) return value;
            cout << "Please enter a valid number";
            if (minValue != numeric_limits<int>::min()) cout << " between " << minValue << " and " << maxValue;
            cout << ".\n";
        }
    }
    double readDouble(const string& prompt, double minValue = 0) {
        while (true) {
            string s = readLine(prompt);
            stringstream ss(s);
            double value; char extra;
            if ((ss >> value) && !(ss >> extra) && value >= minValue) return value;
            cout << "Please enter a valid amount.\n";
        }
    }
    string readTrainNumber(const string& prompt) {
        while (true) {
            string s = readLine(prompt);
            bool valid = s.size() == 5 && all_of(s.begin(), s.end(),
                [](unsigned char ch) { return isdigit(ch); });
            if (valid) return s;
            cout << "Not Valid Train Number\n";
        }
    }
    string readPhone(const string& prompt) {
        while (true) {
            string p = readLine(prompt);
            bool valid = p.size() == 10 && all_of(p.begin(), p.end(),
                [](unsigned char ch) { return isdigit(ch); });
            if (valid) return p;
            cout << "Enter a valid 10-digit phone number.\n";
        }
    }
    Train* findTrain(const string& no) {
        for (auto& t : trains) if (t.getTrainNumber() == no) return &t;
        return nullptr;
    }
    Reservation* findBooking(const string& pnr) {
        for (auto& b : bookings) if (b.getPNR() == pnr) return &b;
        return nullptr;
    }
    string generatePNR() const {
        // Timestamp plus serial; also check existing records to avoid duplicates.
        static unsigned long serial = 1000;
        string candidate;
        do {
            candidate = to_string(static_cast<unsigned long long>(time(nullptr))) + to_string(++serial);
        } while (any_of(bookings.begin(), bookings.end(), [&](const Reservation& b) {
            return b.getPNR() == candidate;
        }));
        return candidate;
    }
    void addPassengerToList(const Passenger& p) {
        auto it = find_if(passengers.begin(), passengers.end(), [&](const Passenger& old) {
            return old.getPassengerId() == p.getPassengerId();
        });
        if (it == passengers.end()) passengers.push_back(p);
        else *it = p;
    }

    void loadAll() {
        fs::create_directories("data");
        string line;
        // Train file supports both old 7-field and new 10-field formats.
        ifstream tin(trainFile);
        while (getline(tin, line)) {
            stringstream ss(line);
            vector<string> f; string part;
            while (getline(ss, part, '|')) f.push_back(part);
            try {
                if (f.size() >= 7) {
                    Train t(f[0], f[1], f[2], f[3], stoi(f[4]), stod(f[6]));
                    if (f.size() >= 10) {
                        // Rebuild with the additional platform and timing information.
                        t = Train(f[0], f[1], f[2], f[3], stoi(f[4]), stod(f[6]),
                                  stoi(f[7]), f[8], f[9]);
                    }
                    t.setAvailableSeats(stoi(f[5]));
                    trains.push_back(t);
                }
            } catch (...) { /* Ignore a damaged record and continue loading. */ }
        }

        // Load older passenger records too.
        ifstream pin(passengerFile);
        while (getline(pin, line)) {
            stringstream ss(line);
            string id, n, a, p, g, seat;
            if (getline(ss,id,'|') && getline(ss,n,'|') && getline(ss,a,'|') &&
                getline(ss,p,'|') && getline(ss,g,'|')) {
                try {
                    if (!getline(ss, seat)) seat = "No preference";
                    int pid = stoi(id);
                    passengers.emplace_back(pid, n, stoi(a), p, g, seat);
                    nextPassengerId = max(nextPassengerId, pid + 1);
                } catch (...) {}
            }
        }

        // New booking format stores all passengers with the booking.
        ifstream bin(bookingFile);
        while (getline(bin, line)) {
            stringstream ss(line);
            vector<string> f; string part;
            while (getline(ss, part, '|')) f.push_back(part);
            try {
                if (f.size() == 6) { // Import old project's single-passenger booking.
                    Passenger* old = nullptr;
                    int pid = stoi(f[2]);
                    for (auto& p : passengers) if (p.getPassengerId() == pid) old = &p;
                    vector<Passenger> people;
                    if (old) people.push_back(*old);
                    else people.emplace_back(pid, f[3], 0, "", "Not specified");
                    Reservation r(f[0], f[1], "GN", people, stod(f[4]));
                    r.setActive(f[5] == "1");
                    bookings.push_back(r);
                } else if (f.size() >= 6) {
                    int count = stoi(f[5]);
                    if (count < 0 || f.size() != static_cast<size_t>(6 + count * 6)) continue;
                    vector<Passenger> people;
                    size_t pos = 6;
                    for (int i = 0; i < count; ++i) {
                        Passenger p(stoi(f[pos]), f[pos+1], stoi(f[pos+2]), f[pos+3], f[pos+4], f[pos+5]);
                        people.push_back(p); addPassengerToList(p);
                        nextPassengerId = max(nextPassengerId, p.getPassengerId() + 1);
                        pos += 6;
                    }
                    Reservation r(f[0], f[1], f[2], people, stod(f[3]));
                    r.setActive(f[4] == "1");
                    bookings.push_back(r);
                }
            } catch (...) { /* Ignore damaged booking lines. */ }
        }
    }

    void saveTrains() const {
        ofstream out(trainFile);
        if (!out) throw runtime_error("Cannot save train data. Check data folder.");
        for (const auto& t : trains)
            out << t.getTrainNumber() << '|' << t.getTrainName() << '|'
                << t.getSource() << '|' << t.getDestination() << '|'
                << t.getTotalSeats() << '|' << t.getAvailableSeats() << '|'
                << t.getFare() << '|' << t.getPlatform() << '|'
                << t.getArrival() << '|' << t.getDeparture() << '\n';
    }
    void savePassengers() const {
        ofstream out(passengerFile);
        if (!out) throw runtime_error("Cannot save passenger data. Check data folder.");
        for (const auto& p : passengers)
            out << p.getPassengerId() << '|' << p.getName() << '|' << p.getAge() << '|'
                << p.getPhone() << '|' << p.getGender() << '|' << p.getSeatPreference() << '\n';
    }
    void saveBookings() const {
        ofstream out(bookingFile);
        if (!out) throw runtime_error("Cannot save booking data. Check data folder.");
        for (const auto& b : bookings) {
            out << b.getPNR() << '|' << b.getTrainNumber() << '|' << b.getCoachCode()
                << '|' << b.getAmount() << '|' << (b.isActive() ? 1 : 0)
                << '|' << b.passengerCount();
            for (const auto& p : b.getPassengers())
                out << '|' << p.getPassengerId() << '|' << p.getName() << '|'
                    << p.getAge() << '|' << p.getPhone() << '|'
                    << p.getGender() << '|' << p.getSeatPreference();
            out << '\n';
        }
    }

    void listTrains() const {
        if (trains.empty()) { cout << "No trains available.\n"; return; }
        for (const auto& t : trains) t.display();
    }
    void searchTrain() const {
        string from = readLine("Enter source station: ");
        string to = readLine("Enter destination station: ");
        bool found = false;
        for (const auto& t : trains) {
            if (t.getSource() == from && t.getDestination() == to) { t.display(); found = true; }
        }
        if (!found) cout << "No matching train found.\n";
    }

    Passenger enterPassenger() {
        string n = readLine("Passenger name: ");
        while (n.empty()) n = readLine("Name cannot be empty. Enter name: ");
        int age = readInt("Age (1-120): ", 1, 120);
        string gender = readLine("Gender: ");
        string phone = readPhone("10-digit phone number: ");
        string seat = readLine("Seat preference (Lower/ Middle/ Upper/ No preference): ");
        if (seat.empty()) seat = "No preference";
        return Passenger(nextPassengerId++, n, age, phone, gender, seat);
    }

    void showCoachFares(const Train& t) const {
        cout << "\nAvailable coach categories (fare per passenger):\n";
        for (const auto& c : coachTypes())
            cout << c.code << " - " << c.name << " : Rs. " << fixed << setprecision(2)
                 << t.fareFor(c.code) << '\n';
    }
    void bookTicket() {
        if (trains.empty()) { cout << "No trains available.\n"; return; }
        listTrains();
        string no = readTrainNumber("Enter 5-digit train number: ");
        Train* train = findTrain(no);
        if (!train) { cout << "Train number not found.\n"; return; }

        int count = readInt("Number of passengers: ", 1, 6);
        if (train->getAvailableSeats() < count) { cout << "Not enough seats available.\n"; return; }
        showCoachFares(*train);
        string coach = readLine("Select coach code (GN/SL/3A/2A/1A/CC): ");
        transform(coach.begin(), coach.end(), coach.begin(), [](unsigned char c){ return toupper(c); });
        if (!findCoach(coach)) { cout << "Invalid coach type.\n"; return; }

        vector<Passenger> people;
        for (int i = 0; i < count; ++i) {
            cout << "\nEnter details for passenger " << i + 1 << ":\n";
            people.push_back(enterPassenger());
        }
        double total = train->fareFor(coach) * count;
        cout << "\nTotal fare for " << count << " passenger(s): Rs. "
             << fixed << setprecision(2) << total << '\n';
        string confirm = readLine("Confirm booking? (Y/N): ");
        if (confirm != "Y" && confirm != "y") { cout << "Booking not completed.\n"; return; }

        if (!train->reserveSeats(count)) { cout << "Seats are no longer available.\n"; return; }
        for (const auto& p : people) addPassengerToList(p);
        string pnr = generatePNR();
        bookings.emplace_back(pnr, no, coach, people, total);
        saveTrains(); savePassengers(); saveBookings();
        ofstream paymentOut(paymentFile, ios::app);
        if (paymentOut) paymentOut << pnr << '|' << total << "|PAID\n";
        ReservedTicket ticket(pnr, no, coach, total, bookings.back().getPassengers(), *train);
        ticket.printTicket();
    }

    void modifyPassenger() {
        string pnr = readLine("Enter PNR: ");
        Reservation* booking = findBooking(pnr);
        if (!booking || !booking->isActive()) { cout << "Active booking not found.\n"; return; }
        auto& people = booking->getPassengers();
        if (people.empty()) { cout << "No passenger details stored for this booking.\n"; return; }
        cout << "Passengers in this booking:\n";
        for (size_t i = 0; i < people.size(); ++i)
            cout << i + 1 << ". " << people[i].getName() << " (ID: " << people[i].getPassengerId() << ")\n";
        int index = readInt("Select passenger number to edit: ", 1, static_cast<int>(people.size())) - 1;
        Passenger& p = people[index];
        cout << "Current details:\n"; p.displayDetails();
        string n = readLine("New name (press Enter to keep current): ");
        if (!n.empty()) p.setName(n);
        string ageText = readLine("New age (press Enter to keep current): ");
        if (!ageText.empty()) {
            stringstream ss(ageText); int age; char extra;
            if ((ss >> age) && !(ss >> extra) && age >= 1 && age <= 120) p.setAge(age);
            else cout << "Invalid age; previous age retained.\n";
        }
        string g = readLine("New gender (press Enter to keep current): ");
        if (!g.empty()) p.setGender(g);
        string phone = readLine("New 10-digit phone (press Enter to keep current): ");
        if (!phone.empty()) {
            if (phone.size() == 10 && all_of(phone.begin(), phone.end(), [](unsigned char c){ return isdigit(c); }))
                p.setPhone(phone);
            else cout << "Invalid phone; previous phone retained.\n";
        }
        addPassengerToList(p);
        savePassengers(); saveBookings();
        cout << "Passenger details updated successfully. PNR remains unchanged: " << booking->getPNR() << '\n';
    }

    void cancelTicket() {
        string pnr = readLine("Enter PNR to cancel: ");
        Reservation* b = findBooking(pnr);
        if (!b || !b->isActive()) { cout << "Active booking not found.\n"; return; }
        b->cancel();
        Train* t = findTrain(b->getTrainNumber());
        if (t) t->releaseSeats(static_cast<int>(b->passengerCount()));
        saveBookings(); saveTrains();
        cout << "Booking cancelled. Refund is only simulated.\n";
    }
    void checkPNR() const {
        string pnr = readLine("Enter PNR: ");
        for (const auto& b : bookings) {
            if (b.getPNR() == pnr) {
                b.display();
                if (b.isActive()) {
                    for (const auto& p : b.getPassengers()) p.displayDetails();
                }
                return;
            }
        }
        cout << "PNR not found.\n";
    }
    void viewPassenger() const {
        int id = readInt("Enter passenger ID: ", 1);
        for (const auto& p : passengers) if (p.getPassengerId() == id) { p.displayDetails(); return; }
        cout << "Passenger not found.\n";
    }
    void viewBookings() const {
        if (bookings.empty()) { cout << "No bookings found.\n"; return; }
        cout << left << setw(18) << "PNR" << setw(10) << "Train" << setw(18) << "Coach"
             << setw(12) << "Passengers" << setw(14) << "Status" << "Fare\n";
        for (const auto& b : bookings) b.display();
    }

    void addTrain() {
        string no = readTrainNumber("Train number (exactly 5 digits): ");
        if (findTrain(no)) throw runtime_error("Train number already exists.");
        string name = readLine("Train name: ");
        string from = readLine("Source station: ");
        string to = readLine("Destination station: ");
        int seats = readInt("Total seats: ", 1);
        double fare = readDouble("Base fare (Rs.): ");
        int platform = readInt("Platform number: ", 1);
        string arrival = readLine("Arrival time (e.g. 08:30 AM): ");
        string departure = readLine("Departure time (e.g. 08:45 AM): ");
        trains.emplace_back(no, name, from, to, seats, fare, platform, arrival, departure);
        saveTrains(); cout << "Train added successfully.\n";
    }
    void updateTrain() {
        string no = readTrainNumber("Train number to update: ");
        Train* t = findTrain(no);
        if (!t) { cout << "Train not found.\n"; return; }
        int seats = readInt("New total seat capacity: ", 1);
        int booked = t->getTotalSeats() - t->getAvailableSeats();
        if (seats < booked) throw invalid_argument("Capacity cannot be less than booked seats.");
        t->setTotalSeats(seats); saveTrains();
        cout << "Train capacity updated.\n";
    }
    void deleteTrain() {
        string no = readTrainNumber("Train number to delete: ");
        for (const auto& b : bookings)
            if (b.getTrainNumber() == no && b.isActive())
                throw runtime_error("Cannot delete a train with active bookings.");
        auto oldSize = trains.size();
        trains.erase(remove_if(trains.begin(), trains.end(), [&](const Train& t) {
            return t.getTrainNumber() == no;
        }), trains.end());
        if (oldSize == trains.size()) cout << "Train not found.\n";
        else { saveTrains(); cout << "Train deleted.\n"; }
    }

    void passengerMenu() {
        int choice;
        do {
            cout << "\n------ PASSENGER MENU ------\n"
                 << "1. View trains\n2. Search train\n3. Book ticket\n"
                 << "4. Modify passenger details (PNR)\n5. Cancel ticket\n"
                 << "6. Check PNR\n7. View passenger details\n8. View all bookings\n0. Back\n";
            choice = readInt("Enter choice: ");
            try {
                switch (choice) {
                    case 1: listTrains(); break;
                    case 2: searchTrain(); break;
                    case 3: bookTicket(); break;
                    case 4: modifyPassenger(); break;
                    case 5: cancelTicket(); break;
                    case 6: checkPNR(); break;
                    case 7: viewPassenger(); break;
                    case 8: viewBookings(); break;
                    case 0: break;
                    default: cout << "Invalid choice.\n";
                }
            } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
        } while (choice != 0);
    }
    void adminMenu() {
        Admin admin;
        string user = readLine("Username: "), pass = readLine("Password: ");
        if (!admin.login(user, pass)) { cout << "Login failed.\n"; return; }
        int choice;
        do {
            cout << "\n------ ADMIN MENU ------\n"
                 << "1. Add train\n2. Update train capacity\n3. Delete train\n"
                 << "4. View trains\n5. View bookings\n6. View passenger\n0. Logout\n";
            choice = readInt("Enter choice: ");
            try {
                switch (choice) {
                    case 1: addTrain(); break;
                    case 2: updateTrain(); break;
                    case 3: deleteTrain(); break;
                    case 4: listTrains(); break;
                    case 5: viewBookings(); break;
                    case 6: viewPassenger(); break;
                    case 0: cout << "Logged out.\n"; break;
                    default: cout << "Invalid choice.\n";
                }
            } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
        } while (choice != 0);
    }

public:
    RailwaySystem() { loadAll(); }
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
