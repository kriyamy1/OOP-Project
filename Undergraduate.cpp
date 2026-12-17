#include "Undergraduate.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Undergraduate::Undergraduate(const string& n, const string& i, double g,
                         const string& major)
    : Student(n, i, g), major(major) {
    if (major.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument("Major cannot be empty.");
}

string Undergraduate::getMajor() const {
    return major;
}

void Undergraduate::displayInfo() const {
    cout << "Type: Undergraduate\n";
    Student::displayInfo();
    cout << "Major: " << major << '\n';
}
