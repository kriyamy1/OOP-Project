#include "Student.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Student::Student(const string& n, const string& i, double g) : name(n), id(i), grade(0) {
    if (n.find_first_not_of("\t\r\n") == string::npos)
        throw invalid_argument("Name cannot be empty.");
    // YY-CODE: two year digits, a hyphen, then letters or digits.
    if (i.size() < 4 || i[2] != '-' ||
        i[0] < '0' || i[0] > '9' || i[1] < '0' || i[1] > '9' ||
        i.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz", 3) != string::npos)
        throw invalid_argument("Student ID must use YY-CODE (e.g. 24-0101).");
    setGrade(g);
}

// Virtual so deleting a Student pointer also destroys its derived object.
Student::~Student() {}

string Student::getName() const { return name; }
string Student::getId() const { return id; }
double Student::getGrade() const { return grade; }

void Student::setGrade(double g) {
    if (g < 0 || g > 100)
        throw invalid_argument("Grade must be between 0 and 100.");
    grade = g;
}

bool Student::isPassed() const { return grade >= 50; }

void Student::displayInfo() const {
    cout << "Name: " << name << '\n';
    cout << "ID: " << id << '\n';
    cout << "Grade: " << grade << '\n';
    cout << "Result: ";
    if (isPassed()) {
    cout << "Pass";
    } 
    else {
    cout << "Fail";
    }
    cout << endl;
    }

// Two student records are equal if they have the same ID.
bool Student::operator==(const Student& other) const {
    return id == other.id;
}
