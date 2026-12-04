#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <cstdio>

using namespace std;

// =====================================
// APPLICANT CLASS
// =====================================

class Applicant {
public:
    string applicantID;
    string name;
    string phone;

    Applicant() {
        applicantID = "";
        name = "";
        phone = "";
    }

    Applicant(string id, string n, string p) {
        applicantID = id;
        name = n;
        phone = p;
    }

    void display() const {
        cout << "Applicant ID: " << applicantID << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
    }
};

// =====================================
// SLOT CLASS
// =====================================

class Slot {
public:
    int counterNumber;
    string time;
    int hour;
    int minute;
    bool booked;
    int appointmentNumber;
    Applicant applicant;

    Slot() {
        counterNumber = 0;
        time = "";
        hour = 0;
        minute = 0;
        booked = false;
        appointmentNumber = 0;
    }

    Slot(int counter, int h, int m) {
        counterNumber = counter;
        hour = h;
        minute = m;
        booked = false;
        appointmentNumber = 0;

        char buffer[10];
        sprintf(buffer, "%02d:%02d", h, m);
        time = buffer;
    }
};

// =====================================
// PASSPORT OFFICE CLASS
// =====================================

class PassportOffice {
private:
    static const int TOTAL_COUNTERS = 3;
    static const int SLOTS_PER_COUNTER = 8;
    static const int TOTAL_SLOTS =
        TOTAL_COUNTERS * SLOTS_PER_COUNTER;

    Slot slots[TOTAL_SLOTS];
    static int nextAppointmentNumber;

    Slot& getSlot(int counter, int slotNumber) {
        if (counter < 1 || counter > TOTAL_COUNTERS) {
            throw invalid_argument(
                "Invalid counter! Select counter 1 to 3."
            );
        }

        if (slotNumber < 1 || slotNumber > SLOTS_PER_COUNTER) {
            throw invalid_argument(
                "Invalid slot! Select slot 1 to 8."
            );
        }

        int index =
            (counter - 1) * SLOTS_PER_COUNTER + (slotNumber - 1);

        return slots[index];
    }

public:
    PassportOffice() {
        int times[SLOTS_PER_COUNTER][2] = {
            {9, 0}, {10, 0}, {11, 0}, {12, 0},
            {13, 0}, {14, 0}, {15, 0}, {16, 0}
        };

        int index = 0;

        for (int c = 1; c <= TOTAL_COUNTERS; c++) {
            for (int j = 0; j < SLOTS_PER_COUNTER; j++) {
                slots[index] = Slot(
                    c, times[j][0], times[j][1]
                );
                index++;
            }
        }
    }

    // Book an appointment
    void bookAppointment(int counter, int slotNumber, Applicant a) {
        if (a.applicantID.empty() || a.name.empty() || a.phone.empty()) {
            throw invalid_argument(
                "Applicant details cannot be empty!"
            );
        }

        if (a.phone.length() != 10) {
            throw invalid_argument(
                "Phone number must contain exactly 10 digits!"
            );
        }

        for (char ch : a.phone) {
            if (ch < '0' || ch > '9') {
                throw invalid_argument(
                    "Phone number must contain digits only!"
                );
            }
        }

        Slot &s = getSlot(counter, slotNumber);

        if (s.booked) {
            throw runtime_error(
                "This slot is already booked! Choose another slot."
            );
        }

        for (int i = 0; i < TOTAL_SLOTS; i++) {
            if (slots[i].booked &&
                slots[i].applicant.applicantID == a.applicantID) {
                throw runtime_error(
                    "This applicant already has an appointment!"
                );
            }
        }

        s.applicant = a;
        s.booked = true;
        s.appointmentNumber = nextAppointmentNumber++;

        cout << "\n====================================\n";
        cout << " APPOINTMENT BOOKED SUCCESSFULLY!\n";
        cout << "====================================\n";
        cout << "Appointment Number: " << s.appointmentNumber << endl;
        cout << "Applicant ID: " << a.applicantID << endl;
        cout << "Applicant Name: " << a.name << endl;
        cout << "Counter Number: " << s.counterNumber << endl;
        cout << "Appointment Time: " << s.time << endl;
    }

    // Cancel an appointment
    void cancelAppointment(int appointmentID) {
        for (int i = 0; i < TOTAL_SLOTS; i++) {
            if (slots[i].booked &&
                slots[i].appointmentNumber == appointmentID) {

                cout << "\nAppointment found for: "
                     << slots[i].applicant.name << endl;

                slots[i].booked = false;
                slots[i].appointmentNumber = 0;
                slots[i].applicant = Applicant();

                cout << "Appointment cancelled successfully!\n";
                return;
            }
        }

        throw runtime_error(
            "Appointment not found! Check appointment number."
        );
    }

    // Search for an appointment
    void searchAppointment(int appointmentID) {
        for (int i = 0; i < TOTAL_SLOTS; i++) {
            if (slots[i].booked &&
                slots[i].appointmentNumber == appointmentID) {

                cout << "\n====================================\n";
                cout << "       APPOINTMENT DETAILS\n";
                cout << "====================================\n";
                cout << "Appointment Number: "
                     << slots[i].appointmentNumber << endl;
                cout << "Counter Number: "
                     << slots[i].counterNumber << endl;
                cout << "Appointment Time: "
                     << slots[i].time << endl;

                slots[i].applicant.display();
                return;
            }
        }

        throw runtime_error("Appointment not found!");
    }

    // Display the counter-wise daily schedule
    void displaySchedule() {
        cout << "\n========================================\n";
        cout << "       DAILY PASSPORT SCHEDULE\n";
        cout << "========================================\n";

        for (int c = 1; c <= TOTAL_COUNTERS; c++) {
            cout << "\n------------- COUNTER " << c
                 << " -------------\n";

            cout << left
                 << setw(12) << "Time"
                 << setw(15) << "Status"
                 << setw(15) << "Appointment"
                 << "Applicant\n";

            cout << string(60, '-') << endl;

            for (int j = 0; j < SLOTS_PER_COUNTER; j++) {
                int index =
                    (c - 1) * SLOTS_PER_COUNTER + j;

                Slot &s = slots[index];

                cout << left << setw(12) << s.time;

                if (s.booked) {
                    cout << setw(15) << "BOOKED"
                         << setw(15) << s.appointmentNumber
                         << s.applicant.name << endl;
                } else {
                    cout << setw(15) << "AVAILABLE"
                         << setw(15) << "-"
                         << "-" << endl;
                }
            }
        }
    }

    // Display all available slots
    void displayAvailableSlots() {
        cout << "\n========== AVAILABLE SLOTS ==========\n";

        for (int i = 0; i < TOTAL_SLOTS; i++) {
            if (!slots[i].booked) {
                cout << "Counter: " << slots[i].counterNumber
                     << " | Slot: "
                     << (i % SLOTS_PER_COUNTER) + 1
                     << " | Time: " << slots[i].time << endl;
            }
        }
    }
};

// Static member initialization
int PassportOffice::nextAppointmentNumber = 1001;

// Safe integer input
int readInteger(const string &message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Invalid input! Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// =====================================
// MAIN FUNCTION
// =====================================

int main() {
    PassportOffice office;
    int choice;

    do {
        cout << "\n====================================\n";
        cout << " PASSPORT APPOINTMENT SLOT MANAGER\n";
        cout << "====================================\n";
        cout << "1. Book Appointment\n";
        cout << "2. Cancel Appointment\n";
        cout << "3. View Daily Schedule\n";
        cout << "4. Search Appointment\n";
        cout << "5. Display Available Slots\n";
        cout << "6. Exit\n";
        cout << "====================================\n";

        choice = readInteger("Enter your choice: ");

        try {
            switch (choice) {
                case 1: {
                    string id, name, phone;

                    cout << "\nEnter Applicant ID: ";
                    cin >> id;

                    cin.ignore(
                        numeric_limits<streamsize>::max(), '\n'
                    );

                    cout << "Enter Applicant Name: ";
                    getline(cin, name);

                    cout << "Enter Phone Number: ";
                    getline(cin, phone);

                    int counter = readInteger(
                        "Enter Counter Number (1-3): "
                    );

                    int slotNumber = readInteger(
                        "Enter Slot Number (1-8): "
                    );

                    Applicant a(id, name, phone);
                    office.bookAppointment(counter, slotNumber, a);
                    break;
                }

                case 2: {
                    int appointmentID = readInteger(
                        "Enter Appointment Number: "
                    );
                    office.cancelAppointment(appointmentID);
                    break;
                }

                case 3:
                    office.displaySchedule();
                    break;

                case 4: {
                    int appointmentID = readInteger(
                        "Enter Appointment Number: "
                    );
                    office.searchAppointment(appointmentID);
                    break;
                }

                case 5:
                    office.displayAvailableSlots();
                    break;

                case 6:
                    cout << "\nThank you for using "
                         << "Passport Appointment Slot Manager!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Please select 1 to 6.\n";
            }
        } catch (const exception &e) {
            cout << "\nERROR: " << e.what() << endl;
        }

    } while (choice != 6);

    return 0;
}
