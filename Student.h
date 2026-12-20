#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
private:
    std::string name;
    std::string id;
    double grade;

    bool hasValidName() const;
    bool hasValidId() const;

public:
    Student(const std::string& n, const std::string& i, double g);
    virtual ~Student();

    std::string getName() const;
    std::string getId() const;
    double getGrade() const;
    void setGrade(double g);

    bool isPassed() const;
    virtual void displayInfo() const;
    bool operator==(const Student& other) const;
};

#endif
