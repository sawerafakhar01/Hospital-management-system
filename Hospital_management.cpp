#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    string assignedDoctor;
    double billAmount;
};

const string FILE_NAME = "patients_records.txt";

void addPatient() {
    Patient p;
    ofstream outFile(FILE_NAME, ios::app);

    if (!outFile) {
        cout << "Error opening file for writing!\n";
        return;
    }

    cout << "\n--- Register New Patient ---\n";
    cout << "Enter Patient ID: ";
    cin >> p.id;
    cin.ignore();

    cout << "Enter Patient Name: ";
    getline(cin, p.name);

    cout << "Enter Age: ";
    cin >> p.age;
    cin.ignore();

    cout << "Enter Gender (M/F): ";
    getline(cin, p.gender);

    cout << "Enter Diagnosis / Disease: ";
    getline(cin, p.disease);

    cout << "Enter Assigned Doctor: ";
    getline(cin, p.assignedDoctor);

    cout << "Enter Consultation & Treatment Fee (PKR): ";
    cin >> p.billAmount;

    outFile << p.id << "|" << p.name << "|" << p.age << "|"
            << p.gender << "|" << p.disease << "|"
            << p.assignedDoctor << "|" << p.billAmount << "\n";

    outFile.close();
    cout << "\n[Success] Patient record saved successfully!\n";
}

void viewAllPatients() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo patient records found yet.\n";
        return;
    }

    cout << "\n=========================================================================================\n";
    cout << left << setw(8) << "ID"
         << setw(20) << "Patient Name"
         << setw(6) << "Age"
         << setw(8) << "Gender"
         << setw(18) << "Diagnosis"
         << setw(18) << "Doctor"
         << setw(10) << "Bill (PKR)" << "\n";
    cout << "=========================================================================================\n";

    string line;
    bool hasRecords = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        hasRecords = true;

        size_t pos = 0;
        string tokens[7];
        int index = 0;

        while ((pos = line.find('|')) != string::npos && index < 6) {
            tokens[index++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        tokens[6] = line;

        cout << left << setw(8) << tokens[0]
             << setw(20) << tokens[1]
             << setw(6) << tokens[2]
             << setw(8) << tokens[3]
             << setw(18) << tokens[4]
             << setw(18) << tokens[5]
             << setw(10) << tokens[6] << "\n";
    }

    if (!hasRecords) {
        cout << "No records available.\n";
    }
    cout << "=========================================================================================\n";
    inFile.close();
}

void searchPatient() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo patient records found.\n";
        return;
    }

    int searchId;
    cout << "\nEnter Patient ID to search: ";
    cin >> searchId;

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        size_t pos = line.find('|');
        int currentId = stoi(line.substr(0, pos));

        if (currentId == searchId) {
            found = true;
            string tokens[7];
            int index = 0;
            while ((pos = line.find('|')) != string::npos && index < 6) {
                tokens[index++] = line.substr(0, pos);
                line.erase(0, pos + 1);
            }
            tokens[6] = line;

            cout << "\n--- Patient Record Found ---\n";
            cout << "Patient ID      : " << tokens[0] << "\n";
            cout << "Name            : " << tokens[1] << "\n";
            cout << "Age / Gender    : " << tokens[2] << " / " << tokens[3] << "\n";
            cout << "Diagnosis       : " << tokens[4] << "\n";
            cout << "Assigned Doctor : " << tokens[5] << "\n";
            cout << "Total Bill      : PKR " << tokens[6] << "\n";
            break;
        }
    }

    if (!found) {
        cout << "\n[Info] No patient found with ID " << searchId << ".\n";
    }
    inFile.close();
}

int main() {
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "     HOSPITAL MANAGEMENT SYSTEM (C++)    \n";
        cout << "=========================================\n";
        cout << "1. Register New Patient\n";
        cout << "2. View All Patient Records\n";
        cout << "3. Search Patient by ID\n";
        cout << "4. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                addPatient();
                break;
            case 2:
                viewAllPatients();
                break;
            case 3:
                searchPatient();
                break;
            case 4:
                cout << "\nExiting Hospital Management System. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice! Please select 1-4.\n";
        }
    } while (choice != 4);

    return 0;
}
