# Student Record Management System

A beginner-friendly, console-based Student Record Management System developed in **C (C11)**. The application allows users to manage student records, calculate academic results, view class statistics, and store records in files.

## Features

- Add student records
- Display all students
- Search students by roll number
- Search students by exact name
- Update student details
- Delete student records
- Calculate total marks, average, percentage, and grade
- Generate an individual text report for a student
- Sort students by total marks (highest first)
- Display class statistics, class topper, and lowest scorer
- Save student records automatically and load them when the application starts
- Validate roll numbers, names, ages, and subject marks

## Technologies Used

- C programming language (C11)
- GCC compiler
- Standard C libraries: `stdio.h`, `string.h`, and `ctype.h`

## Project Structure

```text
Student Record Management System/
├── src/
│   └── main.c
├── data/
│   └── students.dat
├── reports/
│   ├── student_101.txt
│   └── ...
└── README.md
```

`students.dat` is created and maintained by the application. Individual report files are generated in the `reports` folder.

## Requirements

- GCC compiler
- Windows, Linux, or another environment that supports GCC
- A terminal or command prompt

## Compile

Open a terminal in the project's root directory and run:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o student.exe
```

On Windows, run:

```powershell
.\student.exe
```

On Linux or macOS, you can compile to an executable named `student`:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o student
./student
```

## Application Menu

```text
========================================
       STUDENT RECORD MANAGEMENT
========================================
1. Add Student
2. Display All Students
3. Search Student
4. Update Student
5. Delete Student
6. Calculate Student Result
7. Sort Students
8. Display Class Statistics
9. Search Student by Name
10. Exit
```

## Student Record Details

Each student record contains:

- Roll number
- Student name
- Age
- Marks in five subjects

The application supports up to **100 students**. Each subject mark is out of 100.

## Grading System

The percentage is calculated from the total marks out of 500.

| Percentage | Grade |
|---|---|
| 90–100% | A |
| 80–89.99% | B |
| 70–79.99% | C |
| 60–69.99% | D |
| Below 60% | F |

A grade of **F** is reported as **Fail**; all other grades are reported as **Pass**.

## Data Storage and Reports

- Student records are stored in `data/students.dat`.
- Records are loaded automatically when the application starts.
- Records are saved after adding, updating, or deleting a student.
- Selecting **Calculate Student Result** generates a text report at `reports/student_<roll-number>.txt`.

Keep the `data` and `reports` folders in the project root when running the application so the application can access the expected paths.

## Notes

- The project uses file-based storage; it does not require an SQL database.
- `students.dat` is a binary data file and is managed by the program.
- The current name search matches the entered name exactly.

## Future Improvements

- Split the program into multiple `.c` and `.h` files.
- Harden input handling for additional edge cases.
- Add automated tests.
- Improve portability of the saved binary data format.

## Author

Suraj Pandavadra.

## License

Add a license if you intend to publish or distribute this project.
