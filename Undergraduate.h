#ifndef UNDERGRADUATE_H
#define UNDERGRADUATE_H

#include "Student.h"

class Undergraduate : public Student {
private:
    std::string major;

public:
    Undergraduate(const std::string& n, const std::string& i, double g,
                  const std::string& major);
    std::string getMajor() const;
    void displayInfo() const override;
};

#endif
