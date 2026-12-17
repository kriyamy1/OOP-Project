#include "StudentManager.h"
#include "Undergraduate.h"
#include "Postgraduate.h"
#include <iostream>
#include <stdexcept>
using namespace std;

StudentManager::StudentManager() {}

StudentManager::~StudentManager() {
    for (Student* student : students)
        delete student;
}

void StudentManager::addStudent(const string& name, const string& id, double grade, int type,
                                const string& detail) {
    Student* student;
    if (type == 1)
        student = new Undergraduate(name, id, grade, detail);
    else if (type == 2)
        student = new Postgraduate(name, id, grade, detail);
    else
        throw invalid_argument("Student type must be 1 or 2.");

    // Compare IDs using the overloaded == operator.
    // If adding fails, delete the new object before passing on the exception.
    try {
        for (Student* existing : students) {
            if (*existing == *student)
                throw invalid_argument("A student with this ID already exists.");
        }
        students.push_back(student);
    } catch (...) {
        delete student;
        throw;
    }
}

void StudentManager::displayAll() const {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }
    for (Student* student : students) {
        student->displayInfo(); // Virtual call: selects the correct student type.
        cout << "------------------------\n";
    }
}

Student* StudentManager::searchById(const string& id) const {
    for (Student* student : students) {
        if (student->getId() == id)
            return student;
    }
    return nullptr;
}

void StudentManager::updateGrade(const string& id, double grade) {
    Student* student = searchById(id);
    if (student == nullptr)
        throw invalid_argument("Student not found.");
    student->setGrade(grade);
}

void StudentManager::removeStudent(const string& id) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i]->getId() == id) {
            delete students[i];
            students.erase(students.begin() + i);
            return;
        }
    }
    throw invalid_argument("Student not found.");
}
