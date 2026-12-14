#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>1
#include <limits>
#include <cctype>
#include <stdexcept>
#include <cmath>

using namespace std;

const int MAX_PATIENTS = 100;
const int MAX_VISITS = 100;

struct Date {
    int day, month, year;
};

struct Visit {
    Date visitDate;
    string diagnosisCode;
    int prescribedDays;
    double fee;
};

bool isValidDate(const Date &date);

class Patient {
private:
    string patientID;
    string patientName;
    int age;
    Visit visits[MAX_VISITS];
    int visitCount;

public:
    Patient() {
        patientID = "";
        patientName = "";
        age = 0;
        visitCount = 0;
    }

    void setDetails(string id, string name, int patientAge) {
        patientID = id;
        patientName = name;
        age = patientAge;
    }

    string getID() const {
        return patientID;
    }

    string getName() const {
        return patientName;
    }

    int getAge() const {
        return age;
    }

    int getVisitCount() const {
        return visitCount;
    }

    bool addVisitToArray(const Visit &visit) {
        if (visitCount >= MAX_VISITS) {
            return false;
        }
        visits[visitCount] = visit;
        visitCount++;
        return true;
    }

    void clearVisits() {
        visitCount = 0;
    }

    void displayHistory() const {
        if (visitCount == 0) {
            cout << "\nNo visit records found for this patient.\n";
            return;
        }

        cout << "\n===============================================================\n";
        cout << "                 PATIENT MEDICAL HISTORY\n";
        cout << "===============================================================\n";
        cout << "Patient ID   : " << patientID << "\n";
        cout << "Patient Name : " << patientName << "\n";
        cout << "Age          : " << age << "\n\n";

        cout << left << setw(14) << "Date"
             << setw(18) << "Diagnosis"
             << setw(16) << "Prescribed Days"
             << right << setw(12) << "Fee (Rs.)" << "\n";
        cout << "---------------------------------------------------------------\n";

        double totalFee = 0;

        for (int i = 0; i < visitCount; i++) {
            const Visit &v = visits[i];

            // Build the date separately so single-digit day/month values
            // are displayed correctly (for example, 02-02-2026).
            ostringstream dateText;
            dateText << setfill('0') << setw(2) << v.visitDate.day << "-"
                     << setw(2) << v.visitDate.month << "-"
                     << setw(4) << v.visitDate.year;

            cout << left << setw(14) << dateText.str()
                 << setw(18) << v.diagnosisCode
                 << setw(16) << v.prescribedDays
                 << right << fixed << setprecision(2)
                 << setw(12) << v.fee << "\n";

            totalFee += v.fee;
        }

        cout << "---------------------------------------------------------------\n";
        cout << "Total visits: " << visitCount << "\n";
        cout << "Total fee paid: Rs. " << fixed << setprecision(2)
             << totalFee << "\n";
    }

    void showSummary() const {
        if (visitCount == 0) {
            cout << "\nNo visit records available to calculate summary.\n";
            return;
        }
        double totalFee = 0;
        int highestCount = 0;
        string mostFrequentDiagnosis = "N/A";

        for (int i = 0; i < visitCount; i++) {
            totalFee += visits[i].fee;

            int count = 0;
            for (int j = 0; j < visitCount; j++) {
                if (visits[i].diagnosisCode == visits[j].diagnosisCode) {
                    count++;
                }
            }

            if (count > highestCount) {
                highestCount = count;
                mostFrequentDiagnosis = visits[i].diagnosisCode;
            }
        }

        cout << "\n========== PATIENT SUMMARY ==========\n";
        cout << "Patient Name              : " << patientName << "\n";
        cout << "Patient ID                : " << patientID << "\n";
        cout << "Total number of visits    : " << visitCount << "\n";
        cout << "Most frequent diagnosis   : " << mostFrequentDiagnosis
             << " (" << highestCount << " times)\n";
        cout << "Total fee paid            : Rs. "
             << fixed << setprecision(2) << totalFee << "\n";
        cout << "=====================================\n";
    }
};

class HistoryManager {
public:
    static string getHistoryFileName(string patientID) {
        return "patient_" + patientID + ".txt";
    }

    static bool appendVisit(string patientID, const Visit &visit) {
        ofstream file(getHistoryFileName(patientID).c_str(), ios::app);

        if (!file.is_open()) {
            throw runtime_error("Unable to open patient history file.");
        }

        file << visit.visitDate.day << "|"
             << visit.visitDate.month << "|"
             << visit.visitDate.year << "|"
             << visit.diagnosisCode << "|"
             << visit.prescribedDays << "|"
             << fixed << setprecision(2) << visit.fee << "\n";

        if (!file.good()) {
            throw runtime_error("Error while writing visit record.");
        }

        file.close();
        return true;
    }

    static void loadVisits(Patient &patient) {
        patient.clearVisits();

        ifstream file(getHistoryFileName(patient.getID()).c_str());

        if (!file.is_open()) {
            // A patient may not have any visits yet.
            return;
        }

        string line;
        int lineNumber = 0;

        while (getline(file, line)) {
            lineNumber++;

            if (line.empty()) {
                continue;
            }

            stringstream ss(line);
            string dayText, monthText, yearText;
            string diagnosis, daysText, feeText, extra;

            if (!getline(ss, dayText, '|') ||
                !getline(ss, monthText, '|') ||
                !getline(ss, yearText, '|') ||
                !getline(ss, diagnosis, '|') ||
                !getline(ss, daysText, '|') ||
                !getline(ss, feeText, '|') ||
                getline(ss, extra, '|')) {
                cout << "Warning: Skipping malformed line "
                     << lineNumber << ".\n";
                continue;
            }

            try {
                Visit visit;
                size_t used = 0;

                visit.visitDate.day = stoi(dayText, &used);
                if (used != dayText.size()) throw runtime_error("Invalid day");

                visit.visitDate.month = stoi(monthText, &used);
                if (used != monthText.size()) throw runtime_error("Invalid month");

                visit.visitDate.year = stoi(yearText, &used);
                if (used != yearText.size()) throw runtime_error("Invalid year");

                visit.prescribedDays = stoi(daysText, &used);
                if (used != daysText.size()) throw runtime_error("Invalid days");

                visit.fee = stod(feeText, &used);
                if (used != feeText.size()) throw runtime_error("Invalid fee");

                if (!isValidDate(visit.visitDate) ||
                    diagnosis.empty() ||
                    visit.prescribedDays < 0 ||
                    !isfinite(visit.fee) || visit.fee < 0) {
                    throw runtime_error("Record values are out of range");
                }

                visit.diagnosisCode = diagnosis;

                if (!patient.addVisitToArray(visit)) {
                    cout << "Warning: Visit array is full. Remaining records "
                         << "cannot be loaded.\n";
                    break;
                }
            }
            catch (...) {
                cout << "Warning: Skipping invalid record on line "
                     << lineNumber << ".\n";
            }
        }

        file.close();
    }
};

bool isValidPatientID(const string &id) {
    if (id.empty()) return false;

    for (size_t i = 0; i < id.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }
    return true;
}

bool isValidDate(const Date &date) {
    if (date.year < 1 || date.month < 1 || date.month > 12 ||
        date.day < 1 || date.day > 31) {
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

    bool leapYear = (date.year % 400 == 0) ||
                    (date.year % 4 == 0 && date.year % 100 != 0);

    if (leapYear) daysInMonth[1] = 29;

    return date.day <= daysInMonth[date.month - 1];
}

int findPatient(Patient patients[], int patientCount, string id) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getID() == id) {
            return i;
        }
    }
    return -1;
}

void savePatientDetails(const Patient &patient) {
    ofstream file("patients.txt", ios::app);

    if (!file.is_open()) {
        throw runtime_error("Unable to open patients.txt");
    }

    file << patient.getID() << "|"
         << patient.getName() << "|"
         << patient.getAge() << "\n";

    if (!file.good()) {
        throw runtime_error("Unable to save patient details.");
    }
}

void loadPatients(Patient patients[], int &patientCount) {
    ifstream file("patients.txt");

    if (!file.is_open()) {
        return; // First run: patient list file does not exist yet.
    }

    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, ageText, extra;

        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, ageText, '|') ||
            getline(ss, extra, '|')) {
            cout << "Warning: Invalid patient details skipped.\n";
            continue;
        }

        try {
            size_t used = 0;
            int age = stoi(ageText, &used);

            if (used != ageText.size() || !isValidPatientID(id) ||
                name.empty() || age < 0 || age > 120) {
                throw runtime_error("Invalid patient details");
            }

            if (findPatient(patients, patientCount, id) == -1 &&
                patientCount < MAX_PATIENTS) {
                patients[patientCount].setDetails(id, name, age);
                patientCount++;
            }
        }
        catch (...) {
            cout << "Warning: Invalid patient details skipped.\n";
        }
    }

    file.close();
}

int readInteger(string message) {
    int value;

    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void registerPatient(Patient patients[], int &patientCount) {
    if (patientCount >= MAX_PATIENTS) {
        cout << "\nPatient list is full.\n";
        return;
    }

    string id, name;
    int age;

    cout << "\nEnter patient ID (numbers only): ";
    getline(cin, id);

    if (!isValidPatientID(id)) {
        cout << "Invalid ID. Use numbers only.\n";
        return;
    }

    if (findPatient(patients, patientCount, id) != -1) {
        cout << "This patient ID already exists.\n";
        return;
    }

    cout << "Enter patient name: ";
    getline(cin, name);

    if (name.empty() || name.find('|') != string::npos) {
        cout << "Invalid name.\n";
        return;
    }

    age = readInteger("Enter patient age: ");

    if (age < 0 || age > 120) {
        cout << "Please enter a valid age.\n";
        return;
    }

    patients[patientCount].setDetails(id, name, age);

    try {
        savePatientDetails(patients[patientCount]);
        patientCount++;
        cout << "\nPatient registered successfully.\n";
    }
    catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void addNewVisit(Patient patients[], int patientCount) {
    string id;

    cout << "\nEnter patient ID: ";
    getline(cin, id);

    int index = findPatient(patients, patientCount, id);

    if (index == -1) {
        cout << "Patient not found. Please register the patient first.\n";
        return;
    }

    Visit visit;

    cout << "\nAdding visit for: " << patients[index].getName() << "\n";

    visit.visitDate.day = readInteger("Enter day: ");
    visit.visitDate.month = readInteger("Enter month: ");
    visit.visitDate.year = readInteger("Enter year: ");

    if (!isValidDate(visit.visitDate)) {
        cout << "Invalid date. Visit was not saved.\n";
        return;
    }

    cout << "Enter diagnosis code (example: FEVER01): ";
    getline(cin, visit.diagnosisCode);

    if (visit.diagnosisCode.empty() ||
        visit.diagnosisCode.find('|') != string::npos) {
        cout << "Invalid diagnosis code.\n";
        return;
    }

    visit.prescribedDays = readInteger("Enter prescribed days: ");
    if (visit.prescribedDays < 0) {
        cout << "Prescribed days cannot be negative.\n";
        return;
    }

    cout << "Enter consultation fee (Rs.): ";
    if (!(cin >> visit.fee)) {
        cout << "Invalid fee.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!isfinite(visit.fee) || visit.fee < 0) {
        cout << "Please enter a valid, non-negative fee.\n";
        return;
    }

    try {
        HistoryManager::appendVisit(id, visit);
        cout << "\nVisit saved successfully.\n";
    }
    catch (const exception &e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void showPatientHistory(Patient patients[], int patientCount) {
    string id;

    cout << "\nEnter patient ID: ";
    getline(cin, id);

    int index = findPatient(patients, patientCount, id);

    if (index == -1) {
        cout << "Patient not found.\n";
        return;
    }

    HistoryManager::loadVisits(patients[index]);
    patients[index].displayHistory();
}

void showPatientSummary(Patient patients[], int patientCount) {
    string id;

    cout << "\nEnter patient ID: ";
    getline(cin, id);

    int index = findPatient(patients, patientCount, id);

    if (index == -1) {
        cout << "Patient not found.\n";
        return;
    }

    HistoryManager::loadVisits(patients[index]);
    patients[index].showSummary();
}

void displayAllPatients(Patient patients[], int patientCount) {
    if (patientCount == 0) {
        cout << "\nNo patients registered yet.\n";
        return;
    }

    cout << "\n================ PATIENT LIST ================\n";
    cout << left << setw(15) << "Patient ID"
         << setw(25) << "Patient Name"
         << setw(10) << "Age" << "\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < patientCount; i++) {
        cout << left << setw(15) << patients[i].getID()
             << setw(25) << patients[i].getName()
             << setw(10) << patients[i].getAge() << "\n";
    }
}

int main() {
    Patient patients[MAX_PATIENTS];
    int patientCount = 0;

    loadPatients(patients, patientCount);

    int choice;

    do {
        cout << "\n\n===============================================\n";
        cout << "       PATIENT MEDICAL HISTORY RECORD KEEPER\n";
        cout << "===============================================\n";
        cout << "1. Register New Patient\n";
        cout << "2. Add New Visit\n";
        cout << "3. View Complete Patient History\n";
        cout << "4. View Patient Summary\n";
        cout << "5. Display All Patients\n";
        cout << "6. Exit\n";
        cout << "===============================================\n";

        choice = readInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                registerPatient(patients, patientCount);
                break;

            case 2:
                addNewVisit(patients, patientCount);
                break;

            case 3:
                showPatientHistory(patients, patientCount);
                break;

            case 4:
                showPatientSummary(patients, patientCount);
                break;

            case 5:
                displayAllPatients(patients, patientCount);
                break;

            case 6:
                cout << "\nThank you for using the Patient Medical "
                     << "History Record Keeper.\n";
                break;

            default:
                cout << "\nInvalid choice. Please select 1 to 6.\n";
        }

    } while (choice != 6);

    return 0;
}
