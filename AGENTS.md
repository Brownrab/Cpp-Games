# AGENTS.md — C++ Raylib Arcade Collection

## 1. Project Overview & Environment
- **Language:** Modern C++ (`-std=c++17`), compiler `g++` with `-Wall -Wextra`.
- **OS & Dependencies:** Fedora Linux (`sudo dnf install raylib-devel`).
- **Graphics & Audio Library:** **Raylib** (`<raylib.h>`). Use Raylib's built-in window, input (`IsKeyPressed`, `GetMousePosition`), 2D drawing (`DrawRectangle`, `DrawTextEx`), and timing (`GetFrameTime`, `SetTargetFPS(60)`) APIs.
- **Forbidden:** Do NOT use `<conio.h>`, `<windows.h>`, `system("clear")`, or raw POSIX `<termios.h>`.
- **Core Objective:** Build a modular, object-oriented arcade game collection launched from a unified Main Menu, progressing from simple logic games to real-time 2D games.
- **Current status:** All five roadmap games are implemented. The Main Menu and every game except Guess the Number use the fixed 800x600 layout; Guess the Number temporarily uses a wider game window and restores 800x600 when it exits.

## 2. Directory Structure
```text
raylib-arcade/
├── AGENTS.md
├── CMakeLists.txt
├── README.md
├── assets/                   # Custom fonts (.ttf), sounds (.wav/.ogg), wordlists (.txt)
├── include/
│   ├── Core/
│   │   ├── Game.hpp          # Abstract base class (Init, Update, Draw, IsFinished)
│   │   ├── App.hpp           # Raylib window lifecycle, Main Menu, active game state
│   │   ├── Theme.hpp         # Color palette, font sizes, spacing constants
│   │   └── Ui.hpp            # Shared drawing helpers (button, centered text, panel)
│   └── Games/
│       ├── GuessNumber.hpp   # Level 1: Input & random number UI
│       ├── TicTacToe.hpp     # Level 2: Grid click + Minimax AI
│       ├── Hangman.hpp       # Level 3: File I/O word bank + vector gallows
│       ├── Snake.hpp         # Level 4: Fixed-step grid movement + deque
│       └── Tetris.hpp        # Level 5: Matrix rotation, collision & line clear
└── src/
    ├── main.cpp              # Entry point: initializes App and runs main loop
    ├── Core/
    │   ├── App.cpp
    │   └── Ui.cpp
    └── Games/
        └── *.cpp
```

## 3. Build & Run Commands
- **Configure:** `cmake -B build -S .`
- **Compile:** `cmake --build build -j$(nproc)`
- **Run:** `./build/arcade` (run from the project root so `assets/` resolves)
- **Clean:** `rm -rf build`
- **Zero warnings allowed under `-Wall -Wextra`. Do not commit `build/` artifacts.**

## 4. Progressive Game Roadmap
Implement games in order, sharing a consistent resolution (800x600) and allowing ESC or a UI button to return to the Main Menu.

- **Level 1 — Guess the Number:** Decimal-string integer arithmetic, `std::mt19937_64`, keyboard digit input (`GetCharPressed`), attempt counter, and visual feedback ("Too High" / "Too Low" / "Win"). The range supports `1 <= L < R <= 10^64`; long values are wrapped and scaled in the UI.
- **Level 2 — Tic-Tac-Toe:** Classic `std::array<Cell, 9>` mode with mouse cell hover/click (`CheckCollisionPointRec`), win-line highlight, and Minimax AI. Also includes a 5-in-a-row mode, always using the hardest AI behavior, with a sparse expanding board, five-cell line detection, right-drag camera panning, and mouse-wheel zoom.
- **Level 3 — Hangman:** `<fstream>` word loader (with hardcoded fallback list if file missing), `std::unordered_set<char>`, on-screen clickable/keyboard A-Z letters, progressive Raylib primitives for gallows.
- **Level 4 — Real-Time Snake:** Accumulator timer (`float moveTimer += GetFrameTime()`), `std::deque<Vector2>`, input buffer to prevent 180-degree self-collision, grid rendering & score tracking.
- **Level 5 — Tetris:** 2D board grid, 4x4 tetromino rotation matrices, wall/floor/stack collision checks, row clearing, and next-piece preview box.

## 5. Coding Standards & Architecture Rules for Codex
- **Polymorphism & Lifetime:** Every game inherits publicly from `Game` and is managed via `std::unique_ptr<Game>` inside `App`. Initialize Raylib (`InitWindow`) once in `App` before creating games, and call `CloseWindow()` only on exit.
- **Separation of Logic & Rendering:** Keep game state updates inside `Update(float dt)` and all `BeginDrawing()` / `EndDrawing()` calls inside `App::Run()` delegating to `Game::Draw()`. Never call `BeginDrawing()` inside individual games.
- **ESC handling:** Call `SetExitKey(KEY_NULL)` right after `InitWindow`; otherwise Raylib closes the whole window on ESC instead of returning to the Main Menu. Closing the window is handled via `WindowShouldClose()` (title-bar button) or an explicit Exit entry in the menu.
- **C++17 Style Rules:**
    - 4-space indentation, Allman style braces (`{` on a new line).
    - Use `'\n'` instead of `std::endl`; use `long long` (`ll`) for large integers/scores.
    - Prefer `std::unique_ptr` over raw `new`/`delete`; pass strings and containers by `const&`.
    - Keep functions concise and cohesive; avoid unnecessary comments or boilerplate wrappers.
- **Workflow Verification:** Inspect existing headers before editing. After writing or modifying code, always run `cmake --build build` to verify clean compilation before finishing.

## 6. Graphics & Visual Design Guidelines
Goal: a clean, readable, consistent look across all games. All visual constants live in `Core/Theme.hpp`; games must not hardcode colors, font sizes or margins.

### 6.1 Window & Rendering Setup (in `App`)
- Before `InitWindow`: `SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);` (anti-aliased shapes, no tearing).
- Resolution is fixed at 800x600 for the Main Menu, selectors, and other games. Guess the Number temporarily uses `Theme::GuessScreenW` x `Theme::GuessScreenH`, then restores the menu resolution on exit. Layout is computed from Theme constants or the current screen size, not magic numbers.
- Tic-Tac-Toe 5-in-a-row keeps the shared window size but uses a virtual large/infinite coordinate space. It starts with a 50x50 playable region and expands by 20 cells around played positions; only sparse occupied cells are stored.
- Clear every frame with `Theme::Background`. Draw order: background → board/world → UI/HUD → overlays (pause, game over).
- Use `DrawFPS` only behind a debug flag; never in release visuals.

### 6.2 Color Palette (dark theme, high contrast)
Define in `Theme.hpp` as `inline constexpr Color`. Suggested values:

| Role | Name | RGBA |
|---|---|---|
| Background | `Background` | `{18, 20, 28, 255}` |
| Panel / board | `Panel` | `{30, 34, 48, 255}` |
| Grid lines / borders | `Line` | `{58, 64, 84, 255}` |
| Primary text | `Text` | `{235, 238, 245, 255}` |
| Secondary text | `TextDim` | `{140, 148, 170, 255}` |
| Accent / selection | `Accent` | `{90, 160, 255, 255}` |
| Success / win | `Good` | `{80, 200, 120, 255}` |
| Warning | `Warn` | `{255, 190, 70, 255}` |
| Error / lose | `Bad` | `{240, 90, 90, 255}` |

Rules:
- Text contrast against its background must be clearly readable; never place `TextDim` on `Line`/`Accent` backgrounds.
- Never rely on color alone for meaning: pair color with text, shape or icon (e.g. X vs O, "Too High" text + red tint).
- Limit to one accent color per screen; use `Good`/`Warn`/`Bad` only for feedback.

### 6.3 Typography
- Load one TTF from `assets/` once in `App` after `InitWindow`, using `LoadFontEx(path, 64, nullptr, 0)` and `SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR)`. If the file is missing (`font.texture.id == 0`), fall back to `GetFontDefault()` without crashing.
- Pass the shared `Font` to games by `const Font&` (or via `Ui`); `UnloadFont` before `CloseWindow()`.
- Draw text with `DrawTextEx(font, text, pos, size, spacing, color)`, not `DrawText`.
- Size scale in `Theme`: `Title = 48`, `Heading = 32`, `Body = 24`, `Small = 18`. Minimum size 18 px. Spacing = `size / 12`.
- Center text with `MeasureTextEx`; do not estimate width by character count.
- Vietnamese or other non-ASCII text requires passing an explicit codepoint array to `LoadFontEx`; otherwise keep UI text in ASCII.

### 6.4 Layout & Spacing
- Spacing unit = 8 px; use multiples (8, 16, 24, 32, 48). Screen margin = 32 px.
- Group content in panels: `DrawRectangleRounded(rec, 0.1f, 8, Theme::Panel)` plus a 2 px outline in `Theme::Line`.
- Center the main playfield horizontally; place HUD (score, attempts, hints) in a consistent location on every game: title top-left, score top-right, controls hint bottom-center in `TextDim`.
- Keep ≥ 16 px padding between text and panel edges. No overlapping elements.
- Verify the exact signatures of rounded-rectangle outline functions against the installed `raylib.h` (`DrawRectangleRoundedLines` vs `DrawRectangleRoundedLinesEx` differ between Raylib versions) before using them.

### 6.5 Shared UI Helpers (`Core/Ui.hpp`)
Implement once, reuse everywhere:
- `bool Button(const Font&, Rectangle, const std::string& label)` — draws the button, returns true on click.
- `void DrawTextCentered(const Font&, const std::string&, Rectangle area, float size, Color)`.
- `void DrawTextWrappedCentered(const Font&, const std::string&, Rectangle area, float size, Color)` for long numeric strings and other constrained labels.
- `void DrawPanel(Rectangle)`.
- `void DrawOverlay(const Font&, const std::string& title, const std::string& hint)` — semi-transparent `Fade(BLACK, 0.6f)` full-screen layer with centered message for win / lose / game over.

Button states: normal (`Panel`), hover (`Line` fill + `Accent` outline + `SetMouseCursor(MOUSE_CURSOR_POINTING_HAND)`), pressed (`Accent` fill), disabled (`TextDim` text, no hover). Reset the cursor to `MOUSE_CURSOR_DEFAULT` each frame before hit-testing.

### 6.6 Feedback & Animation
- All animation is time-based using `dt`; never count frames.
- Smooth transitions with a helper such as `value += (target - value) * std::min(1.f, 12.f * dt)` for hover highlights, bar fills and fades.
- Short feedback effects (≤ 0.3 s): flash on wrong guess, pulse on win line, blink on new high score.
- Blinking/flash rate must stay below 3 Hz.
- Do not animate every element; at most one or two eye-catching effects per screen.

### 6.7 Per-Game Visual Notes
- **Main Menu:** Title centered at top, vertical list of equal-sized buttons (e.g. 320x56, 16 px gap), game number + name on each, short control hint at the bottom.
- **Guess the Number:** Large input box (`Heading` size) in a panel; result text colored `Warn` (Too High/Low) or `Good` (Win); attempt counter in `TextDim`; optional range bar showing the remaining possible interval.
- **Tic-Tac-Toe:** 3x3 grid of equal square cells with rounded corners; X drawn as two thick lines (`DrawLineEx`, thickness ≥ 8) in `Accent`, O as a ring (`DrawRing`) in `Warn`; hovered empty cell gets a faint tint; winning line drawn with `DrawLineEx` in `Good`.
- **Hangman:** Gallows drawn with thick lines (`DrawLineEx`, thickness 6) in `Line`, body parts in `Text`/`Bad` appearing progressively; word shown as large letter slots with underlines; keyboard of A-Z buttons in rows (e.g. 9-9-8), with correct letters tinted `Good`, wrong letters `Bad`, used letters disabled.
- **Snake:** Playfield on a `Panel` background with a subtle checkerboard (two alternating alpha values) instead of heavy grid lines; head in a brighter `Good`, body in a slightly darker shade; food in `Bad` drawn as a circle; cells inset by 1–2 px so segments are distinguishable; score and speed in the HUD.
- **Tetris:** Board 10x20 on a `Panel` background with low-alpha grid lines; blocks drawn with a 1–2 px inset and a lighter top/left edge for a beveled look; use a fixed color per tetromino (I cyan, O yellow, T purple, S green, Z red, J blue, L orange); semi-transparent ghost piece showing the drop position; side panel with next-piece preview box, score, level and lines.

### 6.8 Graphics Verification
- Check every screen at 800x600: no clipped text, no overlap, readable contrast.
- Confirm hover/click states work and ESC returns to the Main Menu from every game.
- Zero compiler warnings still applies to all graphics code (e.g. cast `float`/`int` explicitly when mixing them in `Rectangle` and `Vector2`).
