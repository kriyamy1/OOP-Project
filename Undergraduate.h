#ifndef UNDERGRADUATE_H
#define UNDERGRADUATE_H
#include "Student.h"
#include <string>
using namespace std;
class Undergraduate : public Student {
private:
    string major;
public:
    Undergraduate(string n, string i, double g, string m);
    string getMajor() const;
    void displayInfo() const;
};
#endif
