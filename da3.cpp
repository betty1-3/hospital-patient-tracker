/*
Project Title: Hospital Patient + Visit Tracker
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

// ================= PATIENT CLASS =================
class Patient {
private:
    int patientID;
    string name;
    int age;
    string phone;

public:
    Patient(int id, string n, int a, string p) {
        patientID = id;
        name = n;
        age = a;
        phone = p;
    }

    int getID() {
        return patientID;
    }

    string toFileString() {
        return to_string(patientID) + "," + name + "," + to_string(age) + "," + phone;
    }

    void display() {
        cout << "ID: " << patientID
             << ", Name: " << name
             << ", Age: " << age
             << ", Phone: " << phone << endl;
    }
};

// ================= VISIT CLASS =================
class Visit {
private:
    int patientID;
    string date;
    string diagnosis;
    string prescription;

public:
    Visit(int id, string d, string diag, string pres) {
        patientID = id;
        date = d;
        diagnosis = diag;
        prescription = pres;
    }

    int getPatientID() {
        return patientID;
    }

    string getDate() {
        return date;
    }

    string toFileString() {
        return to_string(patientID) + "," + date + "," + diagnosis + "," + prescription;
    }

    void display() {
        cout << "Date: " << date
             << ", Diagnosis: " << diagnosis
             << ", Prescription: " << prescription << endl;
    }
};

// ================= HOSPITAL SYSTEM =================
class HospitalSystem {
private:
    vector<Patient> patients;
    vector<Visit> visits;

    bool patientExists(int id) {
        for (auto &p : patients) {
            if (p.getID() == id)
                return true;
        }
        return false;
    }

public:
    void loadData() {
        ifstream pFile("patients.txt");
        ifstream vFile("visits.txt");

        string line;

        if (!pFile) {
            cout << "patients.txt not found. Starting fresh.\n";
        } else {
            while (getline(pFile, line)) {
                stringstream ss(line);
                string id, name, age, phone;

                getline(ss, id, ',');
                getline(ss, name, ',');
                getline(ss, age, ',');
                getline(ss, phone, ',');

                patients.push_back(Patient(stoi(id), name, stoi(age), phone));
            }
        }

        if (!vFile) {
            cout << "visits.txt not found. Starting fresh.\n";
        } else {
            while (getline(vFile, line)) {
                stringstream ss(line);
                string id, date, diag, pres;

                getline(ss, id, ',');
                getline(ss, date, ',');
                getline(ss, diag, ',');
                getline(ss, pres, ',');

                visits.push_back(Visit(stoi(id), date, diag, pres));
            }
        }

        pFile.close();
        vFile.close();
    }

    void saveData() {
        ofstream pFile("patients.txt");
        ofstream vFile("visits.txt");

        for (auto &p : patients)
            pFile << p.toFileString() << endl;

        for (auto &v : visits)
            vFile << v.toFileString() << endl;

        pFile.close();
        vFile.close();
    }

    void registerPatient() {
        int id, age;
        string name, phone;

        cout << "Enter Patient ID: ";
        cin >> id;
        if (cin.fail()) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        if (patientExists(id)) {
            cout << "Patient ID already exists!\n";
            return;
        }

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        if (cin.fail() || age <= 0 || age > 120) {
            cout << "Invalid age!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        cout << "Enter Phone: ";
        cin >> phone;

        patients.push_back(Patient(id, name, age, phone));
        cout << "Patient Registered Successfully!\n";
    }

    void addVisit() {
        int id;
        string date, diag, pres;

        cout << "Enter Patient ID: ";
        cin >> id;
        if (cin.fail()) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        if (!patientExists(id)) {
            cout << "Patient not found!\n";
            return;
        }

        cin.ignore();
        cout << "Enter Date (DD-MM): ";
        getline(cin, date);

        cout << "Enter Diagnosis: ";
        getline(cin, diag);

        cout << "Enter Prescription: ";
        getline(cin, pres);

        visits.push_back(Visit(id, date, diag, pres));
        cout << "Visit added successfully!\n";
    }

    void showPatientHistory() {
        int id;
        cout << "Enter Patient ID: ";
        cin >> id;

        if (cin.fail()) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        bool found = false;

        cout << "\n--- Patient Visits ---\n";
        for (auto &v : visits) {
            if (v.getPatientID() == id) {
                v.display();
                found = true;
            }
        }

        if (!found)
            cout << "No visits found.\n";
    }

    void frequentVisitors(int n) {
        bool found = false;

        cout << "\n--- Frequent Visitors ---\n";

        for (auto &p : patients) {
            int count = 0;

            for (auto &v : visits) {
                if (v.getPatientID() == p.getID())
                    count++;
            }

            if (count > n) {
                p.display();
                cout << "Visit Count: " << count << endl;
                found = true;
            }
        }

        if (!found)
            cout << "No frequent visitors\n";
    }

    void monthlyVisitCount() {
        string month;
        cout << "Enter Month (MM): ";
        cin >> month;

        int count = 0;

        for (auto &v : visits) {
            if (v.getDate().substr(3, 2) == month)
                count++;
        }

        cout << "Total visits in month " << month << ": " << count << endl;
    }
};

// ================= MAIN =================
int main() {
    HospitalSystem hs;
    hs.loadData();

    int choice;

    do {
        cout << "\n===== HOSPITAL SYSTEM =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Add Visit\n";
        cout << "3. Show Patient History\n";
        cout << "4. Frequent Visitors\n";
        cout << "5. Monthly Visit Count\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue; // FIXED
        }

        switch (choice) {
        case 1:
            hs.registerPatient();
            break;
        case 2:
            hs.addVisit();
            break;
        case 3:
            hs.showPatientHistory();
            break;
        case 4: {
            int n;
            cout << "Enter visit threshold: ";
            cin >> n;

            if (cin.fail()) {
                cout << "Invalid input!\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            hs.frequentVisitors(n);
            break;
        }
        case 5:
            hs.monthlyVisitCount();
            break;
        case 6:
            hs.saveData();
            cout << "Data saved. Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}