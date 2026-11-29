# Raylib Arcade Collection (C++)

A collection of classic arcade games written in **Modern C++ (C++17)** using the **Raylib** graphics library.

## Completed Games

1. **Level 1 — Guess the Number**
   - Customizable range [L, R] up to 10^18.
   - Intuitive number input, attempt counter, and color-coded feedback (Too High / Too Low / Win).

2. **Level 2 — Tic-Tac-Toe (3x3)**
   - Play against AI with the **Minimax** algorithm.
   - 3 difficulty levels: **Easy** (80% random), **Medium** (50% random), **Hard** (Unbeatable / perfect Minimax).
   - Visual win-line highlight and quick replay support.

3. **Upcoming Levels (In Development)**
   - Level 3: Hangman
   - Level 4: Real-Time Snake
   - Level 5: Tetris

---

## System Requirements & Installation

- **OS:** Linux (Fedora, Ubuntu, etc.)
- **Library:** `raylib-devel` (or `raylib`)
- **Compiler:** `g++` with C++17 support, `cmake` (≥ 3.16)

On Fedora Linux:
```bash
sudo dnf install raylib-devel gcc-c++ cmake make
```

On Ubuntu/Debian:
```bash
sudo apt install libraylib-dev g++ cmake make
```

---

## Build & Run

1. **Configure with CMake:**
   ```bash
   cmake -B build -S .
   ```

2. **Build:**
   ```bash
   cmake --build build -j$(nproc)
   ```

3. **Run (from project root):**
   ```bash
   ./build/arcade
   ```

4. **Clean build:**
   ```bash
   rm -rf build
   ```

---

## Directory Structure

```text
raylib-arcade/
├── CMakeLists.txt
├── assets/                 # Font (.ttf) and assets
├── include/
│   ├── Core/               # App framework, Theme, UI & Game base class
│   └── Games/              # Game headers (GuessNumber, TicTacToe, ...)
└── src/
    ├── main.cpp            # Entry point
    ├── Core/               # UI & App state machine implementation
    └── Games/              # Game logic implementations
```

## License
Developed in clean C++17, strictly adhering to `-Wall -Wextra` (0 compiler warnings).

