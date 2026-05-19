#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
using namespace std;

// ============================================================
//  Student Management System - Complete Version
// ============================================================

class Student {
public:
    int  id;
    char name[50];
    int  age;
    char course[50];
    char grade[5];   // e.g. A, B+, C

    void input() {
        cout << "  Enter ID     : ";
        cin  >> id;
        cin.ignore();
        cout << "  Enter Name   : ";
        cin.getline(name, 50);
        cout << "  Enter Age    : ";
        cin  >> age;
        cin.ignore();
        cout << "  Enter Course : ";
        cin.getline(course, 50);
        cout << "  Enter Grade  : ";
        cin.getline(grade, 5);
    }

    void display() const {
        cout << "  +----------------------------------+\n";
        cout << "  | ID     : " << left << setw(24) << id     << "|\n";
        cout << "  | Name   : " << left << setw(24) << name   << "|\n";
        cout << "  | Age    : " << left << setw(24) << age    << "|\n";
        cout << "  | Course : " << left << setw(24) << course << "|\n";
        cout << "  | Grade  : " << left << setw(24) << grade  << "|\n";
        cout << "  +----------------------------------+\n";
    }
};

// ── helpers ──────────────────────────────────────────────────
void printHeader() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║     STUDENT  MANAGEMENT  SYSTEM      ║\n";
    cout << "  ╚══════════════════════════════════════╝\n";
}

void printMenu() {
    cout << "\n";
    cout << "  [1]  Add Student\n";
    cout << "  [2]  Display All Students\n";
    cout << "  [3]  Search Student by ID\n";
    cout << "  [4]  Update Student\n";
    cout << "  [5]  Delete Student\n";
    cout << "  [6]  Exit\n";
    cout << "\n  Enter your choice: ";
}

// ── Add ──────────────────────────────────────────────────────
void addStudent() {
    Student s;
    cout << "\n  ── Add New Student ──\n";
    s.input();

    ofstream file("students.dat", ios::binary | ios::app);
    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\n  ✔  Student added successfully!\n";
}

// ── Display All ───────────────────────────────────────────────
void displayAll() {
    Student s;
    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\n  No records found.\n";
        return;
    }

    cout << "\n  ── All Students ──\n";
    int count = 0;
    while (file.read((char*)&s, sizeof(s))) {
        s.display();
        count++;
    }
    file.close();

    if (count == 0)
        cout << "  No student records found.\n";
    else
        cout << "  Total students: " << count << "\n";
}

// ── Search ────────────────────────────────────────────────────
void searchStudent() {
    int id;
    bool found = false;
    Student s;

    cout << "\n  Enter ID to search: ";
    cin  >> id;

    ifstream file("students.dat", ios::binary);
    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == id) {
            cout << "\n  ── Student Found ──\n";
            s.display();
            found = true;
            break;
        }
    }
    file.close();

    if (!found)
        cout << "\n  ✘  Student with ID " << id << " not found.\n";
}

// ── Update ────────────────────────────────────────────────────
void updateStudent() {
    int id;
    bool found = false;
    Student s;

    cout << "\n  Enter ID to update: ";
    cin  >> id;

    fstream file("students.dat", ios::binary | ios::in | ios::out);
    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == id) {
            cout << "\n  Enter new details:\n";
            s.input();
            file.seekp(-(streamoff)sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));
            cout << "\n  ✔  Record updated successfully!\n";
            found = true;
            break;
        }
    }
    file.close();

    if (!found)
        cout << "\n  ✘  Student with ID " << id << " not found.\n";
}

// ── Delete ────────────────────────────────────────────────────
void deleteStudent() {
    int id;
    bool found = false;
    Student s;

    cout << "\n  Enter ID to delete: ";
    cin  >> id;

    ifstream infile ("students.dat", ios::binary);
    ofstream outfile("temp.dat",     ios::binary);

    while (infile.read((char*)&s, sizeof(s))) {
        if (s.id != id)
            outfile.write((char*)&s, sizeof(s));
        else
            found = true;
    }

    infile.close();
    outfile.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        cout << "\n  ✔  Record deleted successfully!\n";
    else
        cout << "\n  ✘  Student with ID " << id << " not found.\n";
}

// ── Main ──────────────────────────────────────────────────────
int main() {
    int choice;

    printHeader();

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "\n  Invalid choice. Please enter 1-6.\n";
        }

    } while (choice != 6);

    return 0;
}