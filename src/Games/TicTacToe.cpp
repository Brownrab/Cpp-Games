#include "Games/TicTacToe.hpp"

#include "Core/Theme.hpp"
#include "Core/Ui.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <random>
#include <unordered_set>
#include <vector>

bool TicTacToe::GridPosition::operator==(const GridPosition& other) const
{
    return x == other.x && y == other.y;
}

std::size_t TicTacToe::GridPositionHash::operator()(const GridPosition& position) const
{
    const std::size_t xHash = std::hash<int>{}(position.x);
    const std::size_t yHash = std::hash<int>{}(position.y);
    return xHash ^ (yHash + static_cast<std::size_t>(0x9e3779b9U) +
        (xHash << 6U) + (xHash >> 2U));
}

TicTacToe::TicTacToe(Difficulty diff, Mode mode)
    : currentPlayer_(Player::Human),
      state_(GameState::Playing),
      hasWinLine_(false),
      finished_(false),
      waitingForRestart_(false),
      difficulty_(diff),
      mode_(mode),
      fiveMinX_(0),
      fiveMaxX_(0),
      fiveMinY_(0),
      fiveMaxY_(0),
      fiveCameraX_(0.0f),
      fiveCameraY_(0.0f),
      fiveCellSize_(Theme::TicFiveInitialCellSize),
      fiveDragging_(false),
      fiveLastMouse_{0.0f, 0.0f}
{
    Init();
}

void TicTacToe::Init()
{
    currentPlayer_ = Player::Human;
    state_ = GameState::Playing;
    hasWinLine_ = false;
    finished_ = false;
    waitingForRestart_ = false;
    winLine_ = {0, 0, 0};
    board_.fill(Cell::Empty);

    if (mode_ == Mode::Classic)
    {
        return;
    }

    fiveBoard_.clear();
    fiveWinLine_.clear();
    fiveMinX_ = -Theme::TicFiveInitialRadius;
    fiveMaxX_ = Theme::TicFiveInitialRadius - 1;
    fiveMinY_ = -Theme::TicFiveInitialRadius;
    fiveMaxY_ = Theme::TicFiveInitialRadius - 1;
    fiveCameraX_ = 0.0f;
    fiveCameraY_ = 0.0f;
    fiveCellSize_ = Theme::TicFiveInitialCellSize;
    fiveDragging_ = false;
    fiveLastMouse_ = {0.0f, 0.0f};
}

void TicTacToe::SetDifficulty(Difficulty diff)
{
    difficulty_ = diff;
}

void TicTacToe::SetMode(Mode mode)
{
    if (mode_ == mode)
    {
        return;
    }
    mode_ = mode;
    Init();
}

void TicTacToe::ResetGame()
{
    Init();
}

void TicTacToe::CheckWin()
{
    const std::array<std::array<int, 3>, 8> lines = {{
        {{0, 1, 2}}, {{3, 4, 5}}, {{6, 7, 8}},
        {{0, 3, 6}}, {{1, 4, 7}}, {{2, 5, 8}},
        {{0, 4, 8}}, {{2, 4, 6}}
    }};

    for (const auto& line : lines)
    {
        const Cell cell = board_[line[0]];
        if (cell != Cell::Empty &&
            cell == board_[line[1]] &&
            cell == board_[line[2]])
        {
            state_ = (cell == Cell::X) ? GameState::XWins : GameState::OWins;
            winLine_ = line;
            hasWinLine_ = true;
            return;
        }
    }

    const bool full = std::all_of(board_.begin(), board_.end(), [](Cell cell)
    {
        return cell != Cell::Empty;
    });
    if (full)
    {
        state_ = GameState::Draw;
    }
}

int TicTacToe::Minimax(std::array<Cell, 9>& board, Player player, int depth)
{
    const std::array<std::array<int, 3>, 8> lines = {{
        {{0, 1, 2}}, {{3, 4, 5}}, {{6, 7, 8}},
        {{0, 3, 6}}, {{1, 4, 7}}, {{2, 5, 8}},
        {{0, 4, 8}}, {{2, 4, 6}}
    }};

    for (const auto& line : lines)
    {
        const Cell cell = board[line[0]];
        if (cell != Cell::Empty &&
            cell == board[line[1]] &&
            cell == board[line[2]])
        {
            return cell == Cell::O ? 10 - depth : depth - 10;
        }
    }

    const bool full = std::all_of(board.begin(), board.end(), [](Cell cell)
    {
        return cell != Cell::Empty;
    });
    if (full)
    {
        return 0;
    }

    if (player == Player::AI)
    {
        int bestScore = std::numeric_limits<int>::min();
        for (int index = 0; index < 9; ++index)
        {
            if (board[index] == Cell::Empty)
            {
                board[index] = Cell::O;
                bestScore = std::max(bestScore, Minimax(board, Player::Human, depth + 1));
                board[index] = Cell::Empty;
            }
        }
        return bestScore;
    }

    int bestScore = std::numeric_limits<int>::max();
    for (int index = 0; index < 9; ++index)
    {
        if (board[index] == Cell::Empty)
        {
            board[index] = Cell::X;
            bestScore = std::min(bestScore, Minimax(board, Player::AI, depth + 1));
            board[index] = Cell::Empty;
        }
    }
    return bestScore;
}

int TicTacToe::BestMove()
{
    int bestScore = std::numeric_limits<int>::min();
    int bestMove = -1;
    std::array<Cell, 9> temporaryBoard = board_;

    for (int index = 0; index < 9; ++index)
    {
        if (board_[index] == Cell::Empty)
        {
            temporaryBoard[index] = Cell::O;
            const int score = Minimax(temporaryBoard, Player::Human, 0);
            temporaryBoard[index] = Cell::Empty;
            if (score > bestScore)
            {
                bestScore = score;
                bestMove = index;
            }
        }
    }
    return bestMove;
}

int TicTacToe::RandomMove()
{
    std::vector<int> emptyCells;
    for (int index = 0; index < 9; ++index)
    {
        if (board_[index] == Cell::Empty)
        {
            emptyCells.push_back(index);
        }
    }
    if (emptyCells.empty())
    {
        return -1;
    }

    static std::mt19937 rng(
        static_cast<std::mt19937::result_type>(
            std::chrono::steady_clock::now().time_since_epoch().count()));
    std::uniform_int_distribution<int> distribution(
        0,
        static_cast<int>(emptyCells.size()) - 1);
    return emptyCells[distribution(rng)];
}

bool TicTacToe::IsInsideFiveBounds(const GridPosition& position) const
{
    return position.x >= fiveMinX_ &&
        position.x <= fiveMaxX_ &&
        position.y >= fiveMinY_ &&
        position.y <= fiveMaxY_;
}

bool TicTacToe::IsFiveCellEmpty(const GridPosition& position) const
{
    return fiveBoard_.find(position) == fiveBoard_.end();
}

void TicTacToe::ExpandFiveBounds(const GridPosition& position)
{
    const int radius = Theme::TicFiveExpansionRadius;
    fiveMinX_ = std::min(fiveMinX_, position.x - radius);
    fiveMaxX_ = std::max(fiveMaxX_, position.x + radius);
    fiveMinY_ = std::min(fiveMinY_, position.y - radius);
    fiveMaxY_ = std::max(fiveMaxY_, position.y + radius);
}

bool TicTacToe::IsFiveWinAt(const GridPosition& position, Cell cell) const
{
    static constexpr std::array<GridPosition, 4> directions = {{
        {1, 0}, {0, 1}, {1, 1}, {1, -1}
    }};

    for (const GridPosition& direction : directions)
    {
        int count = 1;
        for (int sign : {-1, 1})
        {
            GridPosition cursor = {
                position.x + direction.x * sign,
                position.y + direction.y * sign
            };
            while (true)
            {
                const auto found = fiveBoard_.find(cursor);
                if (found == fiveBoard_.end() || found->second != cell)
                {
                    break;
                }
                ++count;
                cursor.x += direction.x * sign;
                cursor.y += direction.y * sign;
            }
        }
        if (count >= 5)
        {
            return true;
        }
    }
    return false;
}

void TicTacToe::CheckFiveWin(const GridPosition& position)
{
    static constexpr std::array<GridPosition, 4> directions = {{
        {1, 0}, {0, 1}, {1, 1}, {1, -1}
    }};

    for (const GridPosition& direction : directions)
    {
        const Cell cell = fiveBoard_.at(position);
        int count = 1;
        for (int sign : {-1, 1})
        {
            GridPosition cursor = {
                position.x + direction.x * sign,
                position.y + direction.y * sign
            };
            while (true)
            {
                const auto found = fiveBoard_.find(cursor);
                if (found == fiveBoard_.end() || found->second != cell)
                {
                    break;
                }
                ++count;
                cursor.x += direction.x * sign;
                cursor.y += direction.y * sign;
            }
        }

        if (count < 5)
        {
            continue;
        }

        GridPosition start = position;
        while (true)
        {
            const GridPosition previous = {
                start.x - direction.x,
                start.y - direction.y
            };
            const auto found = fiveBoard_.find(previous);
            if (found == fiveBoard_.end() || found->second != cell)
            {
                break;
            }
            start = previous;
        }

        fiveWinLine_.clear();
        GridPosition cursor = start;
        while (true)
        {
            fiveWinLine_.push_back(cursor);
            const GridPosition next = {
                cursor.x + direction.x,
                cursor.y + direction.y
            };
            const auto found = fiveBoard_.find(next);
            if (found == fiveBoard_.end() || found->second != cell)
            {
                break;
            }
            cursor = next;
        }

        state_ = cell == Cell::X
            ? GameState::XWins
            : GameState::OWins;
        hasWinLine_ = true;
        return;
    }
}

void TicTacToe::PlaceFiveMove(const GridPosition& position, Cell cell)
{
    if (!IsInsideFiveBounds(position) || !IsFiveCellEmpty(position))
    {
        return;
    }

    fiveBoard_[position] = cell;
    ExpandFiveBounds(position);
    CheckFiveWin(position);
    if (state_ == GameState::Playing)
    {
        currentPlayer_ = currentPlayer_ == Player::Human ? Player::AI : Player::Human;
    }
}

std::vector<TicTacToe::GridPosition> TicTacToe::FiveCandidateMoves() const
{
    std::vector<GridPosition> candidates;
    if (fiveBoard_.empty())
    {
        candidates.push_back({0, 0});
        return candidates;
    }

    std::unordered_set<GridPosition, GridPositionHash> seen;
    for (const auto& [position, cell] : fiveBoard_)
    {
        static_cast<void>(cell);
        for (int offsetY = -2; offsetY <= 2; ++offsetY)
        {
            for (int offsetX = -2; offsetX <= 2; ++offsetX)
            {
                const GridPosition candidate = {
                    position.x + offsetX,
                    position.y + offsetY
                };
                if (IsInsideFiveBounds(candidate) &&
                    IsFiveCellEmpty(candidate) &&
                    seen.insert(candidate).second)
                {
                    candidates.push_back(candidate);
                }
            }
        }
    }
    return candidates;
}

int TicTacToe::FiveLineScore(const GridPosition& position, Cell cell) const
{
    static constexpr std::array<GridPosition, 4> directions = {{
        {1, 0}, {0, 1}, {1, 1}, {1, -1}
    }};

    int totalScore = 0;
    for (const GridPosition& direction : directions)
    {
        int count = 1;
        int openEnds = 0;
        for (int sign : {-1, 1})
        {
            GridPosition cursor = {
                position.x + direction.x * sign,
                position.y + direction.y * sign
            };
            while (true)
            {
                const auto found = fiveBoard_.find(cursor);
                if (found == fiveBoard_.end())
                {
                    if (IsInsideFiveBounds(cursor))
                    {
                        ++openEnds;
                    }
                    break;
                }
                if (found->second != cell)
                {
                    break;
                }
                ++count;
                cursor.x += direction.x * sign;
                cursor.y += direction.y * sign;
            }
        }

        if (count >= 5)
        {
            totalScore += 10000000;
        }
        else if (count == 4)
        {
            totalScore += 100000 + openEnds * 20000;
        }
        else if (count == 3)
        {
            totalScore += 10000 + openEnds * 2000;
        }
        else if (count == 2)
        {
            totalScore += 500 + openEnds * 100;
        }
        else
        {
            totalScore += openEnds * 10;
        }
    }
    return totalScore;
}

TicTacToe::GridPosition TicTacToe::BestFiveMove()
{
    const std::vector<GridPosition> candidates = FiveCandidateMoves();
    if (candidates.empty())
    {
        return {0, 0};
    }

    for (const GridPosition& candidate : candidates)
    {
        fiveBoard_[candidate] = Cell::O;
        const bool wins = IsFiveWinAt(candidate, Cell::O);
        fiveBoard_.erase(candidate);
        if (wins)
        {
            return candidate;
        }
    }

    for (const GridPosition& candidate : candidates)
    {
        fiveBoard_[candidate] = Cell::X;
        const bool wins = IsFiveWinAt(candidate, Cell::X);
        fiveBoard_.erase(candidate);
        if (wins)
        {
            return candidate;
        }
    }

    GridPosition bestMove = candidates.front();
    long long bestScore = std::numeric_limits<long long>::min();
    for (const GridPosition& candidate : candidates)
    {
        fiveBoard_[candidate] = Cell::O;
        const long long attackScore = FiveLineScore(candidate, Cell::O);
        fiveBoard_.erase(candidate);

        fiveBoard_[candidate] = Cell::X;
        const long long defenseScore = FiveLineScore(candidate, Cell::X);
        fiveBoard_.erase(candidate);

        const long long score = attackScore * 2 + defenseScore * 3;
        if (score > bestScore)
        {
            bestScore = score;
            bestMove = candidate;
        }
    }
    return bestMove;
}

Vector2 TicTacToe::FiveScreenToWorld(Vector2 screenPosition) const
{
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    return {
        fiveCameraX_ + (screenPosition.x - screenWidth * 0.5f) / fiveCellSize_,
        fiveCameraY_ + (screenPosition.y - screenHeight * 0.5f) / fiveCellSize_
    };
}

Vector2 TicTacToe::FiveWorldToScreen(const GridPosition& position) const
{
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    return {
        screenWidth * 0.5f + (static_cast<float>(position.x) - fiveCameraX_) * fiveCellSize_,
        screenHeight * 0.5f + (static_cast<float>(position.y) - fiveCameraY_) * fiveCellSize_
    };
}

TicTacToe::GridPosition TicTacToe::FiveMouseCell(Vector2 screenPosition) const
{
    const Vector2 world = FiveScreenToWorld(screenPosition);
    return {
        static_cast<int>(std::floor(world.x + 0.5f)),
        static_cast<int>(std::floor(world.y + 0.5f))
    };
}

void TicTacToe::UpdateFiveInARow()
{
    if (state_ != GameState::Playing)
    {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R))
        {
            ResetGame();
        }
        else if (IsKeyPressed(KEY_ESCAPE))
        {
            finished_ = true;
        }
        return;
    }

    const Vector2 mousePosition = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
    {
        fiveDragging_ = true;
        fiveLastMouse_ = mousePosition;
    }
    if (fiveDragging_ && IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        const Vector2 delta = {
            mousePosition.x - fiveLastMouse_.x,
            mousePosition.y - fiveLastMouse_.y
        };
        fiveCameraX_ -= delta.x / fiveCellSize_;
        fiveCameraY_ -= delta.y / fiveCellSize_;
        fiveLastMouse_ = mousePosition;
    }
    if (fiveDragging_ && IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
    {
        fiveDragging_ = false;
    }

    const float wheel = GetMouseWheelMove();
    if (wheel != 0.0f)
    {
        const Vector2 worldBefore = FiveScreenToWorld(mousePosition);
        fiveCellSize_ = std::clamp(
            fiveCellSize_ * std::pow(1.1f, wheel),
            Theme::TicFiveMinCellSize,
            Theme::TicFiveMaxCellSize);
        const Vector2 worldAfter = FiveScreenToWorld(mousePosition);
        fiveCameraX_ += worldBefore.x - worldAfter.x;
        fiveCameraY_ += worldBefore.y - worldAfter.y;
    }

    if (currentPlayer_ == Player::Human &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        !fiveDragging_)
    {
        const GridPosition position = FiveMouseCell(mousePosition);
        if (IsInsideFiveBounds(position) && IsFiveCellEmpty(position))
        {
            PlaceFiveMove(position, Cell::X);
        }
    }

    if (currentPlayer_ == Player::AI && state_ == GameState::Playing)
    {
        PlaceFiveMove(BestFiveMove(), Cell::O);
    }
}

void TicTacToe::DrawFiveInARow(const Font& font) const
{
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    const float halfWidth = screenWidth * 0.5f;
    const float halfHeight = screenHeight * 0.5f;

    const int visibleMinX = static_cast<int>(
        std::floor(fiveCameraX_ - halfWidth / fiveCellSize_)) - 1;
    const int visibleMaxX = static_cast<int>(
        std::ceil(fiveCameraX_ + halfWidth / fiveCellSize_)) + 1;
    const int visibleMinY = static_cast<int>(
        std::floor(fiveCameraY_ - halfHeight / fiveCellSize_)) - 1;
    const int visibleMaxY = static_cast<int>(
        std::ceil(fiveCameraY_ + halfHeight / fiveCellSize_)) + 1;

    const int gridMinX = std::max(visibleMinX, fiveMinX_);
    const int gridMaxX = std::min(visibleMaxX, fiveMaxX_);
    const int gridMinY = std::max(visibleMinY, fiveMinY_);
    const int gridMaxY = std::min(visibleMaxY, fiveMaxY_);

    for (int x = gridMinX; x <= gridMaxX + 1; ++x)
    {
        const float screenX = halfWidth +
            (static_cast<float>(x) - fiveCameraX_) * fiveCellSize_ -
            fiveCellSize_ * 0.5f;
        DrawLineEx(
            {screenX, halfHeight + (static_cast<float>(gridMinY) - fiveCameraY_) * fiveCellSize_ - fiveCellSize_ * 0.5f},
            {screenX, halfHeight + (static_cast<float>(gridMaxY + 1) - fiveCameraY_) * fiveCellSize_ - fiveCellSize_ * 0.5f},
            1.0f,
            Fade(Theme::Line, Theme::TicFiveGridLineAlpha));
    }
    for (int y = gridMinY; y <= gridMaxY + 1; ++y)
    {
        const float screenY = halfHeight +
            (static_cast<float>(y) - fiveCameraY_) * fiveCellSize_ -
            fiveCellSize_ * 0.5f;
        DrawLineEx(
            {halfWidth + (static_cast<float>(gridMinX) - fiveCameraX_) * fiveCellSize_ - fiveCellSize_ * 0.5f, screenY},
            {halfWidth + (static_cast<float>(gridMaxX + 1) - fiveCameraX_) * fiveCellSize_ - fiveCellSize_ * 0.5f, screenY},
            1.0f,
            Fade(Theme::Line, Theme::TicFiveGridLineAlpha));
    }

    const GridPosition hoveredCell = FiveMouseCell(GetMousePosition());
    if (state_ == GameState::Playing &&
        currentPlayer_ == Player::Human &&
        IsInsideFiveBounds(hoveredCell) &&
        IsFiveCellEmpty(hoveredCell))
    {
        const Vector2 center = FiveWorldToScreen(hoveredCell);
        DrawRectangleRounded(
            {
                center.x - fiveCellSize_ * 0.46f,
                center.y - fiveCellSize_ * 0.46f,
                fiveCellSize_ * 0.92f,
                fiveCellSize_ * 0.92f
            },
            Theme::PanelRounding,
            8,
            Fade(Theme::Accent, 0.22f));
    }

    for (const auto& [position, cell] : fiveBoard_)
    {
        const Vector2 center = FiveWorldToScreen(position);
        if (center.x < -fiveCellSize_ || center.x > screenWidth + fiveCellSize_ ||
            center.y < -fiveCellSize_ || center.y > screenHeight + fiveCellSize_)
        {
            continue;
        }

        const float inset = std::max(1.0f, fiveCellSize_ * 0.12f);
        const Rectangle cellRec = {
            center.x - fiveCellSize_ * 0.5f + inset,
            center.y - fiveCellSize_ * 0.5f + inset,
            fiveCellSize_ - inset * 2.0f,
            fiveCellSize_ - inset * 2.0f
        };
        const Color color = cell == Cell::X ? Theme::Accent : Theme::Warn;
        DrawRectangleRounded(cellRec, Theme::PanelRounding, 6, color);
        Ui::DrawTextCentered(
            font,
            cell == Cell::X ? "X" : "O",
            cellRec,
            std::max(8.0f, std::min(14.0f, fiveCellSize_ * 0.72f)),
            Theme::Background);
    }

    if (hasWinLine_ && fiveWinLine_.size() >= 2)
    {
        const Vector2 first = FiveWorldToScreen(fiveWinLine_.front());
        const Vector2 last = FiveWorldToScreen(fiveWinLine_.back());
        DrawLineEx(first, last, std::max(3.0f, fiveCellSize_ * 0.14f), Theme::Good);
    }

    Ui::DrawTextCentered(
        font,
        "FIVE-IN-A-ROW",
        {0.0f, 14.0f, screenWidth, 38.0f},
        static_cast<float>(Theme::HeadingSize),
        Theme::Accent);

    std::string status;
    Color statusColor = Theme::Text;
    if (state_ == GameState::Playing)
    {
        status = currentPlayer_ == Player::Human ? "Your turn (X)" : "AI thinking... (O)";
        statusColor = currentPlayer_ == Player::Human ? Theme::Accent : Theme::Warn;
    }
    else if (state_ == GameState::XWins)
    {
        status = "You Win!";
        statusColor = Theme::Good;
    }
    else if (state_ == GameState::OWins)
    {
        status = "AI Wins!";
        statusColor = Theme::Bad;
    }
    Ui::DrawTextCentered(
        font,
        status,
        {0.0f, 54.0f, screenWidth, 30.0f},
        static_cast<float>(Theme::BodySize),
        statusColor);

    const std::string info = "Moves: " + std::to_string(fiveBoard_.size()) +
        "   Zoom: " + std::to_string(static_cast<int>(fiveCellSize_ * 100.0f /
        Theme::TicFiveInitialCellSize)) + "%";
    Ui::DrawTextCentered(
        font,
        info,
        {0.0f, screenHeight - 76.0f, screenWidth, 28.0f},
        static_cast<float>(Theme::SmallSize),
        Theme::TextDim);

    const std::string hint = state_ == GameState::Playing
        ? "LMB: place   RMB drag: pan   Wheel: zoom   ESC: menu"
        : "ENTER/R: restart   ESC: menu";
    Ui::DrawTextCentered(
        font,
        hint,
        {0.0f, screenHeight - 42.0f, screenWidth, 30.0f},
        static_cast<float>(Theme::SmallSize),
        Theme::TextDim);
}

void TicTacToe::Update(float)
{
    if (mode_ == Mode::FiveInARow)
    {
        UpdateFiveInARow();
        return;
    }

    if (state_ != GameState::Playing)
    {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R))
        {
            ResetGame();
        }
        else if (IsKeyPressed(KEY_ESCAPE))
        {
            finished_ = true;
        }
        return;
    }

    if (currentPlayer_ == Player::Human)
    {
        const float cellSize = Theme::TicCellSize;
        const float startX = (Theme::ScreenW - cellSize * 3.0f) / 2.0f;
        for (int row = 0; row < 3; ++row)
        {
            for (int col = 0; col < 3; ++col)
            {
                const int index = row * 3 + col;
                const Rectangle cellRec = {
                    startX + col * cellSize,
                    Theme::TicBoardY + row * cellSize,
                    cellSize,
                    cellSize
                };
                if (Ui::IsButtonClicked(cellRec) && board_[index] == Cell::Empty)
                {
                    board_[index] = Cell::X;
                    CheckWin();
                    if (state_ == GameState::Playing)
                    {
                        currentPlayer_ = Player::AI;
                    }
                    return;
                }
            }
        }
    }
    else if (state_ == GameState::Playing)
    {
        int move = -1;
        switch (difficulty_)
        {
            case Difficulty::Easy:
                move = GetRandomValue(0, 99) < 80 ? RandomMove() : BestMove();
                break;
            case Difficulty::Medium:
                move = GetRandomValue(0, 99) < 50 ? RandomMove() : BestMove();
                break;
            case Difficulty::Hard:
            default:
                move = BestMove();
                break;
        }

        if (move >= 0)
        {
            board_[move] = Cell::O;
            CheckWin();
            currentPlayer_ = Player::Human;
        }
    }
}

void TicTacToe::Draw(const Font& font) const
{
    if (mode_ == Mode::FiveInARow)
    {
        DrawFiveInARow(font);
        return;
    }

    const float cellSize = Theme::TicCellSize;
    const float startX = (Theme::ScreenW - cellSize * 3.0f) / 2.0f;
    const float startY = Theme::TicBoardY;

    Ui::DrawTextCentered(
        font,
        "TIC-TAC-TOE",
        {(Theme::ScreenW - 400.0f) / 2.0f, Theme::TicTitleY, 400.0f, 50.0f},
        static_cast<float>(Theme::HeadingSize),
        Theme::Accent);

    const char* difficultyText = difficulty_ == Difficulty::Easy ? "EASY" :
        difficulty_ == Difficulty::Medium ? "MEDIUM" : "HARD";
    const Color difficultyColor = difficulty_ == Difficulty::Easy ? Theme::Good :
        difficulty_ == Difficulty::Medium ? Theme::Warn : Theme::Bad;
    Ui::DrawTextCentered(
        font,
        std::string("Difficulty: ") + difficultyText,
        {(Theme::ScreenW - 400.0f) / 2.0f, Theme::TicDifficultyY, 400.0f, 25.0f},
        static_cast<float>(Theme::SmallSize),
        difficultyColor);

    std::string status;
    Color statusColor = Theme::Text;
    if (state_ == GameState::Playing)
    {
        status = currentPlayer_ == Player::Human ? "Your turn (X)" : "AI thinking... (O)";
        statusColor = currentPlayer_ == Player::Human ? Theme::Accent : Theme::Warn;
    }
    else if (state_ == GameState::XWins)
    {
        status = "You Win!";
        statusColor = Theme::Good;
    }
    else if (state_ == GameState::OWins)
    {
        status = "AI Wins!";
        statusColor = Theme::Bad;
    }
    else
    {
        status = "Draw!";
        statusColor = Theme::TextDim;
    }
    Ui::DrawTextCentered(
        font,
        status,
        {(Theme::ScreenW - 400.0f) / 2.0f, Theme::TicStatusY, 400.0f, 30.0f},
        static_cast<float>(Theme::BodySize),
        statusColor);

    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 3; ++col)
        {
            const int index = row * 3 + col;
            const Rectangle cellRec = {
                startX + col * cellSize,
                startY + row * cellSize,
                cellSize,
                cellSize
            };
            const bool winningCell = hasWinLine_ &&
                (index == winLine_[0] || index == winLine_[1] || index == winLine_[2]);
            const Color cellBackground = winningCell
                ? Fade(Theme::Good, 0.3f)
                : Theme::Panel;

            DrawRectangleRounded(cellRec, Theme::PanelRounding, 8, cellBackground);
            DrawRectangleRoundedLinesEx(cellRec, Theme::PanelRounding, 8, 2.0f, Theme::Line);

            const Vector2 center = {
                cellRec.x + cellSize * 0.5f,
                cellRec.y + cellSize * 0.5f
            };
            if (board_[index] == Cell::X)
            {
                const float offset = cellSize * 0.35f;
                DrawLineEx(
                    {center.x - offset, center.y - offset},
                    {center.x + offset, center.y + offset},
                    10.0f,
                    Theme::Accent);
                DrawLineEx(
                    {center.x + offset, center.y - offset},
                    {center.x - offset, center.y + offset},
                    10.0f,
                    Theme::Accent);
            }
            else if (board_[index] == Cell::O)
            {
                DrawRing(
                    center,
                    cellSize * 0.22f,
                    cellSize * 0.35f,
                    0,
                    360,
                    32,
                    Theme::Warn);
            }
        }
    }

    if (hasWinLine_)
    {
        const Vector2 first = {
            startX + (winLine_[0] % 3) * cellSize + cellSize * 0.5f,
            startY + (winLine_[0] / 3) * cellSize + cellSize * 0.5f
        };
        const Vector2 last = {
            startX + (winLine_[2] % 3) * cellSize + cellSize * 0.5f,
            startY + (winLine_[2] / 3) * cellSize + cellSize * 0.5f
        };
        DrawLineEx(first, last, Theme::TicLineThickness, Theme::Good);
    }

    if (state_ != GameState::Playing)
    {
        Ui::DrawTextCentered(
            font,
            "Press ENTER or R to play again, ESC for menu",
            {0.0f, Theme::ScreenH - 50.0f, static_cast<float>(Theme::ScreenW), 40.0f},
            static_cast<float>(Theme::SmallSize),
            Theme::TextDim);
    }
}

bool TicTacToe::IsFinished() const
{
    return finished_;
}
