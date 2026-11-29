#include "Games/TicTacToe.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include <raylib.h>
#include <algorithm>
#include <limits>
#include <random>
#include <chrono>

TicTacToe::TicTacToe(Difficulty diff)
    : currentPlayer_(Player::Human), state_(GameState::Playing),
      hasWinLine_(false), finished_(false), waitingForRestart_(false), difficulty_(diff) {
    Init();
}

void TicTacToe::Init() {
    board_.fill(Cell::Empty);
    currentPlayer_ = Player::Human;
    state_ = GameState::Playing;
    hasWinLine_ = false;
    finished_ = false;
    waitingForRestart_ = false;
}

void TicTacToe::SetDifficulty(Difficulty diff) {
    difficulty_ = diff;
}

void TicTacToe::ResetGame() {
    board_.fill(Cell::Empty);
    currentPlayer_ = Player::Human;
    state_ = GameState::Playing;
    hasWinLine_ = false;
    finished_ = false;
    waitingForRestart_ = false;
}

void TicTacToe::CheckWin() {
    const std::array<std::array<int, 3>, 8> lines = {{
        {{0, 1, 2}}, {{3, 4, 5}}, {{6, 7, 8}},
        {{0, 3, 6}}, {{1, 4, 7}}, {{2, 5, 8}},
        {{0, 4, 8}}, {{2, 4, 6}}
    }};

    for (const auto& line : lines) {
        Cell c0 = board_[line[0]];
        if (c0 != Cell::Empty && c0 == board_[line[1]] && c0 == board_[line[2]]) {
            state_ = (c0 == Cell::X) ? GameState::XWins : GameState::OWins;
            winLine_ = line;
            hasWinLine_ = true;
            return;
        }
    }

    bool full = true;
    for (Cell c : board_) {
        if (c == Cell::Empty) { full = false; break; }
    }
    if (full) {
        state_ = GameState::Draw;
    }
}

int TicTacToe::Minimax(std::array<Cell, 9>& board, Player player, int depth) {
    const std::array<std::array<int, 3>, 8> lines = {{
        {{0, 1, 2}}, {{3, 4, 5}}, {{6, 7, 8}},
        {{0, 3, 6}}, {{1, 4, 7}}, {{2, 5, 8}},
        {{0, 4, 8}}, {{2, 4, 6}}
    }};

    for (const auto& line : lines) {
        Cell c0 = board[line[0]];
        if (c0 != Cell::Empty && c0 == board[line[1]] && c0 == board[line[2]]) {
            if (c0 == Cell::O) return 10 - depth;
            else return depth - 10;
        }
    }

    bool full = true;
    for (Cell c : board) {
        if (c == Cell::Empty) { full = false; break; }
    }
    if (full) return 0;

    if (player == Player::AI) {
        int bestScore = std::numeric_limits<int>::min();
        for (int i = 0; i < 9; ++i) {
            if (board[i] == Cell::Empty) {
                board[i] = Cell::O;
                int score = Minimax(board, Player::Human, depth + 1);
                board[i] = Cell::Empty;
                bestScore = std::max(bestScore, score);
            }
        }
        return bestScore;
    } else {
        int bestScore = std::numeric_limits<int>::max();
        for (int i = 0; i < 9; ++i) {
            if (board[i] == Cell::Empty) {
                board[i] = Cell::X;
                int score = Minimax(board, Player::AI, depth + 1);
                board[i] = Cell::Empty;
                bestScore = std::min(bestScore, score);
            }
        }
        return bestScore;
    }
}

int TicTacToe::BestMove() {
    int bestScore = std::numeric_limits<int>::min();
    int bestMove = -1;
    std::array<Cell, 9> tempBoard = board_;

    for (int i = 0; i < 9; ++i) {
        if (board_[i] == Cell::Empty) {
            tempBoard[i] = Cell::O;
            int score = Minimax(tempBoard, Player::Human, 0);
            tempBoard[i] = Cell::Empty;
            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
    }
    return bestMove;
}

int TicTacToe::RandomMove() {
    std::vector<int> emptyCells;
    for (int i = 0; i < 9; ++i) {
        if (board_[i] == Cell::Empty) emptyCells.push_back(i);
    }
    if (emptyCells.empty()) return -1;

    static std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> dist(0, (int)emptyCells.size() - 1);
    return emptyCells[dist(rng)];
}

void TicTacToe::Update(float) {
    // Handle restart input when game is over
    if (state_ != GameState::Playing) {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R)) {
            ResetGame();
            return;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            finished_ = true;
        }
        return;
    }

    // Human turn (X)
    if (currentPlayer_ == Player::Human) {
        Vector2 mousePos = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            float cellSize = 120.0f;
            float startX = (Theme::ScreenW - cellSize * 3) / 2.0f;
            float startY = 160.0f;

            for (int row = 0; row < 3; ++row) {
                for (int col = 0; col < 3; ++col) {
                    int idx = row * 3 + col;
                    Rectangle cellRec = {
                        startX + col * cellSize,
                        startY + row * cellSize,
                        cellSize, cellSize
                    };
                    if (CheckCollisionPointRec(mousePos, cellRec) && board_[idx] == Cell::Empty) {
                        board_[idx] = Cell::X;
                        CheckWin();
                        if (state_ == GameState::Playing) {
                            currentPlayer_ = Player::AI;
                        }
                        return;
                    }
                }
            }
        }
    }
    // AI turn (O)
    else if (currentPlayer_ == Player::AI && state_ == GameState::Playing) {
        int move = -1;

        switch (difficulty_) {
            case Difficulty::Easy:
                // 80% random, 20% best
                if (GetRandomValue(0, 99) < 80) move = RandomMove();
                else move = BestMove();
                break;
            case Difficulty::Medium:
                // 50% random, 50% best
                if (GetRandomValue(0, 99) < 50) move = RandomMove();
                else move = BestMove();
                break;
            case Difficulty::Hard:
            default:
                // 100% best (unbeatable)
                move = BestMove();
                break;
        }

        if (move >= 0) {
            board_[move] = Cell::O;
            CheckWin();
            currentPlayer_ = Player::Human;
        }
    }

    // Check for game over
    if (state_ != GameState::Playing) {
        waitingForRestart_ = true;
    }
}

void TicTacToe::Draw(const Font& font) const {
    float cellSize = 120.0f;
    float startX = (Theme::ScreenW - cellSize * 3) / 2.0f;
    float startY = 160.0f;

    // Title
    Rectangle titleArea = {(Theme::ScreenW - 400) / 2.0f, 30, 400, 50};
    Ui::DrawTextCentered(font, "TIC-TAC-TOE", titleArea, (float)Theme::HeadingSize, Theme::Accent);

    // Difficulty indicator
    const char* diffStr = (difficulty_ == Difficulty::Easy) ? "EASY" :
                          (difficulty_ == Difficulty::Medium) ? "MEDIUM" : "HARD";
    Color diffColor = (difficulty_ == Difficulty::Easy) ? Theme::Good :
                      (difficulty_ == Difficulty::Medium) ? Theme::Warn : Theme::Bad;
    Rectangle diffArea = {(Theme::ScreenW - 400) / 2.0f, 78, 400, 25};
    Ui::DrawTextCentered(font, std::string("Difficulty: ") + diffStr, diffArea, (float)Theme::SmallSize, diffColor);

    // Status text
    std::string status;
    Color statusColor = Theme::Text;
    if (state_ == GameState::Playing) {
        status = (currentPlayer_ == Player::Human) ? "Your turn (X)" : "AI thinking... (O)";
        statusColor = (currentPlayer_ == Player::Human) ? Theme::Accent : Theme::Warn;
    } else if (state_ == GameState::XWins) {
        status = "You Win!";
        statusColor = Theme::Good;
    } else if (state_ == GameState::OWins) {
        status = "AI Wins!";
        statusColor = Theme::Bad;
    } else if (state_ == GameState::Draw) {
        status = "Draw!";
        statusColor = Theme::TextDim;
    }
    Rectangle statusArea = {(Theme::ScreenW - 400) / 2.0f, 105, 400, 30};
    Ui::DrawTextCentered(font, status, statusArea, (float)Theme::BodySize, statusColor);

    // Draw grid
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            int idx = row * 3 + col;
            Rectangle cellRec = {
                startX + col * cellSize,
                startY + row * cellSize,
                cellSize, cellSize
            };

            // Cell background
            bool isWinCell = hasWinLine_ &&
                (idx == winLine_[0] || idx == winLine_[1] || idx == winLine_[2]);

            Color cellBg = Theme::Panel;
            if (isWinCell) cellBg = Fade(Theme::Good, 0.3f);

            DrawRectangleRounded(cellRec, 0.1f, 8, cellBg);
            DrawRectangleRoundedLinesEx(cellRec, 0.1f, 8, 2.0f, Theme::Line);

            // Draw X or O
            if (board_[idx] == Cell::X) {
                Vector2 center = {cellRec.x + cellSize / 2.0f, cellRec.y + cellSize / 2.0f};
                float offset = cellSize * 0.35f;
                DrawLineEx(
                    {center.x - offset, center.y - offset},
                    {center.x + offset, center.y + offset},
                    10.0f, Theme::Accent
                );
                DrawLineEx(
                    {center.x + offset, center.y - offset},
                    {center.x - offset, center.y + offset},
                    10.0f, Theme::Accent
                );
            } else if (board_[idx] == Cell::O) {
                Vector2 center = {cellRec.x + cellSize / 2.0f, cellRec.y + cellSize / 2.0f};
                float outerRadius = cellSize * 0.35f;
                float innerRadius = cellSize * 0.22f;
                DrawRing(center, innerRadius, outerRadius, 0, 360, 32, Theme::Warn);
            }
        }
    }

    // Draw winning line
    if (hasWinLine_) {
        Vector2 p1 = {
            startX + (winLine_[0] % 3) * cellSize + cellSize / 2.0f,
            startY + (winLine_[0] / 3) * cellSize + cellSize / 2.0f
        };
        Vector2 p3 = {
            startX + (winLine_[2] % 3) * cellSize + cellSize / 2.0f,
            startY + (winLine_[2] / 3) * cellSize + cellSize / 2.0f
        };
        DrawLineEx(p1, p3, 6.0f, Theme::Good);
    }

    // Bottom hint
    if (state_ != GameState::Playing) {
        Rectangle hintArea = {0, Theme::ScreenH - 50, Theme::ScreenW, 40};
        Ui::DrawTextCentered(font, "Press ENTER or R to play again, ESC for menu", hintArea, (float)Theme::SmallSize, Theme::TextDim);
    }
}

bool TicTacToe::IsFinished() const {
    return finished_;
}
