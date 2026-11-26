# C Programming Language Exercises & Solutions
- **Student ID**: 20268470
- **Name**: Kasparas Davidonis
- **Department**: Dept. of Game / International College, Dongseo University
- **Environment**: Windows 11, Visual Studio 2026 / MSVC Compiler
---
## 📂 Chapters Overview
- [x] **ch1**: Tutorial Introduction (Variables, for loops, symbolic constants,
functions)
- [x] **ch2**: Types, Operators & Expressions (Data types, bitwise operators, type
conversion)
- [x] **ch3**: Control Flow (if-else, switch, loops, break & continue)
- [x] **ch4**: Functions & Program Structure (External variables, scope rules, header
files)
- [x] **ch5**: Pointers & Arrays (Pointer arithmetic, swap, line sort, CLI arguments)
- [x] **ch6**: Structures & File I/O (student records, sorting, file processing)
- [x] **consoleBasedFrameworks**: Console application framework exercises
---
## 🛠 How to Compile & Run
Open the solution file in Visual Studio 2022 or compile via developer command prompt:
```cmd
cl ch1/1.1_ex1.1_helloWorld.c
1.1_ex1.1_helloWorld.exe
```

### Chapter 6 student-score assignment
```cmd
cl ch6\6.16_assignment_studentScoreGrader.c /Fe:scoreGrader.exe
scoreGrader.exe generate students.txt 1000
scoreGrader.exe process students.txt grades.txt --reg 10000000
```
Define `USE_BUBBLE_SORT` when compiling to select bubble sort instead of the
standard-library `qsort`. The program reports the selected sort's elapsed time.
Grades use A/B/C/D/F bands at 90/80/70/60 percent.