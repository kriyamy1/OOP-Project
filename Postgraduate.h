#ifndef POSTGRADUATE_H
#define POSTGRADUATE_H

#include "Student.h"

class Postgraduate : public Student {
private:
    std::string thesisTopic;

public:
    Postgraduate(const std::string& n, const std::string& i, double g,
                  const std::string& thesisTopic);
    std::string getThesisTopic() const;
    void displayInfo() const override;
};

#endif
