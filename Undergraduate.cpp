#include "Undergraduate.h"
#include <iostream>
#include <stdexcept>
using namespace std;
Undergraduate::Undergraduate(string n, string i, double g, string m) : Student(n, i, g) {
    if (m.empty()) {
        throw invalid_argument("Major cannot be empty.");
    }
    major = m;
}
string Undergraduate::getMajor() const {
    return major;
}
void Undergraduate::displayInfo() const {
    cout << "Type: Undergraduate" << endl;
    Student::displayInfo();
    cout << "Major: " << major << endl;
}
