# Console Sokoban

A Windows console implementation of Sokoban, written in C++. Move the player
around each board and push every box onto a goal. The game loads multiple
stages from a text file and tracks progress, moves, pushes, and elapsed time.

## Features

- Arrow keys or WASD to move.
- Undo the previous move and reset the current stage.
- Navigate between stages and choose a starting stage.
- Toggle sound effects.
- View move counts, push counts, elapsed time, and cleared-stage totals.
- Load and validate custom level files.
- Run built-in checks for level loading, movement, undo, and reset.

## Build and run

Requirements: Windows and Visual Studio 2022 Build Tools (MSBuild and the
Visual C++ toolset).

From this directory, build the x64 Debug version:

```bat
build.bat
```

Start the game with the included stages:

```bat
run_sokoban.bat
```

The launcher uses `Level\levels.txt` by default. To start at a particular
stage, pass its zero-based index:

```bat
run_sokoban.bat "Level\levels.txt" -l 2
```

You can also run the executable directly:

```bat
x64\Debug\ConsoleApplication_ConsoleGame.exe "Level\levels.txt"
```

Use `-h` or `--help` for command-line usage. The `--verify` option runs the
built-in checks and exits:

```bat
x64\Debug\ConsoleApplication_ConsoleGame.exe "Level\levels.txt" --verify
```

## Controls

| Key | Action |
| --- | --- |
| Arrow keys / WASD | Move |
| `R` | Reset the current stage |
| `Z` | Undo the previous move |
| `N` | Next stage |
| `P` | Previous stage |
| `M` | Toggle sound effects |
| `Enter` / `Space` | Continue after clearing a stage |
| `Esc` | Quit |

## Level files

The included maps are in `Level\levels.txt`. A level file contains one or more
boards separated by blank lines or `Level <name>` headers. Supported map
symbols:

| Symbol | Meaning |
| --- | --- |
| `#` | Wall |
| `.` or space | Floor |
| `O` | Goal |
| `$` | Box |
| `*` | Box on a goal |
| `@` or `P` | Player start |

Each board must have one player, at least one goal, and the same number of
boxes and goals. Rows can have different lengths; the game displays the board
within the console play area.
