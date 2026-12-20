#include "Postgraduate.h"
#include <iostream>
#include <stdexcept>
using namespace std;
Postgraduate::Postgraduate(string n, string i, double g, string topic) : Student(n, i, g) {
    if (topic.empty()) {
        throw invalid_argument("Thesis topic cannot be empty.");
    }
    thesisTopic = topic;
}
string Postgraduate::getThesisTopic() const {
    return thesisTopic;
}
void Postgraduate::displayInfo() const {
    cout << "Type: Postgraduate" << endl;
    Student::displayInfo();
    cout << "Thesis topic: " << thesisTopic << endl;
}
