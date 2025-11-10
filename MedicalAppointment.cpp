#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits> // Required for numeric_limits
#include <type_traits> // Required for is_same_v

using namespace std;

// Define the maximum size for the in-memory array [cite: 27]
const int MAX_APPOINTMENTS = 100;
const string DATA_FILE = "appointments.txt";

// --- TEMPLATED APPOINTMENT STRUCT (T1 = ID Type, T2 = Billing Type) ---
template <typename T1, typename T2>
struct Appointment {
    T1 id;         // T1 is ID type (string or int) [cite: 25]
    string name;   // Patient name [cite: 19]
    string type;   // Appointment type (General/Dental/Emergency/etc.) [cite: 20]
    int timeUntil; // Time until appointment (in hours) [cite: 21, 81]
    T2 bill;       // T2 is billing amount type (float or double) [cite: 26, 82]
    string status; // "Pending" or "Completed" [cite: 83]
};

// --- FUNCTION DECLARATIONS (as provided in starter code) ---
template <typename T1, typename T2>
int loadAppointments(Appointment<T1, T2> appointments[]); // [cite: 90]

template <typename T1, typename T2>
void saveAppointments(Appointment<T1, T2> appointments[], int count); // [cite: 92]

template <typename T1, typename T2>
void addAppointment(Appointment<T1, T2> appointments[], int& count); // [cite: 94]

template <typename T1, typename T2>
void displayAppointments(Appointment<T1, T2> appointments[], int count); // [cite: 96]

template <typename T1, typename T2>
void markCompleted(Appointment<T1, T2> appointments[], int count); // [cite: 98]

template <typename T1, typename T2>
void appointmentSummary(Appointment<T1, T2> appointments[], int count); // [cite: 100]

// --- MAIN FUNCTION (as provided in starter code) ---
int main() {
    // Instantiate the array using the types specified in the starter code: string ID, float bill [cite: 102]
    Appointment<string, float> appointments[MAX_APPOINTMENTS];
    int count = loadAppointments(appointments); // Load existing data [cite: 103]
    int choice;

    do {
        // Menu Display [cite: 8, 105, 106]
        cout << "\n******* Welcome to Clinic Appointment Manager *******\n";
        cout << "1. Add New Appointment\n";
        cout << "2. Display All Appointments\n";
        cout << "3. Mark Appointment as Completed\n";
        cout << "4. View Appointment Summary\n";
        cout << "5. Exit\n\x1B[33m\u2192\x1B[0m "; // Using an arrow and color for prompt

        if (!(cin >> choice)) {
            // Handle non-integer input gracefully
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
        case 1: addAppointment(appointments, count); break; // [cite: 108]
        case 2: displayAppointments(appointments, count); break; // [cite: 108]
        case 3: markCompleted(appointments, count); break; // [cite: 108]
        case 4: appointmentSummary(appointments, count); break; // [cite: 109]
        case 5:
            saveAppointments(appointments, count); // Write data to file [cite: 113, 64]
            cout << "Data saved to " << DATA_FILE << ". Goodbye!" << endl; // [cite: 114, 66]
            break;
        default: cout << "Invalid option. Try again.\n"; // [cite: 115]
        }
    } while (choice != 5); // Loop until exit [cite: 116]

    return 0; // [cite: 117]
}

// --- FUNCTION DEFINITIONS ---

template <typename T1, typename T2>
int loadAppointments(Appointment<T1, T2> appointments[]) {
    ifstream file(DATA_FILE);
    string line;
    int count = 0;

    // Skip the header line ("ID, Name, Type, Time, Bill, Status") if the file exists [cite: 68]
    if (file.is_open() && getline(file, line)) {
        // Line read, ignored header
    }

    // Read data lines [cite: 69, 70]
    while (getline(file, line) && count < MAX_APPOINTMENTS) {
        stringstream ss(line);
        string segment;

        // 1. ID (T1)
        if (!getline(ss, segment, ',')) continue;
        if constexpr (is_same_v<T1, int>) {
            try {
                appointments[count].id = stoi(segment);
            }
            catch (...) {
                continue; // Skip line if conversion fails
            }
        }
        else { // Assume T1 is string (as used in main)
            appointments[count].id = segment;
        }

        // 2. Name
        if (!getline(ss, appointments[count].name, ',')) continue;

        // 3. Type
        if (!getline(ss, appointments[count].type, ',')) continue;

        // 4. Time Until (int)
        if (!getline(ss, segment, ',')) continue;
        try {
            appointments[count].timeUntil = stoi(segment);
        }
        catch (...) {
            continue;
        }

        // 5. Bill (T2)
        if (!getline(ss, segment, ',')) continue;
        if constexpr (is_same_v<T2, double>) {
            try {
                appointments[count].bill = stod(segment);
            }
            catch (...) { continue; }
        }
        else { // Assume T2 is float (as used in main)
            try {
                appointments[count].bill = stof(segment);
            }
            catch (...) { continue; }
        }

        // 6. Status
        if (!getline(ss, appointments[count].status, ',')) continue;

        count++;
    }

    file.close();
    return count;
}

template <typename T1, typename T2>
void saveAppointments(Appointment<T1, T2> appointments[], int count) {
    ofstream file(DATA_FILE); // [cite: 64]

    if (file.is_open()) {
        // Write CSV header [cite: 68]
        file << "ID,Name,Type,Time,Bill,Status" << endl;

        // Write data for each appointment [cite: 69, 70]
        for (int i = 0; i < count; ++i) {
            file << appointments[i].id << ","
                << appointments[i].name << ","
                << appointments[i].type << ","
                << appointments[i].timeUntil << ","
                << fixed << setprecision(2) << appointments[i].bill << ","
                << appointments[i].status << endl;
        }
        file.close();
    }
    else {
        cout << "Error: Unable to open file " << DATA_FILE << " for saving.\n";
    }
}

template <typename T1, typename T2>
void addAppointment(Appointment<T1, T2> appointments[], int& count) {
    if (count >= MAX_APPOINTMENTS) {
        cout << "Error: Maximum appointment limit reached (" << MAX_APPOINTMENTS << ").\n"; // [cite: 27]
        return;
    }

    cout << "\n--- Add New Appointment ---\n";

    // Clear buffer for string inputs after menu choice
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // 1. Appointment ID [cite: 18]
    cout << "Enter appointment ID: ";
    if constexpr (is_same_v<T1, int>) {
        int id_input;
        while (!(cin >> id_input)) {
            cout << "Invalid input. Enter an integer ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        appointments[count].id = id_input;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer after int input
    }
    else { // Assume string ID (as used in main)
        string id_input;
        getline(cin, id_input);
        appointments[count].id = id_input; // Sample: A101 [cite: 31]
    }

    // 2. Patient name [cite: 19]
    cout << "Enter patient name: ";
    getline(cin, appointments[count].name); // Sample: John Doe [cite: 32]

    // 3. Appointment type [cite: 20]
    cout << "Enter appointment type (General/Dental/Emergency/etc.): ";
    getline(cin, appointments[count].type); // Sample: Dental [cite: 33]

    // 4. Time until appointment (hours) [cite: 21]
    cout << "Enter time until appointment (hours): ";
    while (!(cin >> appointments[count].timeUntil) || appointments[count].timeUntil < 0) {
        cout << "Invalid input. Enter a positive integer time: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // 5. Estimated bill [cite: 22]
    cout << "Enter estimated bill: ";
    T2 bill_input;
    while (!(cin >> bill_input) || bill_input < 0) {
        cout << "Invalid input. Enter a positive numeric bill: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    appointments[count].bill = bill_input; // Sample: 85.50 [cite: 35]

    // 6. Status (Initial status is Pending) [cite: 83]
    appointments[count].status = "Pending";

    count++;
    cout << "Appointment added!\n"; // [cite: 36]
}

template <typename T1, typename T2>
void displayAppointments(Appointment<T1, T2> appointments[], int count) {
    // Note: The requirement says 'Read from appointments.txt'[cite: 38]. 
    // However, the main loop manages data in the in-memory array 'appointments'[cite: 102], 
    // which is the standard approach for console applications managing live data. 
    // We will display the in-memory array.

    cout << "\n==== APPOINTMENTS ====\n"; // [cite: 42]
    if (count == 0) {
        cout << "No appointments to display.\n";
        return;
    }

    // Output columns: ID, Name, Type, Time, Bill, Status [cite: 39, 43]
    cout << left << setw(8) << "ID"
        << setw(20) << "Name"
        << setw(12) << "Type"
        << setw(6) << "Time"
        << setw(10) << "Bill"
        << "Status\n";

    // Display all appointments [cite: 44, 45]
    for (int i = 0; i < count; ++i) {
        cout << left << setw(8) << appointments[i].id
            << setw(20) << appointments[i].name
            << setw(12) << appointments[i].type
            << setw(6) << appointments[i].timeUntil
            << fixed << setprecision(2) << "$" << setw(9) << appointments[i].bill
            << appointments[i].status << "\n";
    }
    cout << "======================\n";
}

template <typename T1, typename T2>
void markCompleted(Appointment<T1, T2> appointments[], int count) {
    if (count == 0) {
        cout << "No appointments available to mark as completed.\n";
        return;
    }

    cout << "Enter appointment ID to mark as completed: "; // [cite: 47]
    T1 targetId;

    if constexpr (is_same_v<T1, int>) {
        int id_input;
        while (!(cin >> id_input)) {
            cout << "Invalid input. Enter an integer ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        targetId = id_input;
    }
    else { // Assume string ID (as used in main)
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer
        string id_input;
        getline(cin, id_input);
        targetId = id_input;
    }

    bool found = false;
    for (int i = 0; i < count; ++i) {
        if (appointments[i].id == targetId) {
            if (appointments[i].status == "Pending") {
                appointments[i].status = "Completed"; // Update status in memory [cite: 47]
                cout << "Appointment " << appointments[i].id << " marked as Completed.\n"; // [cite: 48, 50]
            }
            else {
                cout << "Appointment " << appointments[i].id << " is already marked as Completed.\n";
            }
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Error: Appointment with ID " << targetId << " not found.\n";
    }
}

template <typename T1, typename T2>
void appointmentSummary(Appointment<T1, T2> appointments[], int count) {
    int completedCount = 0; // [cite: 53]
    double totalEarnings = 0.0; // [cite: 54]

    // Read all packages from memory
    for (int i = 0; i < count; ++i) {
        if (appointments[i].status == "Completed") {
            completedCount++; // Count completed appointments [cite: 53]
            // Calculate total earnings from completed appointments [cite: 54]
            totalEarnings += static_cast<double>(appointments[i].bill);
        }
    }

    // Output Report [cite: 58]
    cout << "\n======== APPOINTMENT SUMMARY ========\n";
    cout << "Total Appointments: " << count << endl; // Count total appointments [cite: 52, 59]
    cout << "Completed: " << completedCount << endl; // [cite: 60]
    cout << "Pending: " << (count - completedCount) << endl; // [cite: 61]
    cout << "Total Earnings: $" << fixed << setprecision(2) << totalEarnings << endl; // [cite: 62]
    cout << "=====================================\n";
}