# Raylib Arcade Collection (C++)

A modular collection of classic arcade games written in modern C++17 with [Raylib](https://www.raylib.com/). Every game implements the shared `Game` interface and is launched from one 1024x720 main menu.

## Games

1. **Guess the Number** — Choose a range up to `1e18`, enter guesses with the keyboard, and receive high/low feedback.
2. **Tic-Tac-Toe** — Play X against an AI with Easy, Medium, or Hard (unbeatable Minimax) difficulty.
3. **Hangman** — Guess a word using keyboard or clickable A-Z buttons. Words load from `assets/words.txt` with a built-in fallback list.
4. **Snake** — Guide the snake with arrow keys or WASD, eat food, grow, and avoid walls and yourself.
5. **Tetris** — Move and rotate tetrominoes, clear lines, use the ghost piece and next-piece preview, and build your score.

## Requirements

- C++17 compiler (`g++` recommended)
- CMake 3.16 or newer
- Raylib development package (`raylib-devel` on Fedora, `libraylib-dev` on Ubuntu/Debian)

Fedora:

```bash
sudo dnf install raylib-devel gcc-c++ cmake
```

Ubuntu/Debian:

```bash
sudo apt install libraylib-dev g++ cmake
```

## Build and run

Run the executable from the project root so the font and word bank paths resolve:

```bash
cmake -B build -S .
cmake --build build -j$(nproc)
./build/arcade
```

## Controls

- **Main menu:** Click a game. Guess the Number opens a range editor; Tic-Tac-Toe opens difficulty selection.
- **All games:** `ESC` returns to the main menu.
- **Guess the Number:** Type digits, `Backspace` deletes, `Enter` submits. Use `Tab` to switch range fields.
- **Tic-Tac-Toe:** Click an empty cell. After a result, `Enter` or `R` starts a new round.
- **Hangman:** Press `A-Z` or click a letter. If you lose, the answer is shown in the result panel. After a result, `Enter` or `R` restarts.
- **Snake:** Arrow keys/WASD move. After game over, `Enter` or `R` restarts.
- **Tetris:** Arrow keys/A,D move, Up/W rotates, Down/S soft-drops, and Space hard-drops. After game over, `Enter` or `R` restarts.

## Structure

```text
include/Core/       Shared App, Game, Theme, and UI helpers
include/Games/      Game interfaces
src/Core/            App and UI implementation
src/Games/          Game implementations
assets/font.ttf     Shared font (optional; Raylib default is used if unavailable)
assets/words.txt    Hangman word bank (optional; fallback words are built in)
```

## Quality checks

The project is compiled as C++17 with `-Wall -Wextra`. It avoids platform-specific console APIs and keeps Raylib drawing inside the application render loop.

