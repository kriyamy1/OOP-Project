#include "StudentManager.h"
#include "Undergraduate.h"
#include "Postgraduate.h"
#include <cassert>
#include <stdexcept>
int main() {
    Undergraduate a("A", "24-0101", 50, "CS");
    Postgraduate b("B", "24-0101", 0, "AI");
    assert(a == b && a.getMajor() == "CS" && b.getThesisTopic() == "AI");
    Undergraduate differentYear("C", "25-0101", 60, "Math");
    assert(!(a == differentYear));
    assert(a.getId() == "24-0101");
    assert(a.isPassed() && !b.isPassed());
    StudentManager m;
    m.addStudent("A", "24-0101", 50, 1, "CS");
    try { m.addStudent("B", "24-0101", 70, 2, "AI"); assert(false); }
    catch (const std::invalid_argument&) {}
    try { m.addStudent("C", "25-0102", 60, 2, " "); assert(false); }
    catch (const std::invalid_argument&) {}
    assert(m.searchById("25-0102") == nullptr);
    assert(m.searchById("24-0101")->getGrade() == 50);
    m.addStudent("C", "25-0101", 80, 1, "Math");
    m.removeStudent("24-0101");
    assert(m.searchById("25-0101")->getGrade() == 80);
    assert(m.searchById("24-0101") == nullptr);
    m.addStudent("B", "24-0101", 70, 2, "AI");
    assert(m.searchById("24-0101")->isPassed());
}
