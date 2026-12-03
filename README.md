# Tetris in C++

A terminal-based Tetris game built from scratch using **C++ and ncurses**.

This project was built to explore game logic, 2D matrix manipulation, coordinate transformations, collision detection, and real-time input handling in C++.

## Features

- Seven Tetromino shapes: I, O, T, L, J, S, and Z.
- Random piece generation.
- Automatic downward movement using time-based updates.
- Left and right movement.
- Manual downward movement.
- Clockwise rotation using coordinate transformations.
- Collision detection with the game boundaries and previously placed blocks.
- Completed row detection and clearing.
- Terminal-based rendering using ncurses.

## Controls

| Key | Action |
|---|---|
| ← | Move left |
| → | Move right |
| ↓ | Move down |
| ↑ | Rotate clockwise |
| Q | Quit game |

## Tech Stack

- **Language:** C++
- **Terminal UI:** ncurses
- **Randomization:** C++ `<random>` library
- **Timing:** C++ `<chrono>` library

## Getting Started

### Prerequisites

You need a C++ compiler and the ncurses development library.

On Fedora, install them using:

```bash
sudo dnf install gcc-c++ ncurses-devel
```

### Clone the repository

```bash
git clone https://github.com/yashsoni6614/TETRIS-IN-CPP.git
cd TETRIS-IN-CPP
```


### Compile

```bash
g++ tetris.cpp -o tetris -lncurses
```

### Run

```bash
./tetris
```

## What I Learned

Building this project helped me understand and implement:

- Representing game objects using 2D arrays.
- Working with coordinate systems and geometric transformations.
- Rotating Tetrominoes around reference points.
- Collision detection and boundary checking.
- Managing game state independently from rendering.
- Handling non-blocking keyboard input.
- Implementing time-based game updates.
- Detecting and clearing completed rows.

## Future Improvements

- Score tracking and display.
- Increasing difficulty as the game progresses.
- Next-piece preview.
- Game-over screen and restart functionality.
- Improved terminal UI and animations.

---

**Built with C++ and a little bit of stubbornness.**