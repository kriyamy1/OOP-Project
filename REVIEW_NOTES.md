# Review and viva guide

## Changes from the uploaded code

- Student.h / Student.cpp: now use string IDs and validate YY-CODE. Continue to implement validated construction, private data, grade updates, pass/fail, virtual display/destruction and ID equality.
- Undergraduate.h / .cpp: private major, constructor initialization and validation, getter, extra display line.
- Postgraduate.h / .cpp: same pattern for thesisTopic.
- StudentManager.h / .cpp: addStudent accepts the detail string and forwards it to the derived constructor. Existing ownership, duplicate check and cleanup are preserved.
- main.cpp: requests the detail appropriate to the selected type. Existing menu and input-validation flow remain.
- README.md / TESTS.md: updated documentation; tests/ adds repeatable checks.

## Trace an undergraduate addition

1. main reads name, ID, grade, type and major.
2. StudentManager::addStudent calls new Undergraduate(...).
3. Student constructor runs first, validates name, ID and grade.
4. Undergraduate initializes major and validates it.
5. Manager compares the new record with existing ones using operator==; if insertion throws, it deletes the new object and rethrows.
6. The pointer is inserted in vector<Student*>. The manager owns it.
7. displayAll calls displayInfo() through the pointer; dynamic dispatch chooses Undergraduate::displayInfo().
8. On removal or manager destruction, delete invokes the derived destructor then the virtual base destructor. The vector itself destroys only its pointer elements, so the manager must delete the objects.

## Questions to practice

- Why is grade private? Why validate in setGrade rather than only in main?
- Why is public inheritance appropriate? Which class contains the shared attributes?
- What does the initializer list do? What happens if the derived constructor throws?
- What does override check? Why does displayInfo need to be virtual in Student?
- Why vector<Student*> rather than vector<Student>? Explain object slicing.
- How is composition achieved using owned pointers? What does erase do compared to delete?
- Why are StudentManager copy operations deleted? What would shallow copying risk?
- Why does *existing == *student compare IDs? What would existing == student compare instead?
- Why does catch(...) delete the candidate then use throw;? Why catch exceptions by const reference in main?
- Why store IDs as strings? Why compare the complete ID and keep leading zeros?
- What is the difference between a header declaration and a source definition? Why compile all five .cpp files?

## Scope and submission

Update slide 5 to id: string to reflect the new YY-CODE format. No persistent storage is implemented. The assignment requires genuine group contributions and warns that plagiarism/copied code results in zero marks. Review the proposed changes, ensure your group understands them, and confirm the permitted use of AI assistance with the lecturer. Do not overwrite team changes or misrepresent contribution history. Keep your existing presentation and commit history intact.
