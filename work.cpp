#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;

struct Student {
    int roll;
    string name;
    float marks;
};

vector<Student> students;

const string FILE_NAME = "students.txt";

// Save records
void saveData() {
    ofstream file(FILE_NAME);

    for (const Student &s : students) {
        file << s.roll << '\n'
             << s.name << '\n'
             << s.marks << '\n';
    }

    file.close();
}

// Load records
void loadData() {
    ifstream file(FILE_NAME);
    Student s;

    while (file >> s.roll) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(file, s.name))
            break;

        if (!(file >> s.marks))
            break;

        file.ignore(numeric_limits<streamsize>::max(), '\n');
        students.push_back(s);
    }

    file.close();
}

// Find student
int findStudent(int roll) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].roll == roll)
            return i;
    }
    return -1;
}

// Add student
void addStudent() {
    Student s;

    cout << "\nEnter Roll Number: ";
    if (!(cin >> s.roll) || s.roll <= 0) {
        cout << "Invalid roll number!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (findStudent(s.roll) != -1) {
        cout << "Roll number already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, s.name);

    if (s.name.empty()) {
        cout << "Name cannot be empty!\n";
        return;
    }

    cout << "Enter Marks (0-100): ";
    if (!(cin >> s.marks) || s.marks < 0 || s.marks > 100) {
        cout << "Invalid marks!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    students.push_back(s);
    saveData();

    cout << "\nStudent Added Successfully!\n";
}

// Display students
void displayStudents() {
    if (students.empty()) {
        cout << "\nNo Records Found!\n";
        return;
    }

    cout << "\n";
    cout << left << setw(12) << "Roll"
         << setw(25) << "Name"
         << setw(10) << "Marks" << '\n';

    cout << string(47, '-') << '\n';

    for (const Student &s : students) {
        cout << left << setw(12) << s.roll
             << setw(25) << s.name
             << fixed << setprecision(2)
             << s.marks << '\n';
    }
}

// Search student
void searchStudent() {
    int roll;

    cout << "\nEnter Roll Number: ";
    if (!(cin >> roll)) {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student Not Found!\n";
        return;
    }

    Student s = students[index];

    cout << "\nStudent Found!\n";
    cout << "Roll: " << s.roll << '\n';
    cout << "Name: " << s.name << '\n';
    cout << "Marks: " << s.marks << '\n';
}

// Update student
void updateStudent() {
    int roll;

    cout << "\nEnter Roll Number: ";
    if (!(cin >> roll)) {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student Not Found!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Name: ";
    string name;
    getline(cin, name);

    if (name.empty()) {
        cout << "Name cannot be empty!\n";
        return;
    }

    cout << "Enter New Marks: ";
    float marks;

    if (!(cin >> marks) || marks < 0 || marks > 100) {
        cout << "Invalid marks!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    students[index].name = name;
    students[index].marks = marks;

    saveData();
    cout << "Record Updated Successfully!\n";
}

// Delete student
void deleteStudent() {
    int roll;

    cout << "\nEnter Roll Number: ";
    if (!(cin >> roll)) {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student Not Found!\n";
        return;
    }

    students.erase(students.begin() + index);
    saveData();

    cout << "Student Deleted Successfully!\n";
}

// Calculate average
void calculateAverage() {
    if (students.empty()) {
        cout << "No Records Available!\n";
        return;
    }

    float total = 0;

    for (const Student &s : students)
        total += s.marks;

    cout << "\nClass Average: "
         << fixed << setprecision(2)
         << total / students.size() << '\n';
}

// Topper
void showTopper() {
    if (students.empty()) {
        cout << "No Records Available!\n";
        return;
    }

    Student topper = students[0];

    for (const Student &s : students) {
        if (s.marks > topper.marks)
            topper = s;
    }

    cout << "\nTOPPER DETAILS\n";
    cout << "Name: " << topper.name << '\n';
    cout << "Roll: " << topper.roll << '\n';
    cout << "Marks: " << topper.marks << '\n';
}

// Main menu
int main() {
    loadData();

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "      STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Class Average\n";
        cout << "7. Show Topper\n";
        cout << "8. Exit\n";
        cout << "====================================\n";

        cout << "Enter Choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid number!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: calculateAverage(); break;
            case 7: showTopper(); break;
            case 8:
                cout << "\nThank You! Program Closed.\n";
                break;
            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}