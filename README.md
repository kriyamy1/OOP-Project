# Student Management System

A console-based C++11 project based on the revised six-slide presentation.

## Run the program

Install a C++ compiler (GCC/MinGW or another compatible compiler). Open a terminal in this folder and run:

```sh
g++ -std=c++11 -Wall -Wextra Student.cpp Undergraduate.cpp Postgraduate.cpp StudentManager.cpp main.cpp -o student_manager
```

On Windows, run `./student_manager.exe` (PowerShell: `.\student_manager.exe`). On Linux/macOS, run `./student_manager`. In an IDE, add all five `.cpp` files to the same project; do not compile `main.cpp` alone.

## Features

Add undergraduate or postgraduate students, display all records, search by ID, update a grade, remove a student, and exit. Undergraduates also store a major; postgraduates store a thesis topic, matching slide 5 of the revised proposal. Each record displays its student type, specialized detail and pass/fail status. Grades are 0–100 and passing is 50 or above (slide 3). IDs are unique strings in YY-CODE format: two year digits, a hyphen, and one or more ASCII letters/digits. Case and leading zeros are preserved; the year is not restricted to 24 or 25. Update slide 5 from id: int to id: string. Names, majors and thesis topics cannot be blank. Records are held in memory only and are cleared when the program exits. These are project rules, not a statement of university grading policy.

## OOP requirements

| Concept | Where to look |
|---|---|
| Classes and objects | Student, Undergraduate, Postgraduate, StudentManager; manager object in main.cpp |
| Encapsulation | Private name, id, grade in Student.h; private major and thesisTopic in derived headers; getters and setGrade |
| Constructors | Student constructor and derived constructors with initializer lists |
| Destructors | Student virtual destructor and StudentManager destructor, which deletes owned objects |
| Inheritance | `class Undergraduate : public Student` and Postgraduate |
| Polymorphism | Virtual `displayInfo()` and derived overrides; called through Student pointers |
| Composition | StudentManager owns its dynamically allocated student objects and destroys them |
| Operator overloading | Student::operator== compares IDs; used when detecting duplicates |
| Pointers | vector<Student*>; new, delete, -> and nullptr |
| Exception handling | throw invalid_argument, try and catch; invalid grades, IDs, duplicate IDs and menu input |
| Modular design | Separate .h and .cpp files |

The manager's copy operations are deleted to prevent accidental shared ownership and double deletion. Search returns a non-owning pointer; the manager remains responsible for deleting the object. The add operation cleans up the new object if insertion fails.

## Four-person work plan (suggested)

1. Student base class: constructor, getters, grade validation, operator overloading.
2. Derived classes: Undergraduate, Postgraduate, inheritance and polymorphism.
3. StudentManager: vector, ownership, searching, updating and deletion.
4. Main: menu, input validation, integration and testing.

Review and adapt the code together. Each member must make genuine contributions and commits. The assignment warns against copied code; confirm the lecturer's policy on AI assistance before submitting. No GitHub commits or submission have been made for you.

## Demo sequence

Add Ahmed Ali (24-0101, 85, undergraduate, Computer Science), add Maryam (25-0101, 45, postgraduate, Machine Learning), display all, search for ID 24-0101, update ID 25-0101 to grade 50, search for ID 25-0101, try updating it to grade 110, remove ID 24-0101, display all and exit.

`TESTS.md` contains the checks performed on this version. `tests/test_console.py` is an optional Python 3 verification script, not part of the C++ application. Run it after compiling: `python tests/test_console.py ./student_manager.exe` (Windows) or `python3 tests/test_console.py ./student_manager` (Linux).

## Review changes

The supplied base Student class and ownership logic are preserved. The two derived classes now have the missing attributes, constructor validation, getters and extended display functions. The manager and menu pass the additional detail to the appropriate derived constructor. The six menu options and pass threshold are unchanged. Review this proposed patch with your team and follow your lecturer's rules on AI-assisted work before any submission.

## ID format update
All nine C++ files were updated consistently to use string IDs while preserving the existing six menu options and derived-class fields.
