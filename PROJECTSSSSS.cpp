#include <iostream>
#include <string>
using namespace std;

class AdminSystem {
private:
    const static int MAX_TRAINS = 10;
    const static int MAX_BOOKINGS = 20;

    // -------------------- TRAIN DATA --------------------
    string trainName[MAX_TRAINS] = {"GreenLine", "Karakoram", "PakExpress", "TezGam"};
    int trainSeats[MAX_TRAINS] = {100, 90, 120, 80};
    int trainFare[MAX_TRAINS] = {2500, 2200, 1800, 2000};
    string trainExists[MAX_TRAINS] = {"yes", "yes", "yes", "yes"};
    int trainCount = 4;

    // -------------------- BOOKINGS --------------------
    string bookingID[MAX_BOOKINGS] = {"B001", "B002", "B003", "B004"};
    string customerName[MAX_BOOKINGS] = {"Ali", "Sara", "Hamza", "Nadia"};
    int bookedTrainID[MAX_BOOKINGS] = {0, 1, 2, 3};
    int bookedSeats[MAX_BOOKINGS] = {2, 1, 3, 1};
    int bookedFare[MAX_BOOKINGS] = {5000, 2200, 5400, 2000};
    int bookingCount = 4;

public:

    // -------------------- FUNCTION DEFINITIONS --------------------
    void checkTrainSchedule() {
        cout << "\nTrain ID | Train Name    | Seats | Fare\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < trainCount; i++)
            if (trainExists[i] == "yes")
                cout << i+1 << "        | " << trainName[i] << "       | "
                     << trainSeats[i] << "    | " << trainFare[i] << endl;
    }

    void checkFares() {
        cout << "\nTrain Fares:\n";
        for (int i = 0; i < trainCount; i++)
            if (trainExists[i] == "yes")
                cout << i+1 << " - " << trainName[i] << ": Rs " << trainFare[i] << endl;
    }

    void checkBookings() {
        cout << "\nBookingID | Customer | Train | Seats | Fare\n";
        cout << "--------------------------------------------\n";
        for (int i = 0; i < bookingCount; i++)
            if (bookedTrainID[i] >= 0 && trainExists[bookedTrainID[i]] == "yes")
                cout << bookingID[i] << "      | " << customerName[i] << "     | "
                     << trainName[bookedTrainID[i]]
                     << " | " << bookedSeats[i] << "     | " << bookedFare[i] << endl;
    }

    void checkSeatAvailability() {
        cout << "\nSeat Availability:\n";
        for (int i = 0; i < trainCount; i++) {
            if (trainExists[i] == "yes") {
                int seatsBooked = 0;
                for (int j = 0; j < bookingCount; j++)
                    if (bookedTrainID[j] == i) seatsBooked += bookedSeats[j];

                cout << i+1 << " - " << trainName[i]
                     << ": " << (trainSeats[i] - seatsBooked) << " seats left\n";
            }
        }
    }

    void checkReports() {
        int totalBookings = 0, totalFare = 0, trainsRunning = 0, totalSeatsAvailable = 0;

        for (int i = 0; i < trainCount; i++) {
            if (trainExists[i] == "yes") {
                trainsRunning++;

                int seatsBooked = 0;

                for (int j = 0; j < bookingCount; j++)
                    if (bookedTrainID[j] == i) {
                        totalBookings++;
                        totalFare += bookedFare[j];
                        seatsBooked += bookedSeats[j];
                    }

                totalSeatsAvailable += (trainSeats[i] - seatsBooked);
            }
        }

        cout << "\n--- SYSTEM REPORT ---\n";
        cout << "Total Bookings: " << totalBookings << endl;
        cout << "Total Fare Generated: Rs " << totalFare << endl;
        cout << "Trains Running: " << trainsRunning << endl;
        cout << "Total Seats Available: " << totalSeatsAvailable << endl;
    }

    void editTrain() {
        int id;
        cout << "Enter Train ID to edit: ";
        cin >> id;
        id--;

        if (id >= 0 && id < trainCount && trainExists[id] == "yes") {
            cout << "Enter new Train Name: "; cin >> trainName[id];
            cout << "Enter new Total Seats: "; cin >> trainSeats[id];
            cout << "Enter new Fare: "; cin >> trainFare[id];

            cout << "Train Updated Successfully!\n";
        } else cout << "Invalid Train ID!\n";
    }

    void deleteTrain() {
        int id;
        cout << "Enter Train ID to delete: ";
        cin >> id;
        id--;

        if (id >= 0 && id < trainCount && trainExists[id] == "yes") {
            trainExists[id] = "no";

            for (int j = 0; j < bookingCount; j++)
                if (bookedTrainID[j] == id) bookedTrainID[j] = -1;

            cout << "Train Deleted!\n";
        }
        else cout << "Invalid Train ID!\n";
    }

    void addTrain() {
        if (trainCount < MAX_TRAINS) {
            string name;
            int seats, fare;

            cout << "Enter Train Name: "; cin >> name;
            cout << "Enter Total Seats: "; cin >> seats;
            cout << "Enter Fare: "; cin >> fare;

            trainName[trainCount] = name;
            trainSeats[trainCount] = seats;
            trainFare[trainCount] = fare;
            trainExists[trainCount] = "yes";

            trainCount++;

            cout << "Train Added Successfully!\n";
        }
        else {
            cout << "Cannot add more trains. Max limit reached.\n";
        }
    }
};

// -------------------- MAIN FUNCTION --------------------
int main() {
    AdminSystem system; // OBJECT OF THE CLASS

    string user, pass;
    int choice;

    while (true) {
        cout << "\n--- MAIN MENU ---\n1. Admin Mode\n2. Employee Mode\n3. Exit\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Admin Username: "; cin >> user;
            cout << "Enter Password: "; cin >> pass;

            if (user == "admin" && pass == "123") {
                cout << "Login Successful!\n";
                int adminChoice;

                while (true) {
                    cout << "\n--- ADMIN PANEL ---\n";
                    cout << "1. Check Train Schedule\n2. Check Fares\n3. Check Bookings\n";
                    cout << "4. Check Seat Availability\n5. Check Reports\n6. Edit Train\n";
                    cout << "7. Delete Train\n8. Add Train\n9. Logout\nEnter your choice: ";
                    cin >> adminChoice;

                    switch(adminChoice) {
                        case 1: system.checkTrainSchedule(); break;
                        case 2: system.checkFares(); break;
                        case 3: system.checkBookings(); break;
                        case 4: system.checkSeatAvailability(); break;
                        case 5: system.checkReports(); break;
                        case 6: system.editTrain(); break;
                        case 7: system.deleteTrain(); break;
                        case 8: system.addTrain(); break;
                        case 9: cout << "Logging out...\n"; goto logout;
                        default: cout << "Invalid Option!\n";
                    }
                }
                logout: ;
            } else {
                cout << "Password not matched!\n";
            }
        }
        else if (choice == 2) {
            cout << "Employee Mode Not Added Yet.\n";
        }
        else if (choice == 3) {
            cout << "Exiting Program...\n";
            break;
        }
        else cout << "Invalid Choice!\n";
    }

    return 0;
}
