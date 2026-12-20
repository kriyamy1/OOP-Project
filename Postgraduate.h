#ifndef POSTGRADUATE_H
#define POSTGRADUATE_H
#include "Student.h"
#include <string>
using namespace std;
class Postgraduate : public Student {
private:
    string thesisTopic;
public:
    Postgraduate(string n, string i, double g, string topic);
    string getThesisTopic() const;
    void displayInfo() const;
};
#endif
