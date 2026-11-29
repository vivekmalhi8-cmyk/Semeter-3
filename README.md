# Semester 3 — Coursework & Practice

[![Language](https://img.shields.io/badge/language-C%2B%2B-blue.svg)](https://isocpp.org/) [![Platform](https://img.shields.io/badge/platform-cross--platform-lightgrey.svg)](#getting-started) [![License](https://img.shields.io/badge/license-N/A-lightgrey.svg)](#license)

A personal learning portfolio for my third-semester computer science coursework. It showcases practical C++ implementation, data structures, file handling, and interactive application development as I continue to build my programming skills.

## Featured Project

### Student Record Management System

A complete menu-driven console application for managing student records efficiently.

It combines multiple data structures to demonstrate how real record operations can be implemented:

- **Hash table** — O(1) average-case search and deletion by roll number
- **AVL tree** — sorted GPA rankings, top-student selection, and GPA range searches
- **Doubly linked history** — undo and redo support for record operations
- **File persistence** — load and save records using `students.dat`

## Key Features

- Add, update, search, and delete students
- Store roll number, name, department, GPA, and enrolled courses
- Enroll or drop students from courses
- List students by GPA
- Find top-performing students
- Search by GPA range
- Undo and redo add, update, and delete operations
- Validate GPA values and menu selections
- Preserve records between sessions

## Project Structure

```text
Semester-3/
├── README.md
└── Student Record Management System.cpp
```

| File | Description |
|---|---|
| `Student Record Management System.cpp` | Interactive student database and all core logic |
| `README.md` | Project documentation and usage guide |

## Getting Started

### Prerequisites

- A C++ compiler with C++17 support
- A terminal or command prompt
- No external dependencies

### Compile

```bash
cd Semeter-3
g++ -std=c++17 "Student Record Management System.cpp" -o student-manager
```

### Run

```bash
./student-manager
```

Windows users can run:

```powershell
student-manager.exe
```

To use a custom data file:

```bash
./student-manager records.dat
```

The application uses `students.dat` by default. It loads existing records at startup and saves the database when menu option `0` is selected.

## Menu Overview

```text
 1. Add student          2. Search by Roll No
 3. Update student       4. Delete student
 5. Enroll in course     6. Drop a course
 7. List all (by GPA)    8. Top N students
 9. GPA range search    10. Undo
11. Redo                 0. Save and exit
```

## Data Storage

Records are saved as pipe-delimited text. Multiple courses are separated with semicolons:

```text
25K-0925|Vivek Kumar|CS|3.75|C++,Data Structures
25K-0926|Aisha Khan|SE|3.50|OOP,Database Systems
```

## Example Usage

```text
===== STUDENT RECORD DATABASE =====
 1. Add student          2. Search by Roll No
...
Enter choice: 1
Roll No (e.g. 25K-0925): 25K-0925
Name: Vivek Kumar
Department: CS
GPA (0.00 - 4.00): 3.75
Courses (comma separated, blank for none): C++, Data Structures
Student 25K-0925 added.
```

## Technical Highlights

- Custom parsing for integers and decimal GPA values
- Input trimming and delimiter validation
- Separate hash and AVL-tree indexes
- Automatic AVL rotations for balanced GPA ordering
- Pointer-safe destruction of linked nodes and tree structures
- Branch-aware undo history that removes stale redo actions after a new operation
- GPA formatting with fixed two-decimal output

## Repository Purpose

This repository documents my semester coursework and programming progress. It is intended for learning, experimentation, and academic practice rather than production use.

## Author

**Vivek Kumar**  
Computer Science Student

## Contributing

Issues and pull requests are welcome. If you improve the project, please:

1. Fork the repository
2. Create a descriptive feature branch
3. Compile and test the program
4. Submit a clear pull request

## License

No license has been selected. All rights remain with the repository author unless a license is explicitly added.
