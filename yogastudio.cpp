#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
using namespace std;

// ================= YOGA CLASS =================

class YogaClass {
public:
    string className;
    string classTime;
    int capacity;
    int booked;

    string attendees[50];

    YogaClass() {
        className = "";
        classTime = "";
        capacity = 0;
        booked = 0;
    }

    YogaClass(string name, string time, int cap) {
        className = name;
        classTime = time;
        capacity = cap;
        booked = 0;
    }

    void display() {
        cout << left << setw(20) << className
             << setw(15) << classTime
             << setw(12) << capacity
             << booked << endl;
    }

    void showAttendees() {
        cout << "\nClass: " << className;
        cout << "\nTime: " << classTime;
        cout << "\nCapacity: " << capacity;
        cout << "\nAttendees:\n";

        if (booked == 0) {
            cout << "No bookings yet.\n";
        }

        for (int i = 0; i < booked; i++) {
            cout << i + 1 << ". " << attendees[i] << endl;
        }
    }
};

// ================= MEMBER CLASS =================

class Member {
public:
    string memberName;

    Member() {
        memberName = "";
    }

    Member(string name) {
        memberName = name;
    }
};

// ================= STUDIO CLASS =================

class Studio {
private:
    YogaClass classes[3];
    Member members[50];

    int classCount;
    int memberCount;

public:
    static int totalBookings;

    Studio() {
        classCount = 3;
        memberCount = 0;

        classes[0] = YogaClass("Morning Yoga", "7:00 AM", 10);
        classes[1] = YogaClass("Power Yoga", "9:00 AM", 10);
        classes[2] = YogaClass("Evening Yoga", "6:00 PM", 10);
    }

    // Register Member
    void registerMember() {
        if (memberCount >= 50)
            throw runtime_error("Member limit reached!");

        string name;
        cout << "Enter Member Name: ";
        getline(cin >> ws, name);

        for (int i = 0; i < memberCount; i++) {
            if (members[i].memberName == name)
                throw runtime_error("Member already registered!");
        }

        members[memberCount++] = Member(name);

        cout << "\nMember registered successfully!\n";
        printSchedule();
    }

    // Check Member
    bool isRegistered(string name) {
        for (int i = 0; i < memberCount; i++) {
            if (members[i].memberName == name)
                return true;
        }
        return false;
    }

    // Book Class
    void bookClass() {
        string name, className, time;

        cout << "Enter Member Name: ";
        getline(cin >> ws, name);

        if (!isRegistered(name))
            throw runtime_error("Member is not registered!");

        cout << "Enter Class Name: ";
        getline(cin >> ws, className);

        cout << "Enter Class Time: ";
        getline(cin >> ws, time);

        for (int i = 0; i < classCount; i++) {

            if (classes[i].className == className &&
                classes[i].classTime == time) {

                for (int j = 0; j < classes[i].booked; j++) {
                    if (classes[i].attendees[j] == name)
                        throw runtime_error(
                            "Duplicate booking not allowed!");
                }

                if (classes[i].booked >= classes[i].capacity)
                    throw runtime_error("Sorry! Class is full.");

                classes[i].attendees[
                    classes[i].booked++] = name;

                totalBookings++;

                cout << "\nBooking successful!\n";
                printSchedule();
                return;
            }
        }

        throw runtime_error("Class name or time not found!");
    }

    // Cancel Booking
    void cancelBooking() {
        string name, className, time;

        cout << "Enter Member Name: ";
        getline(cin >> ws, name);

        cout << "Enter Class Name: ";
        getline(cin >> ws, className);

        cout << "Enter Class Time: ";
        getline(cin >> ws, time);

        for (int i = 0; i < classCount; i++) {

            if (classes[i].className == className &&
                classes[i].classTime == time) {

                for (int j = 0; j < classes[i].booked; j++) {

                    if (classes[i].attendees[j] == name) {

                        for (int k = j; k < classes[i].booked - 1; k++) {
                            classes[i].attendees[k] =
                                classes[i].attendees[k + 1];
                        }

                        classes[i].booked--;
                        totalBookings--;

                        cout << "\nBooking cancelled successfully!\n";
                        printSchedule();
                        return;
                    }
                }

                throw runtime_error("Booking not found!");
            }
        }

        throw runtime_error("Class not found!");
    }

    // Display Schedule
    void printSchedule() {
        cout << "\n========== YOGA CLASS SCHEDULE ==========\n";

        cout << left << setw(20) << "Class Name"
             << setw(15) << "Time"
             << setw(12) << "Capacity"
             << "Booked\n";

        cout << "--------------------------------------------------\n";

        for (int i = 0; i < classCount; i++) {
            classes[i].display();
        }

        cout << "\nTotal Active Bookings: "
             << totalBookings << endl;

        cout << "\n======= YOGA STUDIO ATTENDEE LIST =======\n";

        for (int i = 0; i < classCount; i++) {
            classes[i].showAttendees();
            cout << "-----------------------------------------\n";
        }
    }

    void showTotalBookings() {
        cout << "\nTotal Active Bookings: "
             << totalBookings << endl;
    }
};

// Static member initialization
int Studio::totalBookings = 0;

// ================= MAIN FUNCTION =================

int main() {

    Studio studio;
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "     YOGA CLASS BOOKING SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Register Member\n";
        cout << "2. Book Yoga Class\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Display All Classes\n";
        cout << "5. Total Bookings\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        try {
            switch (choice) {

                case 1:
                    studio.registerMember();
                    break;

                case 2:
                    studio.bookClass();
                    break;

                case 3:
                    studio.cancelBooking();
                    break;

                case 4:
                    studio.printSchedule();
                    break;

                case 5:
                    studio.showTotalBookings();
                    break;

                case 0:
                    cout << "\nThank you for using Yoga Studio!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Try again.\n";
            }
        }
        catch (exception &e) {
            cout << "\nERROR: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}