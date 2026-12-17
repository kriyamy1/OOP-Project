#include "Postgraduate.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Postgraduate::Postgraduate(const string& n, const string& i, double g,
                         const string& thesisTopic)
    : Student(n, i, g), thesisTopic(thesisTopic) {
    if (thesisTopic.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument("Thesis topic cannot be empty.");
}

string Postgraduate::getThesisTopic() const {
    return thesisTopic;
}

void Postgraduate::displayInfo() const {
    cout << "Type: Postgraduate\n";
    Student::displayInfo();
    cout << "Thesis topic: " << thesisTopic << '\n';
}
