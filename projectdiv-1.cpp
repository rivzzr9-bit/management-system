#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <climits>
#include <cstring>

using namespace std;

// ─────────────────────────────────────────────
//  ANSI colour helpers
// ─────────────────────────────────────────────
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"
#define WHITE   "\033[97m"
#define BG_BLUE "\033[44m"

// ─────────────────────────────────────────────
//  Student record
// ─────────────────────────────────────────────
struct Student {
    int    id;
    char   name[50];
    char   branch[30];
    int    year;
    float  cgpa;
    char   phone[15];
    char   email[50];
};

const string FILE_NAME = "students.dat";

// ─────────────────────────────────────────────
//  Utility helpers
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n" << YELLOW << "  Press Enter to continue..." << RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(char c = '-', int w = 70) {
    cout << string(w, c) << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "\n" << BOLD << CYAN;
    printLine('=');
    int pad = (70 - (int)title.size()) / 2;
    cout << string(pad, ' ') << title << "\n";
    printLine('=');
    cout << RESET;
}

bool idExists(int id) {
    ifstream f(FILE_NAME, ios::binary);
    if (!f) return false;
    Student s;
    while (f.read(reinterpret_cast<char*>(&s), sizeof(s)))
        if (s.id == id) return true;
    return false;
}

int getNextId() {
    ifstream f(FILE_NAME, ios::binary);
    if (!f) return 1001;
    Student s;
    int maxId = 1000;
    while (f.read(reinterpret_cast<char*>(&s), sizeof(s)))
        maxId = max(maxId, s.id);
    return maxId + 1;
}

// ─────────────────────────────────────────────
//  Display one row in a table
// ─────────────────────────────────────────────
void printTableHeader() {
    cout << BOLD << CYAN;
    cout << left
         << setw(6)  << "ID"
         << setw(20) << "Name"
         << setw(12) << "Branch"
         << setw(6)  << "Year"
         << setw(7)  << "CGPA"
         << setw(14) << "Phone"
         << "Email\n";
    printLine();
    cout << RESET;
}

void printStudentRow(const Student& s) {
    cout << left
         << GREEN  << setw(6)  << s.id     << RESET
         << WHITE  << setw(20) << s.name   << RESET
         << YELLOW << setw(12) << s.branch << RESET
         << setw(6)  << s.year
         << MAGENTA << setw(7)  << fixed << setprecision(2) << s.cgpa << RESET
         << setw(14) << s.phone
         << s.email << "\n";
}

// ─────────────────────────────────────────────
//  Input helpers
// ─────────────────────────────────────────────
int getInt(const string& prompt, int lo = INT_MIN, int hi = INT_MAX) {
    int v;
    while (true) {
        cout << CYAN << "  " << prompt << RESET;
        if (cin >> v && v >= lo && v <= hi) { cin.ignore(); return v; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "  Invalid input. Try again.\n" << RESET;
    }
}

float getFloat(const string& prompt, float lo = 0, float hi = 10) {
    float v;
    while (true) {
        cout << CYAN << "  " << prompt << RESET;
        if (cin >> v && v >= lo && v <= hi) { cin.ignore(); return v; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "  Invalid input. Try again.\n" << RESET;
    }
}

string getString(const string& prompt) {
    cout << CYAN << "  " << prompt << RESET;
    string s;
    getline(cin, s);
    return s;
}

// ─────────────────────────────────────────────
//  Core operations
// ─────────────────────────────────────────────
void addStudent() {
    printHeader("  ADD NEW STUDENT");
    Student s;
    s.id = getNextId();
    cout << GREEN << "  Auto-assigned ID: " << s.id << "\n\n" << RESET;

    string tmp;
    tmp = getString("Full Name          : "); strncpy(s.name,   tmp.c_str(), 49);
    tmp = getString("Branch             : "); strncpy(s.branch, tmp.c_str(), 29);
    s.year = getInt("Year (1-4)         : ", 1, 4);
    s.cgpa = getFloat("CGPA (0.0 - 10.0)  : ", 0.0f, 10.0f);
    tmp = getString("Phone              : "); strncpy(s.phone,  tmp.c_str(), 14);
    tmp = getString("Email              : "); strncpy(s.email,  tmp.c_str(), 49);

    ofstream f(FILE_NAME, ios::binary | ios::app);
    if (!f) { cout << RED << "  File error!\n" << RESET; pauseScreen(); return; }
    f.write(reinterpret_cast<char*>(&s), sizeof(s));
    f.close();
    cout << "\n" << GREEN << "  ✓ Student added successfully! (ID: " << s.id << ")\n" << RESET;
    pauseScreen();
}

void displayAll() {
    printHeader("  ALL STUDENT RECORDS");
    ifstream f(FILE_NAME, ios::binary);
    if (!f) { cout << RED << "  No records found.\n" << RESET; pauseScreen(); return; }

    Student s;
    int count = 0;
    printTableHeader();
    while (f.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        printStudentRow(s);
        ++count;
    }
    printLine();
    cout << YELLOW << "  Total records: " << count << "\n" << RESET;
    pauseScreen();
}

void searchStudent() {
    printHeader("  SEARCH STUDENT");
    cout << CYAN << "  Search by:\n"
         << "  [1] Student ID\n"
         << "  [2] Name\n" << RESET;
    int ch = getInt("  Choice: ", 1, 2);

    ifstream f(FILE_NAME, ios::binary);
    if (!f) { cout << RED << "  No records found.\n" << RESET; pauseScreen(); return; }

    Student s;
    bool found = false;
    printTableHeader();

    if (ch == 1) {
        int id = getInt("Enter ID: ", 1);
        while (f.read(reinterpret_cast<char*>(&s), sizeof(s)))
            if (s.id == id) { printStudentRow(s); found = true; }
    } else {
        string name = getString("Enter Name (partial OK): ");
        transform(name.begin(), name.end(), name.begin(), ::tolower);
        while (f.read(reinterpret_cast<char*>(&s), sizeof(s))) {
            string n(s.name);
            transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(name) != string::npos) { printStudentRow(s); found = true; }
        }
    }
    if (!found) cout << RED << "  No matching record found.\n" << RESET;
    pauseScreen();
}

void updateStudent() {
    printHeader("  UPDATE STUDENT RECORD");
    int id = getInt("Enter Student ID to update: ", 1);

    ifstream f(FILE_NAME, ios::binary);
    if (!f) { cout << RED << "  File not found.\n" << RESET; pauseScreen(); return; }

    vector<Student> all;
    Student s;
    bool found = false;

    while (f.read(reinterpret_cast<char*>(&s), sizeof(s))) all.push_back(s);
    f.close();

    for (auto& st : all) {
        if (st.id == id) {
            found = true;
            cout << "\n" << GREEN << "  Current record:\n" << RESET;
            printTableHeader();
            printStudentRow(st);
            cout << "\n" << YELLOW << "  Enter new values (leave blank = keep current):\n\n" << RESET;

            auto prompt = [&](const string& label, char* field, int sz) {
                string tmp = getString(label);
                if (!tmp.empty()) strncpy(field, tmp.c_str(), sz);
            };

            prompt("Name   : ", st.name,   49);
            prompt("Branch : ", st.branch, 29);

            cout << CYAN << "  Year (0 = keep " << st.year << ") : " << RESET;
            int y; cin >> y; cin.ignore();
            if (y >= 1 && y <= 4) st.year = y;

            cout << CYAN << "  CGPA (-1 = keep " << st.cgpa << ") : " << RESET;
            float g; cin >> g; cin.ignore();
            if (g >= 0 && g <= 10) st.cgpa = g;

            prompt("Phone  : ", st.phone,  14);
            prompt("Email  : ", st.email,  49);
        }
    }

    if (!found) { cout << RED << "  ID not found.\n" << RESET; pauseScreen(); return; }

    ofstream of(FILE_NAME, ios::binary | ios::trunc);
    for (auto& st : all) of.write(reinterpret_cast<char*>(&st), sizeof(st));
    of.close();
    cout << "\n" << GREEN << "  ✓ Record updated successfully.\n" << RESET;
    pauseScreen();
}

void deleteStudent() {
    printHeader("  DELETE STUDENT RECORD");
    int id = getInt("Enter Student ID to delete: ", 1);

    ifstream f(FILE_NAME, ios::binary);
    if (!f) { cout << RED << "  File not found.\n" << RESET; pauseScreen(); return; }

    vector<Student> all;
    Student s;
    bool found = false;

    while (f.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        if (s.id == id) { found = true; continue; }
        all.push_back(s);
    }
    f.close();

    if (!found) { cout << RED << "  ID not found.\n" << RESET; pauseScreen(); return; }

    cout << RED << "\n  ⚠  Confirm delete ID " << id << "? (y/n): " << RESET;
    char c; cin >> c; cin.ignore();
    if (c != 'y' && c != 'Y') { cout << YELLOW << "  Cancelled.\n" << RESET; pauseScreen(); return; }

    ofstream of(FILE_NAME, ios::binary | ios::trunc);
    for (auto& st : all) of.write(reinterpret_cast<char*>(&st), sizeof(st));
    of.close();
    cout << "\n" << GREEN << "  ✓ Record deleted.\n" << RESET;
    pauseScreen();
}

void showStats() {
    printHeader("  STATISTICS");
    ifstream f(FILE_NAME, ios::binary);
    if (!f) { cout << RED << "  No records found.\n" << RESET; pauseScreen(); return; }

    Student s;
    int count = 0;
    float total = 0, maxG = 0, minG = 10;
    string topName, lowName;
    int byYear[5] = {};

    while (f.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        ++count;
        total += s.cgpa;
        if (s.cgpa > maxG) { maxG = s.cgpa; topName = s.name; }
        if (s.cgpa < minG) { minG = s.cgpa; lowName = s.name; }
        if (s.year >= 1 && s.year <= 4) byYear[s.year]++;
    }

    if (count == 0) { cout << RED << "  No records.\n" << RESET; pauseScreen(); return; }

    cout << "\n  " << BOLD << WHITE << "Total Students  : " << RESET << GREEN << count << "\n\n" << RESET;
    cout << "  " << BOLD << WHITE << "Average CGPA    : " << RESET << fixed << setprecision(2) << total/count << "\n";
    cout << "  " << BOLD << WHITE << "Highest CGPA    : " << RESET << GREEN  << maxG << " (" << topName << ")\n" << RESET;
    cout << "  " << BOLD << WHITE << "Lowest  CGPA    : " << RESET << RED    << minG << " (" << lowName << ")\n\n" << RESET;
    cout << YELLOW << "  Year-wise Strength:\n" << RESET;
    for (int i = 1; i <= 4; i++)
        cout << "    Year " << i << "  :  " << string(byYear[i], '#') << "  (" << byYear[i] << ")\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────────
void showMenu() {
    clearScreen();
    cout << "\n" << BOLD << CYAN;
    printLine('=');
    cout << "       STUDENT MANAGEMENT SYSTEM  ─  SKCET\n";
    printLine('=');
    cout << RESET;
    cout << "\n"
         << GREEN   << "  [1]" << WHITE  << "  Add New Student\n"
         << GREEN   << "  [2]" << WHITE  << "  Display All Students\n"
         << GREEN   << "  [3]" << WHITE  << "  Search Student\n"
         << GREEN   << "  [4]" << WHITE  << "  Update Student Record\n"
         << GREEN   << "  [5]" << WHITE  << "  Delete Student Record\n"
         << GREEN   << "  [6]" << WHITE  << "  Statistics\n"
         << RED     << "  [0]" << WHITE  << "  Exit\n"
         << RESET << "\n";
    printLine();
}

int main() {
    int choice;
    do {
        showMenu();
        choice = getInt("  Enter choice: ", 0, 6);
        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: showStats();     break;
            case 0:
                clearScreen();
                cout << "\n" << GREEN << BOLD
                     << "  Goodbye! Data saved to students.dat\n\n" << RESET;
                break;
            default: break;
        }
    } while (choice != 0);
    return 0;
}