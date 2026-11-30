# STUDENT-MANAGEMENT-SYSTEM
# Student Management System (C)

A menu-driven, console-based Student Management System written in C. It stores student records, calculates results automatically, and saves everything to a binary file so data persists between runs.

Built as a first-year B.Tech project to practise structures, arrays, pointers, input validation, sorting algorithms and file handling.

## Features

**Record management**
- Add a student (roll number, name, branch, semester, marks in 5 subjects)
- Display all students in a formatted table
- Update or delete a student by roll number (deletion asks for confirmation)
- Search by roll number or by name (case-insensitive)

**Automatic result calculation**
- Total marks (out of 500), percentage and grade for every student

| Percentage | Grade |
|------------|-------|
| 90 and above | A |
| 80 to 89.99 | B |
| 70 to 79.99 | C |
| 60 to 69.99 | D |
| 40 to 59.99 | E |
| Below 40 | F |

A student with 40% or more is counted as passed.

**Sorting** (bubble sort)
- By roll number (ascending)
- By name (alphabetical, case-insensitive)
- By percentage (highest first)

**Statistics**
- Class topper and lowest scorer
- Total students, average percentage, pass and fail counts, pass and fail percentage
- Grade distribution (A to F)

**Persistence**
- Records are saved to `students.dat` and loaded automatically on start-up
- Data is saved after every add, update and delete, and again on exit

**Input validation**
- Roll numbers must be positive integers and unique
- Names may contain letters and spaces only
- Semester must be between 1 and 8
- Marks must be between 0 and 100
- Non-numeric input is rejected and the prompt repeats, so the program does not crash or loop

## Requirements

- A C compiler such as GCC (MinGW-w64 on Windows)
- Terminal: PowerShell, Command Prompt, or the integrated terminal in VS Code

## Build and run

```bash
gcc sms.c -o sms
./sms          # Linux / macOS
.\sms          # Windows PowerShell
```

To see compiler warnings while developing:

```bash
gcc -Wall -Wextra sms.c -o sms
```

## Menu

```
 1. Add Student
 2. Display All Students
 3. Search Student by Roll Number
 4. Search Student by Name
 5. Update Student
 6. Delete Student

 7. Sort by Roll Number
 8. Sort by Name
 9. Sort by Percentage

10. Display Topper
11. Display Lowest Scorer
12. Class Statistics
13. Grade Distribution

14. Save Data
15. Save & Exit
```

## Sample output

```
====================================================
                 CLASS STATISTICS
====================================================
Total Students     : 6
Average Percentage : 65.53%
Passed Students    : 5
Failed Students    : 1
Pass Percentage    : 83.33%
Fail Percentage    : 16.67%
====================================================
```

```
Roll     Name                   Branch          Sem      Percentage   Grade
--------------------------------------------------------------
101      Aarav Patel            CE              1        93.80        A
102      Diya Shah              IT              1        83.80        B
103      Kabir Mehta            ME              1        73.80        C
104      Riya Desai             EC              1        64.20        D
105      Vihaan Joshi           CE              1        48.00        E
106      Ananya Trivedi         IT              1        29.60        F
```

## Project structure

```
STUDENT-MANAGEMENT-SYSTEM/
|-- sms.c          Source code
|-- students.dat   Data file (created automatically on first save)
|-- README.md
```

## How it works

Each student is stored in a `struct Student`:

```c
struct Student {
    int   roll;
    char  name[50];
    char  branch[30];
    int   semester;
    float marks[5];
    float total;
    float percentage;
    char  grade;
};
```

Students are kept in a fixed-size array (`MAX_STUDENTS = 100`). On save, the program writes the student count followed by the raw array of structures to `students.dat` using `fwrite`. On start-up it reads the count back with `fread`, checks that it is within range, and then loads the records.

The code is split into small functions grouped by purpose: input, result calculation, student operations, sorting, statistics, file handling and the menu. Constants such as `SUBJECTS`, `MAX_STUDENTS` and `FILE_NAME` are defined at the top so they are easy to change.

## Testing

The program was tested with a scripted run covering all 15 menu options, including invalid and edge-case input:

- Empty database operations
- Non-numeric and out-of-range menu choices
- Non-numeric and negative roll numbers, duplicate roll numbers
- Names containing digits, semester 9, marks of 105 and non-numeric marks
- Search (found and not found), all three sorts, topper and lowest scorer
- Update, delete (cancelled and confirmed), and statistics before and after changes
- Restart to confirm records are reloaded from `students.dat`

## Known limitations

- Maximum of 100 students and a fixed 5 subjects per student
- `students.dat` is a raw dump of the structure, so it may not be readable if the program is rebuilt with a different compiler, platform or modified structure. Delete the file to start fresh after changing `struct Student`
- Sorting reorders records in memory; the new order is written to disk on the next save or exit
- Name search requires an exact (case-insensitive) full-name match
- Names cannot contain digits, hyphens or apostrophes

## Possible improvements

- Search by partial name
- Per-subject statistics and subject names
- Export to CSV
- Dynamic memory allocation instead of a fixed array

## Author

[Neel Patel] - B.Tech, Computer Science and Engineering

## License

[Add a license, for example MIT, or remove this section]
