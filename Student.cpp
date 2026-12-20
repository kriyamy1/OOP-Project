#include "Student.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Student::Student(const string& n, const string& i, double g) : name(n), id(i) {
    if (!hasValidName()) {
        throw invalid_argument("Name cannot be empty.");
    }

    if (!hasValidId()) {
        throw invalid_argument("Student ID must use YY-CODE (e.g. 24-0101).");
    }

    // Use the same check when adding a student and updating a grade.
    setGrade(g);
}

Student::~Student() {}

bool Student::hasValidName() const {
    for (size_t i = 0; i < name.length(); i++) {
        char c = name[i];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            return true;
        }
    }
    return false;
}

bool Student::hasValidId() const {
    // The shortest valid ID has four characters, for example 24-A.
    if (id.length() < 4 || id[2] != '-') {
        return false;
    }

    for (int i = 0; i < 2; i++) {
        if (id[i] < '0' || id[i] > '9') {
            return false;
        }
    }

    // Only letters and digits are allowed after the dash.
    for (size_t i = 3; i < id.length(); i++) {
        char c = id[i];
        bool digit = c >= '0' && c <= '9';
        bool upper = c >= 'A' && c <= 'Z';
        bool lower = c >= 'a' && c <= 'z';

        if (!digit && !upper && !lower) {
            return false;
        }
    }
    return true;
}

string Student::getName() const {
    return name;
}

string Student::getId() const {
    return id;
}

double Student::getGrade() const {
    return grade;
}

void Student::setGrade(double g) {
    if (g >= 0 && g <= 100) {
        grade = g;
    } else {
        throw invalid_argument("Grade must be between 0 and 100.");
    }
}

bool Student::isPassed() const {
    return grade >= 50;
}

void Student::displayInfo() const {
    cout << "Name: " << name << endl;
    cout << "ID: " << id << endl;
    cout << "Grade: " << grade << endl;

    if (isPassed()) {
        cout << "Result: Pass" << endl;
    } else {
        cout << "Result: Fail" << endl;
    }
}

bool Student::operator==(const Student& other) const {
    return id == other.id;
}
