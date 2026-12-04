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
## 🎮 Console-based Framework Exercises
- **Sokoban**: [CppConsoleGameFramework_Sokoban_20241203](./consoleBasedFrameworks/CppConsoleGameFramework_Sokoban_20241203/) is a complete Windows console puzzle game with six stages, keyboard controls, undo/reset, stage navigation, statistics, sound, and custom level loading.
- **Key processing**: [ex1_characterMovement.cpp](./consoleBasedFrameworks/keyProcessingFinal/ex1_characterMovement.cpp) moves a bounded character with WASD or arrow keys.
- **Vectors**: [ex1_vectorAddition.cpp](./consoleBasedFrameworks/vectors/ex1_vectorAddition.cpp) draws a vector sum; [ex2_vectorAngle.cpp](./consoleBasedFrameworks/vectors/ex2_vectorAngle.cpp) calculates the angle between vectors.
- **Vectors & matrices**: [ex1_moveToTarget.cpp](./consoleBasedFrameworks/vectorsAndMatrices/ex1_moveToTarget.cpp) moves an object to a target; [ex2_rotateTriangle.cpp](./consoleBasedFrameworks/vectorsAndMatrices/ex2_rotateTriangle.cpp) rotates a triangle around the origin.

### Sokoban

Push every box onto a goal in the [Sokoban game](./consoleBasedFrameworks/CppConsoleGameFramework_Sokoban_20241203/).
The project includes six built-in stages, move/push counters, elapsed time,
undo and reset controls, stage navigation, sound effects, and support for
custom text level files. See the
[Sokoban README](./consoleBasedFrameworks/CppConsoleGameFramework_Sokoban_20241203/README.md)
for level-file formats and command-line options.

```cmd
cd consoleBasedFrameworks\CppConsoleGameFramework_Sokoban_20241203
build.bat
run_sokoban.bat
```

Controls: use **Arrow keys** or **WASD** to move, **Z** to undo, **R** to
reset, **N/P** to change stages, **M** to toggle sound, and **Esc** to quit.

Build each program from a Visual Studio Developer Command Prompt in
`consoleBasedFrameworks` with `/std:c++17 /EHsc` and `User32.lib`. Link
`keyProcessingFinal\KInput.cpp` for the key-processing exercise,
`vectors\KVector2.cpp` for vector exercises, and
`vectorsAndMatrices\KMatrix2.cpp` for the triangle exercise; each program also
links `keyProcessingFinal\MyUtil.cpp`.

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