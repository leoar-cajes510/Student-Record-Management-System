// StudentRecordSystem.cpp
// Console-based Student Record Management System for Windows
// Requirements: Windows console colors, file handling, vector storage, modular design

#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <thread>
#include <chrono>
#include <cctype>

using namespace std;

// -----------------------------
// Data Structure
// -----------------------------
struct Student {
    string studentID;
    string schoolEmail;
    string enrollmentStatus;
    string yearLevel;
    string course;
};

// In-memory storage
vector<Student> students;
const string DATA_FILE = "students.txt";

// -----------------------------
// Color & UI Helpers
// -----------------------------
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void clearScreen() {
    system("cls");
}

void loadingEffect() {
    cout << "Processing";
    for (int i = 0; i < 6; ++i) {
        cout << "." << flush;
        Sleep(300);
    }
    cout << "\n";
}

// Trim helpers
static inline string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static inline string toLowerStr(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return tolower(c); });
    return s;
}

bool isCancelInput(const string &input) {
    string s = toLowerStr(trim(input));
    return (s == "0" || s == "cancel");
}

void pause() {
    setColor(7);
    system("pause");
}

// Professional header
void printHeader() {
    setColor(11); // Light Aqua
    cout << "========================================" << '\n';
    cout << "   STUDENT RECORD MANAGEMENT SYSTEM" << '\n';
    cout << "========================================" << "\n\n";
    setColor(7);
}

// -----------------------------
// File I/O Functions
// -----------------------------
// Load from students.txt into vector
void loadFromFile(vector<Student> &list) {
    list.clear();
    ifstream fin(DATA_FILE);
    if (!fin.is_open()) {
        // If file doesn't exist, create an empty one
        ofstream fout(DATA_FILE, ios::app);
        return;
    }
    string line;
    while (getline(fin, line)) {
        if (trim(line).empty()) continue;
        stringstream ss(line);
        string item;
        Student s;
        // CSV: studentID,schoolEmail,enrollmentStatus,yearLevel,course
        if (!getline(ss, s.studentID, ',')) continue;
        if (!getline(ss, s.schoolEmail, ',')) continue;
        if (!getline(ss, s.enrollmentStatus, ',')) continue;
        if (!getline(ss, s.yearLevel, ',')) continue;
        if (!getline(ss, s.course, '\n')) continue;
        s.studentID = trim(s.studentID);
        s.schoolEmail = trim(s.schoolEmail);
        s.enrollmentStatus = trim(s.enrollmentStatus);
        s.yearLevel = trim(s.yearLevel);
        s.course = trim(s.course);
        list.push_back(s);
    }
    fin.close();
}

// Save vector to students.txt
void saveToFile(const vector<Student> &list) {
    ofstream fout(DATA_FILE, ios::trunc);
    for (const auto &s : list) {
        fout << s.studentID << "," << s.schoolEmail << "," << s.enrollmentStatus << "," << s.yearLevel << "," << s.course << "\n";
    }
    fout.close();
}

// -----------------------------
// Logic Helpers
// -----------------------------
int findStudentIndexByID(const vector<Student> &list, const string &id) {
    for (size_t i = 0; i < list.size(); ++i) {
        if (list[i].studentID == id) return (int)i;
    }
    return -1;
}

// Numeric-aware comparator for studentID
bool studentIDLess(const Student &a, const Student &b) {
    try {
        long long ai = stoll(a.studentID);
        long long bi = stoll(b.studentID);
        return ai < bi;
    } catch (...) {
        return a.studentID < b.studentID;
    }
}

void sortRecords(vector<Student> &list) {
    sort(list.begin(), list.end(), studentIDLess);
}

// -----------------------------
// CRUD Operations
// -----------------------------
void createRecord(vector<Student> &list) {
    clearScreen();
    printHeader();
    setColor(14); // Menu Options (light yellow)
    cout << "Create New Student Record (type 0 or cancel to abort)" << "\n\n";
    setColor(7);

    Student s;
    // Student ID
    while (true) {
        cout << "Student ID: ";
        string input; getline(cin, input);
        if (isCancelInput(input)) {
            setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7);
            pause(); return;
        }
        input = trim(input);
        if (input.empty()) {
            setColor(12); cout << "Student ID cannot be empty." << '\n'; setColor(7);
            continue;
        }
        if (findStudentIndexByID(list, input) != -1) {
            setColor(12); cout << "Student ID must be unique. This ID already exists." << '\n'; setColor(7);
            continue;
        }
        s.studentID = input; break;
    }

    // School Email
    while (true) {
        cout << "School Email: "; string input; getline(cin, input);
        if (isCancelInput(input)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
        input = trim(input);
        if (input.empty()) { setColor(12); cout << "School Email cannot be empty." << '\n'; setColor(7); continue; }
        s.schoolEmail = input; break;
    }

    // Enrollment Status
    while (true) {
        cout << "Enrollment Status: "; string input; getline(cin, input);
        if (isCancelInput(input)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
        input = trim(input);
        if (input.empty()) { setColor(12); cout << "Enrollment Status cannot be empty." << '\n'; setColor(7); continue; }
        s.enrollmentStatus = input; break;
    }

    // Year Level
    while (true) {
        cout << "Year Level: "; string input; getline(cin, input);
        if (isCancelInput(input)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
        input = trim(input);
        if (input.empty()) { setColor(12); cout << "Year Level cannot be empty." << '\n'; setColor(7); continue; }
        s.yearLevel = input; break;
    }

    // Course
    while (true) {
        cout << "Course: "; string input; getline(cin, input);
        if (isCancelInput(input)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
        input = trim(input);
        if (input.empty()) { setColor(12); cout << "Course cannot be empty." << '\n'; setColor(7); continue; }
        s.course = input; break;
    }

    // Add, save, feedback
    list.push_back(s);
    saveToFile(list);
    loadingEffect();
    setColor(10); cout << "Record created successfully." << '\n'; setColor(7);
    pause();
}

void displayTable(const vector<Student> &list) {
    // Column widths
    const int wID = 12, wEmail = 30, wEnroll = 18, wYear = 10, wCourse = 22;
    // Header
    cout << setfill('-') << setw(wID + wEmail + wEnroll + wYear + wCourse + 15) << "" << setfill(' ') << "\n";
    cout << "| " << left << setw(wID) << "Student ID" << " | " << left << setw(wEmail) << "School Email" << " | " << left << setw(wEnroll) << "Enrollment Status" << " | " << left << setw(wYear) << "Year" << " | " << left << setw(wCourse) << "Course" << " |\n";
    cout << setfill('-') << setw(wID + wEmail + wEnroll + wYear + wCourse + 15) << "" << setfill(' ') << "\n";

    for (const auto &s : list) {
        cout << "| " << left << setw(wID) << s.studentID << " | " << left << setw(wEmail) << s.schoolEmail << " | " << left << setw(wEnroll) << s.enrollmentStatus << " | " << left << setw(wYear) << s.yearLevel << " | " << left << setw(wCourse) << s.course << " |\n";
    }
    cout << setfill('-') << setw(wID + wEmail + wEnroll + wYear + wCourse + 15) << "" << setfill(' ') << "\n";
}

void viewRecords(vector<Student> &list) {
    clearScreen(); printHeader();
    if (list.empty()) {
        setColor(12); cout << "No records to display." << '\n'; setColor(7); pause(); return;
    }
    // Sort numerically by ID
    vector<Student> temp = list;
    sortRecords(temp);
    displayTable(temp);

    // After display options
    setColor(14); cout << "\n1 = Search by ID    2 = Return to Main Menu" << '\n'; setColor(7);
    cout << "Choice: "; string choice; getline(cin, choice);
    if (isCancelInput(choice)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
    choice = trim(choice);
    if (choice == "1") {
        cout << "Enter Student ID to search (or 0/cancel): "; string id; getline(cin, id);
        if (isCancelInput(id)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
        id = trim(id);
        int idx = findStudentIndexByID(list, id);
        if (idx == -1) { setColor(12); cout << "Student not found." << '\n'; setColor(7); pause(); return; }
        // Show full details
        const Student &s = list[idx];
        setColor(11);
        cout << "\n--- Student Details ---" << '\n'; setColor(7);
        cout << "Student ID: " << s.studentID << '\n';
        cout << "School Email: " << s.schoolEmail << '\n';
        cout << "Enrollment Status: " << s.enrollmentStatus << '\n';
        cout << "Year Level: " << s.yearLevel << '\n';
        cout << "Course: " << s.course << '\n';
        pause();
    } else {
        // Return to menu
        return;
    }
}

void updateRecord(vector<Student> &list) {
    clearScreen(); printHeader();
    cout << "Update Student Record (type 0 or cancel to abort)" << "\n\n";
    cout << "Enter Student ID to update: "; string id; getline(cin, id);
    if (isCancelInput(id)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
    id = trim(id);
    int idx = findStudentIndexByID(list, id);
    if (idx == -1) { setColor(12); cout << "Student not found." << '\n'; setColor(7); pause(); return; }
    Student &s = list[idx];

    while (true) {
        clearScreen(); printHeader();
        setColor(14); cout << "Select field to update (type 0 or cancel to abort):" << '\n'; setColor(7);
        cout << "1. School Email\n2. Student ID\n3. Enrollment Status\n4. Year Level\n5. Course\n6. Return to Main Menu\n";
        cout << "Choice: "; string choice; getline(cin, choice);
        if (isCancelInput(choice)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
        choice = trim(choice);
        if (choice == "1") {
            cout << "New School Email: "; string in; getline(cin, in);
            if (isCancelInput(in)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
            in = trim(in); if (in.empty()) { setColor(12); cout << "Value cannot be empty." << '\n'; setColor(7); pause(); continue; }
            s.schoolEmail = in;
        } else if (choice == "2") {
            cout << "New Student ID: "; string in; getline(cin, in);
            if (isCancelInput(in)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
            in = trim(in); if (in.empty()) { setColor(12); cout << "Value cannot be empty." << '\n'; setColor(7); pause(); continue; }
            // Ensure uniqueness
            int found = findStudentIndexByID(list, in);
            if (found != -1 && found != idx) { setColor(12); cout << "Student ID must be unique." << '\n'; setColor(7); pause(); continue; }
            s.studentID = in;
        } else if (choice == "3") {
            cout << "New Enrollment Status: "; string in; getline(cin, in);
            if (isCancelInput(in)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
            in = trim(in); if (in.empty()) { setColor(12); cout << "Value cannot be empty." << '\n'; setColor(7); pause(); continue; }
            s.enrollmentStatus = in;
        } else if (choice == "4") {
            cout << "New Year Level: "; string in; getline(cin, in);
            if (isCancelInput(in)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
            in = trim(in); if (in.empty()) { setColor(12); cout << "Value cannot be empty." << '\n'; setColor(7); pause(); continue; }
            s.yearLevel = in;
        } else if (choice == "5") {
            cout << "New Course: "; string in; getline(cin, in);
            if (isCancelInput(in)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
            in = trim(in); if (in.empty()) { setColor(12); cout << "Value cannot be empty." << '\n'; setColor(7); pause(); continue; }
            s.course = in;
        } else if (choice == "6") {
            return;
        } else {
            setColor(12); cout << "Invalid choice." << '\n'; setColor(7); pause(); continue;
        }
        // Save after a successful update
        saveToFile(list);
        loadingEffect(); setColor(10); cout << "Record updated successfully." << '\n'; setColor(7); pause(); return;
    }
}

void deleteRecord(vector<Student> &list) {
    clearScreen(); printHeader();
    cout << "Delete Student Record (type 0 or cancel to abort)" << "\n\n";
    cout << "Enter Student ID to delete: "; string id; getline(cin, id);
    if (isCancelInput(id)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
    id = trim(id);
    int idx = findStudentIndexByID(list, id);
    if (idx == -1) { setColor(12); cout << "Student not found." << '\n'; setColor(7); pause(); return; }
    const Student &s = list[idx];
    cout << "Found: " << s.studentID << " - " << s.schoolEmail << "\n";
    cout << "Are you sure you want to delete this record? (Y/N): "; string confirm; getline(cin, confirm);
    if (isCancelInput(confirm)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); return; }
    confirm = toLowerStr(trim(confirm));
    if (confirm == "y" || confirm == "yes") {
        list.erase(list.begin() + idx);
        saveToFile(list);
        loadingEffect(); setColor(10); cout << "Record deleted successfully." << '\n'; setColor(7); pause(); return;
    } else {
        setColor(14); cout << "Deletion aborted. Returning to menu." << '\n'; setColor(7); pause(); return;
    }
}

// -----------------------------
// Main Menu / Program Loop
// -----------------------------
void mainMenu() {
    while (true) {
        clearScreen(); printHeader();
        setColor(14); // Menu options
        cout << "1. Create Record" << '\n';
        cout << "2. View Record" << '\n';
        cout << "3. Update Record" << '\n';
        cout << "4. Delete Record" << '\n';
        cout << "5. Exit" << "\n\n";
        setColor(7);
        cout << "Select an option: "; string choice; getline(cin, choice);
        if (isCancelInput(choice)) { setColor(14); cout << "Operation cancelled. Returning to Main Menu." << '\n'; setColor(7); pause(); continue; }
        choice = trim(choice);
        if (choice == "1") createRecord(students);
        else if (choice == "2") viewRecords(students);
        else if (choice == "3") updateRecord(students);
        else if (choice == "4") deleteRecord(students);
        else if (choice == "5") {
            setColor(11); cout << "Exiting..." << '\n'; setColor(7); break;
        } else {
            setColor(12); cout << "Invalid option. Please try again." << '\n'; setColor(7); pause();
        }
    }
}

// -----------------------------
// Entry Point
// -----------------------------
int main() {
    // Load existing records
    loadFromFile(students);
    mainMenu();
    return 0;
}
