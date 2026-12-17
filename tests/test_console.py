"""Optional regression tests for the compiled C++ application."""
from pathlib import Path
import subprocess
import sys

exe = str(Path(sys.argv[1]).resolve())

def run(*lines):
    result = subprocess.run([exe], input='\n'.join(map(str, lines)) + '\n',
                            text=True, capture_output=True, timeout=5)
    assert result.returncode == 0, (result.returncode, result.stderr)
    assert not result.stderr, result.stderr
    return result.stdout

def check(label, output, *expected):
    for text in expected:
        assert text in output, (label, text, output)
    print('PASS:', label)

out = run(2, 1, 'Ahmed Ali', '24-0101', 85, 1, 'Computer Science',
          1, 'Maryam', '25-0101', 45, 2, 'Machine Learning', 2, 3, '24-0101',
          4, '25-0101', 50, 3, '25-0101', 5, '24-0101', 3, '24-0101', 2, 6)
check('Full workflow and distinct year prefixes', out, 'No students found.',
      'Type: Undergraduate\nName: Ahmed Ali\nID: 24-0101\nGrade: 85\nResult: Pass\nMajor: Computer Science',
      'Type: Postgraduate\nName: Maryam\nID: 25-0101\nGrade: 45\nResult: Fail\nThesis topic: Machine Learning',
      'Grade: 50\nResult: Pass\nThesis topic: Machine Learning',
      'Student removed successfully.', 'Student not found.', 'Goodbye!')
assert 'Ahmed Ali' not in out.split('Student removed successfully.')[-1]
assert out.count('Student added successfully.') == 2

out = run(1,'A','24-0101',75,1,'CS',1,'B','24-0101',88,2,'AI',4,'24-0101',110,3,'24-0101',6)
check('Duplicate IDs and rejected update preserve existing data', out,
      'A student with this ID already exists.', 'Grade must be between 0 and 100.',
      'Name: A\nID: 24-0101\nGrade: 75')
assert out.count('Student added successfully.') == 1

out = run(1,'A','24-1',55,1,'  ',1,'B','24-2',55,2,'',2,6)
check('Reject blank derived attributes', out, 'Major cannot be empty.',
      'Thesis topic cannot be empty.', 'No students found.')
assert 'Student added successfully.' not in out

out = run('abc',9,1,'A','24-1',80,3,1,' ','24-1',80,1,'CS',
          1,'B','0',80,1,'CS',1,'C','24-3',-1,1,'CS',3,'24-999',5,'24-999',6)
check('Invalid menu, type, name, ID, grade and missing record', out,
      'Please enter a valid whole number.', 'Choose a number from 1 to 6.',
      'Student type must be 1 or 2.', 'Name cannot be empty.',
      'Student ID must use YY-CODE', 'Grade must be between 0 and 100.', 'Student not found.')

out = run(1,'Zero','24-10',0,1,'CS',1,'Hundred','24-11',100,2,'AI',
          1,'Borderline','24-12',49.99,1,'Math',2,6)
check('Grade boundaries', out, 'Grade: 0\nResult: Fail',
      'Grade: 100\nResult: Pass', 'Grade: 49.99\nResult: Fail')

for invalid in ['240101','24-','AB-0101','2-0101','24-01 01','24-01-01']:
    out = run(1,'A',invalid,80,1,'CS',2,6)
    assert 'Student ID must use YY-CODE' in out and 'No students found.' in out
print('PASS: Six malformed ID formats rejected')

out = run(1,'A','24-A101',80,1,'CS',1,'B','26-12345',90,2,'AI',
          1,'C','25-0001',70,1,'CS',1,'D','25-1',60,1,'CS',2,6)
check('Alphanumeric codes, variable length, leading zeros', out,
      'ID: 24-A101','ID: 26-12345','ID: 25-0001','ID: 25-1')
assert out.count('Student added successfully.') == 4

out = run(1,'Incomplete')
check('EOF during add', out, 'Input ended. Goodbye!')
print('8 scenarios passed.')
