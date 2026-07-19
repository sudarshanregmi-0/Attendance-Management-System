# Attendance-Management-System
This is an attendance management system that I created as a C project. 
# Student Attendance Management System

A simple console-based Student Attendance Management System developed in **C**. This project allows teachers to manage student attendance for four weeks, calculate attendance marks, search students, and save attendance records using file handling.

## Features

- Initialize student records
- Add new students
- Mark attendance (Present, Absent, Late)
- Prevent duplicate attendance for the same day
- Automatically calculate attendance marks
- Display complete attendance report
- Search students by name
- Save and load data using binary files

## Technologies Used

- C Programming Language
- Standard C Libraries
  - stdio.h
  - stdlib.h
  - string.h

## Attendance Rules

- **Present (P)**: No deduction
- **Absent (A)**: Deducts 1 attendance equivalent
- **Late (L)**: Counts as one-third of an absence

Marks are calculated using:

```
Marks = 25 - (1.25 × Attendance Equivalent)
```

The minimum mark is **0**.

## Project Structure

```
Attendance-System/
│
├── attendance.c       # Main source code
├── attendance.dat     # Generated data file after saving
└── README.md
```

## How to Compile

Using GCC:

```bash
gcc attendance.c -o attendance
```

## How to Run

Windows:

```bash
attendance.exe
```

Linux/macOS:

```bash
./attendance
```

## Menu Options

1. Mark Attendance
2. Show Attendance Report
3. Add New Student
4. Search Student by Name
5. Save to File
6. Exit

## Sample Students

The program initializes with ten students, including:

- Sita Rai
- Ram Thapa
- Bina Sharma
- Amit Gurung
- Manoj Khadka
- Rita Tamang
- Kiran Adhikari
- Nisha Yadav
- Saroj Shrestha
- Anita Karki

## Learning Outcomes

This project demonstrates:

- Structures in C
- Arrays and multidimensional arrays
- Functions
- File handling (binary files)
- User input validation
- Menu-driven programming
- Attendance and marks calculation

## Author

**Sudarshan Regmi**

Bachelor of Information Technology (BIT)

MIT College, Nepal

## License

This project is created for educational purposes.
