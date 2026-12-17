#include "StudentManager.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;

// Read a whole line, including spaces in student names.
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line))
        throw runtime_error("Input ended.");
    return line;
}

// Reject non-numeric input and extra characters (for example, 12abc).
int readInt(const string& prompt) {
    istringstream input(readLine(prompt));
    int value;
    char extra;
    if (!(input >> value) || (input >> extra))
        throw invalid_argument("Please enter a valid whole number.");
    return value;
}

double readDouble(const string& prompt) {
    istringstream input(readLine(prompt));
    double value;
    char extra;
    if (!(input >> value) || (input >> extra))
        throw invalid_argument("Please enter a valid number.");
    return value;
}

void showMenu() {
    cout << "\n=== STUDENT MANAGEMENT SYSTEM ===\n"
         << "1. Add student\n"
         << "2. Display all students\n"
         << "3. Search by ID\n"
         << "4. Update grade\n"
         << "5. Remove student\n"
         << "6. Exit\n";
}

int main() {
    StudentManager manager;

    while (true) {
        showMenu();
        try {
            int choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: {
                    string name = readLine("Enter student name: ");
                    string id = readLine("Enter student ID (YY-CODE): ");
                    double grade = readDouble("Enter grade: ");
                    int type = readInt("Type (1 = Undergraduate, 2 = Postgraduate): ");
                    string detail;
                    if (type == 1)
                        detail = readLine("Enter major: ");
                    else if (type == 2)
                        detail = readLine("Enter thesis topic: ");
                    else
                        throw invalid_argument("Student type must be 1 or 2.");

                    manager.addStudent(name, id, grade, type, detail);
                    cout << "Student added successfully.\n";
                    break;
                }
                case 2:
                    manager.displayAll();
                    break;
                case 3: {
                    string id = readLine("Enter student ID (YY-CODE): ");
                    Student* student = manager.searchById(id);
                    if (student == nullptr)
                        throw invalid_argument("Student not found.");
                    student->displayInfo();
                    break;
                }
                case 4: {
                    string id = readLine("Enter student ID (YY-CODE): ");
                    double grade = readDouble("Enter new grade: ");
                    manager.updateGrade(id, grade);
                    cout << "Grade updated successfully.\n";
                    break;
                }
                case 5: {
                    string id = readLine("Enter student ID (YY-CODE): ");
                    manager.removeStudent(id);
                    cout << "Student removed successfully.\n";
                    break;
                }
                case 6:
                    cout << "Goodbye!\n";
                    return 0;
                default:
                    throw invalid_argument("Choose a number from 1 to 6.");
            }
        } catch (const exception& e) {
            if (!cin) {
                cout << "\nInput ended. Goodbye!\n";
                return 0;
            }
            cout << "Error: " << e.what() << '\n';
        }
    }
}
