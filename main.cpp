// Student Management System using File Handling in C++
// Class-based version inspired by the structure shown in the reference video.
// This project includes Add, Display, Search, Update, Delete, and file storage.

#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdio>

using namespace std;

class student {
private:
    int id;
    string name;
    int age;
    string course;
    double gpa;

    const string FILE_NAME = "students.txt";

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                clearInput();
                return value;
            }
            cout << "Please enter a valid whole number.\n";
            clearInput();
        }
    }

    double readGPA() {
        double value;
        while (true) {
            cout << "Enter GPA (0.00 - 4.00): ";
            if (cin >> value && value >= 0.0 && value <= 4.0) {
                clearInput();
                return value;
            }
            cout << "GPA must be between 0.00 and 4.00.\n";
            clearInput();
        }
    }

    string readText(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        while (value.empty() || value.find('|') != string::npos) {
            cout << "Please enter a non-empty value without the | character: ";
            getline(cin, value);
        }
        return value;
    }

    bool idExists(int searchID) {
        ifstream file(FILE_NAME.c_str());
        int fileID, fileAge;
        double fileGPA;
        string fileName, fileCourse;

        while (file >> fileID) {
            file.ignore();
            getline(file, fileName, '|');
            file >> fileAge;
            file.ignore();
            getline(file, fileCourse, '|');
            file >> fileGPA;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (fileID == searchID) {
                return true;
            }
        }
        return false;
    }

    void writeRecord(ofstream& file, int studentID, const string& studentName,
                     int studentAge, const string& studentCourse, double studentGPA) {
        file << studentID << '|'
             << studentName << '|'
             << studentAge << '|'
             << studentCourse << '|'
             << studentGPA << '\n';
    }

public:
    void menu();
    void addStudent();
    void displayStudents();
    void searchStudent();
    void updateStudent();
    void deleteStudent();
};

void student::menu() {
    int choice;

    do {
        cout << "\n========================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << "  1. Add Student\n";
        cout << "  2. Display All Students\n";
        cout << "  3. Search Student\n";
        cout << "  4. Update Student\n";
        cout << "  5. Delete Student\n";
        cout << "  6. Exit\n";
        cout << "========================================\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                cout << "Thank you. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please choose from 1 to 6.\n";
        }
    } while (choice != 6);
}

void student::addStudent() {
    cout << "\n--- Add Student ---\n";

    id = readInt("Enter student ID: ");
    if (idExists(id)) {
        cout << "This ID already exists. Please use a unique ID.\n";
        return;
    }

    name = readText("Enter student name: ");
    age = readInt("Enter student age: ");
    course = readText("Enter course name: ");
    gpa = readGPA();

    ofstream file(FILE_NAME.c_str(), ios::app);
    if (!file) {
        cout << "Error: Could not open the data file.\n";
        return;
    }

    writeRecord(file, id, name, age, course, gpa);
    file.close();

    cout << "Student record added and saved successfully.\n";
}

void student::displayStudents() {
    cout << "\n--- All Student Records ---\n";

    ifstream file(FILE_NAME.c_str());
    if (!file) {
        cout << "No records found yet.\n";
        return;
    }

    cout << "---------------------------------------------------------------\n";
    cout << "ID\tName\t\tAge\tCourse\t\tGPA\n";
    cout << "---------------------------------------------------------------\n";

    bool found = false;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);

        if (p1 == string::npos || p2 == string::npos ||
            p3 == string::npos || p4 == string::npos) {
            continue;
        }

        string recordID = line.substr(0, p1);
        string recordName = line.substr(p1 + 1, p2 - p1 - 1);
        string recordAge = line.substr(p2 + 1, p3 - p2 - 1);
        string recordCourse = line.substr(p3 + 1, p4 - p3 - 1);
        string recordGPA = line.substr(p4 + 1);

        cout << recordID << "\t" << recordName << "\t\t"
             << recordAge << "\t" << recordCourse << "\t\t"
             << recordGPA << '\n';
        found = true;
    }

    if (!found) {
        cout << "No student records found.\n";
    }
    cout << "---------------------------------------------------------------\n";
    file.close();
}

void student::searchStudent() {
    cout << "\n--- Search Student ---\n";
    int searchID = readInt("Enter student ID to search: ");

    ifstream file(FILE_NAME.c_str());
    if (!file) {
        cout << "No records file exists yet.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        if (p1 == string::npos || p2 == string::npos ||
            p3 == string::npos || p4 == string::npos) continue;

        int recordID = stoi(line.substr(0, p1));
        if (recordID == searchID) {
            cout << "Student found:\n";
            cout << "ID: " << recordID << '\n';
            cout << "Name: " << line.substr(p1 + 1, p2 - p1 - 1) << '\n';
            cout << "Age: " << line.substr(p2 + 1, p3 - p2 - 1) << '\n';
            cout << "Course: " << line.substr(p3 + 1, p4 - p3 - 1) << '\n';
            cout << "GPA: " << line.substr(p4 + 1) << '\n';
            found = true;
            break;
        }
    }

    if (!found) cout << "Student not found.\n";
    file.close();
}

void student::updateStudent() {
    cout << "\n--- Update Student ---\n";
    int searchID = readInt("Enter student ID to update: ");

    ifstream inFile(FILE_NAME.c_str());
    if (!inFile) {
        cout << "No records file exists yet.\n";
        return;
    }

    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cout << "Error: Could not create temporary file.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);

        if (p1 == string::npos || p2 == string::npos ||
            p3 == string::npos || p4 == string::npos) {
            tempFile << line << '\n';
            continue;
        }

        int recordID = stoi(line.substr(0, p1));
        if (recordID == searchID) {
            found = true;
            cout << "Enter the new details:\n";
            string newName = readText("New student name: ");
            int newAge = readInt("New age: ");
            string newCourse = readText("New course: ");
            double newGPA = readGPA();
            writeRecord(tempFile, recordID, newName, newAge, newCourse, newGPA);
        } else {
            tempFile << line << '\n';
        }
    }

    inFile.close();
    tempFile.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found) cout << "Student record updated successfully.\n";
    else cout << "Student not found. No record was updated.\n";
}

void student::deleteStudent() {
    cout << "\n--- Delete Student ---\n";
    int searchID = readInt("Enter student ID to delete: ");

    ifstream inFile(FILE_NAME.c_str());
    if (!inFile) {
        cout << "No records file exists yet.\n";
        return;
    }

    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cout << "Error: Could not create temporary file.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        size_t separator = line.find('|');
        if (separator == string::npos) {
            tempFile << line << '\n';
            continue;
        }

        int recordID = stoi(line.substr(0, separator));
        if (recordID == searchID) {
            found = true; // Skip this record to delete it.
        } else {
            tempFile << line << '\n';
        }
    }

    inFile.close();
    tempFile.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found) cout << "Student record deleted successfully.\n";
    else cout << "Student not found. No record was deleted.\n";
}

int main() {
    student s;
    s.menu();
    return 0;
}
