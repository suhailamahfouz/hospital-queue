#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <thread>
#include <chrono>
using namespace std;


struct Node {
    int patientID;
    string name;
    int age;
    string condition;
    int severity;  // 1=Critical, 2=High, 3=Medium, 4=Low
    Node *link;
};

Node *front = NULL;
int patientCount = 0;


bool isEmpty() {
    return front == NULL;
}

string getSeverityText(int severity) {
    switch(severity) {
        case 1: return "CRITICAL";
        case 2: return "HIGH";
        case 3: return "MEDIUM";
        case 4: return "LOW";
        default: return "UNKNOWN";
    }
}




void addPatient(string name, int age, string condition, int severity) {
    Node *newNode = new Node;
    newNode->patientID = ++patientCount;
    newNode->name = name;
    newNode->age = age;
    newNode->condition = condition;
    newNode->severity = severity;
    newNode->link = NULL;

    if (front == NULL || severity < front->severity) {
        newNode->link = front;
        front = newNode;
    } else {
        Node *current = front;
        while (current->link != NULL && current->link->severity <= severity) {
            current = current->link;
        }
        newNode->link = current->link;
        current->link = newNode;
    }

    cout << "\n✓ Patient '" << name << "' added successfully! (ID: " << newNode->patientID << ")\n";
}

void attendPatient() {
    if (isEmpty()) {
        cout << "\n✗ Queue is empty!\n";
        return;
    }

    cout << "\n--- Attending to Patient ---\n";
    cout << "ID: " << front->patientID << "\n";
    cout << "Name: " << front->name << "\n";
    cout << "Age: " << front->age << "\n";
    cout << "Condition: " << front->condition << "\n";
    cout << "Severity: " << getSeverityText(front->severity) << "\n";

    Node *temp = front;
    front = front->link;
    delete temp;

    cout << "✓ Patient removed from queue!\n";
}

void displayQueue() {
    if (isEmpty()) {
        cout << "\n✗ Queue is empty!\n";
        return;
    }

    cout << "\n========== PATIENT QUEUE ==========\n";
    cout << "ID | Name          | Age | Condition        | Severity\n";
    cout << "===================================================\n";

    Node *current = front;
    int count = 1;
    while (current != NULL) {
        printf("%2d | %-13s | %3d | %-16s | %s\n",
               current->patientID,
               current->name.c_str(),
               current->age,
               current->condition.c_str(),
               getSeverityText(current->severity).c_str());
        current = current->link;
        count++;
    }
    cout << "===================================================\n";
    cout << "Total Patients: " << (count - 1) << "\n\n";
}

void showFront() {
    if (isEmpty()) {
        cout << "\n✗ Queue is empty!\n";
        return;
    }

    cout << "\n--- Next Patient to Attend ---\n";
    cout << "ID: " << front->patientID << "\n";
    cout << "Name: " << front->name << "\n";
    cout << "Age: " << front->age << "\n";
    cout << "Condition: " << front->condition << "\n";
    cout << "Severity: " << getSeverityText(front->severity) << "\n\n";
}

void searchPatient(string name) {
    if (isEmpty()) {
        cout << "\n✗ Queue is empty!\n";
        return;
    }

    Node *current = front;
    bool found = false;

    while (current != NULL) {
        if (current->name == name) {
            cout << "\n--- Patient Found ---\n";
            cout << "ID: " << current->patientID << "\n";
            cout << "Name: " << current->name << "\n";
            cout << "Age: " << current->age << "\n";
            cout << "Condition: " << current->condition << "\n";
            cout << "Severity: " << getSeverityText(current->severity) << "\n\n";
            found = true;
            break;
        }
        current = current->link;
    }

    if (!found) {
        cout << "✗ Patient '" << name << "' not found!"  << endl;
    }
}

void filterBySeverity(int severity) {
    if (isEmpty()) {
        cout << "✗ Queue is empty!"  << endl;
        return;
    }

    cout << "========== " << getSeverityText(severity) << " PATIENTS =========="  << endl;
    cout << "ID | Name          | Age | Condition"  << endl;
    cout << "=========================================="  << endl;

    Node *current = front;
    bool found = false;

    while (current != NULL) {
        if (current->severity == severity) {
            printf("%2d | %-13s | %3d | %s\n",
                   current->patientID,
                   current->name.c_str(),
                   current->age,
                   current->condition.c_str());
            found = true;
        }
        current = current->link;
    }

    if (!found) {
        cout << "No patients with " << getSeverityText(severity) << " severity" << endl;
    }
    cout << "=========================================="<< endl;
}

// ===== FILE OPERATIONS =====
void saveToFile(string filename) {
    if (isEmpty()) {
        cout << "✗ Queue is empty! Nothing to save."<< endl;
        return;
    }

    ofstream file(filename);

    if (!file) {
        cout << "✗ Error opening file for writing!" << endl;
        return;
    }

    // Write Header
    file << "ID,Name,Age,Condition,Severity" << endl;

    // Write Patient Data
    Node *current = front;
    while (current != NULL) {
        file << current->patientID << ","
             << current->name << ","
             << current->age << ","
             << current->condition << ","
             << getSeverityText(current->severity) << "\n";
        current = current->link;
    }

    file.close();
    cout << "✓ Data saved to '" << filename << "' successfully!" << endl;
}

void loadFromFile(string filename) {
    ifstream file(filename);

    if (!file) {
        cout << "✗ File '" << filename << "' not found!" << endl;
        return;
    }

    string line;
    getline(file, line);  // Skip header

    int loadCount = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        int id, age, severity;
        string name, condition;

        // Parse CSV: ID,Name,Age,Condition,Severity
        getline(ss, token, ','); id = stoi(token);
        getline(ss, token, ','); name = token;
        getline(ss, token, ','); age = stoi(token);
        getline(ss, token, ','); condition = token;
        getline(ss, token, ',');

        // Convert severity text to number
        if (token == "CRITICAL") severity = 1;
        else if (token == "HIGH") severity = 2;
        else if (token == "MEDIUM") severity = 3;
        else severity = 4;

        addPatient(name, age, condition, severity);
        loadCount++;
    }

    file.close();
    cout << "\n✓ Data loaded from '" << filename << "' successfully!" << endl;
    cout << "  Loaded " << loadCount << " patients" << endl;
}

// ===== MAIN MENU =====

void displayMenu() {
    cout << "\n=====================================" << endl;
    cout << "HOSPITAL QUEUE MANAGEMENT SYSTEM" << endl ;
    cout << "=====================================" << endl;
    cout << "1.  Add Patient" << endl;
    cout << "2.  Attend Patient (Remove from queue)" << endl;
    cout << "3.  Display Queue" << endl;
    cout << "4.  Show Front Patient" << endl;
    cout << "5.  Search Patient by Name" << endl;
    cout << "6.  Filter by Severity" << endl;
    cout << "7.  Save Data to File" << endl;
    cout << "8.  Load Data from File" << endl;
    cout << "9.  Open Web Interface" << endl;
    cout << "10. Exit" << endl;
    cout << "=====================================" << endl;
    cout << "Enter your choice: ";
}



// Function to open web browser and start server
void openWebInterface() {
    cout << "╔════════════════════════════════════════════════════════╗" << endl;
    cout << "║   Opening Web Interface...                             ║" << endl;
    cout << "╚════════════════════════════════════════════════════════╝" << endl;

    cout << "[*] Starting Web Server (npm run dev)..." << endl;
    cout << "[*] Opening browser in 3 seconds..." << endl;

#ifdef _WIN32
    // Windows
    system("start powershell -NoExit -Command \"cd %cd% && npm run dev\"");
    this_thread::sleep_for(chrono::seconds(3));
    system("start http://localhost:3000");
#elif __APPLE__
    // Mac
    system("open -a Terminal .");
    this_thread::sleep_for(chrono::seconds(2));
    system("open http://localhost:3000");
#else
    // Linux
    system("gnome-terminal &");
    this_thread::sleep_for(chrono::seconds(2));
    system("xdg-open http://localhost:3000");
#endif

    cout << "[✓] Web Interface opened!\n";
    cout << "[✓] Keep this window open\n";
    cout << "[✓] Terminal is running the server\n";
    cout << "[✓] Browser is ready\n\n";

    this_thread::sleep_for(chrono::seconds(2));
}
int main() {
    int choice;
    string name, condition, filename;
    int age, severity;

    cout << "╔════════════════════════════════════════════════════════╗" << endl;
    cout << "║   Hospital Patient Queue Management System (C++)       ║" << endl;
    cout << "║   Using Priority Queue with Linked List                ║" << endl;
    cout << "╚════════════════════════════════════════════════════════╝" << endl;

    // Open web interface at startup
    openWebInterface();

    while (true) {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            cout << "--- Add New Patient ---" << endl;
            cout << "Enter patient name: ";
            getline(cin, name);

            cout << "Enter age: ";
            cin >> age;
            cin.ignore();

            cout << "Enter medical condition: ";
            getline(cin, condition);

            cout << "Severity Levels:" << endl;
            cout << "  1 = CRITICAL (Most Urgent)" << endl;
            cout << "  2 = HIGH" << endl;
            cout << "  3 = MEDIUM" << endl;
            cout << "  4 = LOW (Least Urgent)" << endl;
            cout << "Enter severity (1-4): ";
            cin >> severity;
            cin.ignore();

            if (severity >= 1 && severity <= 4) {
                addPatient(name, age, condition, severity);
            } else {
                cout << "✗ Invalid severity level! Please enter 1-4." << endl;
            }
            break;
        }
        case 2:
            attendPatient();
            break;

        case 3:
            displayQueue();
            break;

        case 4:
            showFront();
            break;

        case 5: {
            cout << "Enter patient name to search: " << endl;
            getline(cin, name);
            searchPatient(name);
            break;
        }
        case 6: {
            cout << "Filter by Severity:";
            cout << "1 = CRITICAL, 2 = HIGH, 3 = MEDIUM, 4 = LOW" << endl;
            cout << "Enter severity: ";
            cin >> severity;
            cin.ignore();

            if (severity >= 1 && severity <= 4) {
                filterBySeverity(severity);
            } else {
                cout << "✗ Invalid severity!" << endl;
            }
            break;
        }
        case 7: {
            cout << "Enter filename to save (default: data.csv): ";
            getline(cin, filename);
            if (filename.empty()) filename = "data.csv";
            saveToFile(filename);
            break;
        }
        case 8: {
            cout << "Enter filename to load (default: data.csv): ";
            getline(cin, filename);
            if (filename.empty()) filename = "data.csv";
            loadFromFile(filename);
            break;
        }
        case 9: {
            openWebInterface();
            break;
        }
        case 10: {
            cout << "╔════════════════════════════════════════════════════════╗" << endl;
            cout << "║         Thank you for using Hospital Queue System      ║" << endl;
            cout << "║                    Goodbye!                            ║" << endl;
            cout << "╚════════════════════════════════════════════════════════╝" << endl;
            return 0;
        }
        default:
            cout << "✗ Invalid choice! Please enter 1-10." << endl;
        }
    }

    return 0;
}
