# Verification — string student IDs

Compiled with GCC, C++11, `-Wall -Wextra -Wpedantic -Werror` in Linux. No warnings or errors.

`tests/test_console.py` passed all eight scenario groups: full workflow with distinct year prefixes; duplicate IDs and rejected grade updates; blank major/thesis; invalid menu/type/name/ID/grade and missing records; grade boundaries; six malformed ID formats; alphanumeric codes, variable length and leading zeros; end-of-input.

`tests/test_classes.cpp` also passed with AddressSanitizer and UndefinedBehaviorSanitizer and leak detection enabled. It checks ID equality across student types, distinct years, leading zeros, derived getters, duplicate rejection, removal and ID reuse.

Run the console regression test after compiling: `python tests/test_console.py ./student_manager.exe` (Windows) or `python3 tests/test_console.py ./student_manager` (Linux).

Windows execution of this revised version and GitHub integration have not been verified. The previous code and presentation are unchanged outside this folder.
