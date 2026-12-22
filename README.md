# Tetris

A desktop game built with **C++17 and Qt Widgets**. Arrange seven different tetrominoes on a 12 × 18 board. Every third line you complete also clears the bottom row, even if it has gaps.

## How to play

Click **Play** to start on Medium. To change the speed, click **Choose Difficulty**, select a level, then click **Play**.

| Difficulty | Time per row |
| --- | ---: |
| Easy | 800 ms |
| Medium (default) | 500 ms |
| Hard | 250 ms |

### Controls

| Key | Action |
| --- | --- |
| <kbd>←</kbd> / <kbd>→</kbd> | Move one column left or right |
| <kbd>↑</kbd> | Rotate clockwise |
| <kbd>↓</kbd> | Move down one row or lock the piece if blocked |
| <kbd>Space</kbd> | Drop and lock the piece immediately |
| <kbd>R</kbd> | Restart at the selected difficulty |
| <kbd>Esc</kbd> | End the current run and return to the menu |

### Scoring

Each completed line earns **100 points**. Every third completed line triggers a bonus clear worth no additional points. For example, completing your third line brings your score to 300 and removes the bottom row.

The game ends when a new piece cannot fit at its starting position. Your best score is saved locally and shared across all three difficulty levels.

## Build and run

You need **CMake 3.16 or newer**, **Qt 5 or Qt 6** with Widgets, and a **C++17 compiler** compatible with your Qt installation.

### Qt Creator

1. Open `CMakeLists.txt` in Qt Creator.
2. Select a Desktop kit and click **Configure Project**. If you installed the MinGW version of Qt on Windows, choose the matching MinGW kit.
3. Press <kbd>Ctrl</kbd> + <kbd>R</kbd> to build and run.

### Command line

Open a terminal configured for Qt and your compiler. Run these commands from the directory containing `CMakeLists.txt`.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

| Build environment | Launch command |
| --- | --- |
| Windows with MinGW Makefiles or Ninja | `build\Tetris.exe` |
| Windows with Visual Studio | `build\Release\Tetris.exe` |
| Linux with Make or Ninja | `./build/Tetris` |

## Project structure

| Files | Purpose |
| --- | --- |
| `main.cpp` | Starts the application |
| `Game.h`, `Game.cpp` | Board, movement, collisions, line clearing and scoring |
| `Piece.h`, `Piece.cpp` | Shapes, random selection and rotation |
| `GameWindow.h`, `GameWindow.cpp` | Menus, input, timer, drawing and high score storage |
| `CMakeLists.txt` | Build configuration and Qt dependencies |
