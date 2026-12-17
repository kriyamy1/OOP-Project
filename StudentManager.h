#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include "Student.h"
#include <vector>

class StudentManager {
private:
    // The manager owns every student in this collection.
    std::vector<Student*> students;

public:
    StudentManager();
    ~StudentManager();

    // Prevent two managers from owning and deleting the same pointers.
    StudentManager(const StudentManager&) = delete;
    StudentManager& operator=(const StudentManager&) = delete;

    void addStudent(const std::string& name, const std::string& id, double grade, int type,
                    const std::string& detail);
    void displayAll() const;
    Student* searchById(const std::string& id) const;
    void updateGrade(const std::string& id, double grade);
    void removeStudent(const std::string& id);
};

#endif
