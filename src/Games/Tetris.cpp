#include "Games/Tetris.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include <algorithm>
#include <chrono>
#include <string>

namespace
{
constexpr int Shapes[7][4][4] = {
    {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}
};

bool Occupied(int type, int x, int y, int rotation)
{
    if (type < 0)
    {
        return false;
    }
    const int normalized = ((rotation % 4) + 4) % 4;
    int sourceX = x;
    int sourceY = y;
    for (int turn = 0; turn < normalized; ++turn)
    {
        const int rotatedX = 3 - sourceY;
        const int rotatedY = sourceX;
        sourceX = rotatedX;
        sourceY = rotatedY;
    }
    return Shapes[type][sourceY][sourceX] != 0;
}
}

Tetris::Tetris()
    : rng_(static_cast<std::mt19937::result_type>(
          std::chrono::steady_clock::now().time_since_epoch().count()))
{
    Init();
}

void Tetris::Init()
{
    ResetGame();
}

void Tetris::ResetGame()
{
    for (auto& row : board_)
    {
        row.fill(Cell::Empty);
    }
    current_ = {RandomType(), 0, 3, 0};
    nextType_ = RandomType();
    state_ = State::Playing;
    fallTimer_ = 0.0f;
    score_ = 0;
    lines_ = 0;
    level_ = 1;
    finished_ = false;
}

Tetris::Cell Tetris::RandomType()
{
    std::uniform_int_distribution<int> distribution(0, 6);
    return static_cast<Cell>(distribution(rng_));
}

bool Tetris::IsValid(const Piece& piece) const
{
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
        {
            if (!Occupied(static_cast<int>(piece.type), x, y, piece.rotation))
            {
                continue;
            }
            const int boardX = piece.x + x;
            const int boardY = piece.y + y;
            if (boardX < 0 || boardX >= BoardWidth || boardY >= BoardHeight)
            {
                return false;
            }
            if (boardY >= 0 && board_[boardY][boardX] != Cell::Empty)
            {
                return false;
            }
        }
    }
    return true;
}

bool Tetris::TryMove(int dx, int dy)
{
    Piece candidate = current_;
    candidate.x += dx;
    candidate.y += dy;
    if (!IsValid(candidate))
    {
        return false;
    }
    current_ = candidate;
    return true;
}

void Tetris::Rotate()
{
    Piece candidate = current_;
    candidate.rotation = (candidate.rotation + 1) % 4;
    for (const int offset : {0, -1, 1, -2, 2})
    {
        candidate.x = current_.x + offset;
        if (IsValid(candidate))
        {
            current_ = candidate;
            return;
        }
    }
}

void Tetris::HardDrop()
{
    int distance = 0;
    while (TryMove(0, 1))
    {
        ++distance;
    }
    score_ += distance * 2;
    LockPiece();
}

void Tetris::LockPiece()
{
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
        {
            if (!Occupied(static_cast<int>(current_.type), x, y, current_.rotation))
            {
                continue;
            }
            const int boardX = current_.x + x;
            const int boardY = current_.y + y;
            if (boardY >= 0 && boardY < BoardHeight && boardX >= 0 && boardX < BoardWidth)
            {
                board_[boardY][boardX] = current_.type;
            }
        }
    }

    const int cleared = ClearLines();
    if (cleared > 0)
    {
        static constexpr int lineScores[] = {0, 100, 300, 500, 800};
        score_ += lineScores[cleared] * level_;
        lines_ += cleared;
        level_ = lines_ / 10 + 1;
    }
    SpawnPiece();
}

int Tetris::ClearLines()
{
    int writeRow = BoardHeight - 1;
    int cleared = 0;
    for (int readRow = BoardHeight - 1; readRow >= 0; --readRow)
    {
        const bool full = std::all_of(board_[readRow].begin(), board_[readRow].end(),
                                      [](Cell cell) { return cell != Cell::Empty; });
        if (!full)
        {
            board_[writeRow--] = board_[readRow];
        }
        else
        {
            ++cleared;
        }
    }
    while (writeRow >= 0)
    {
        board_[writeRow--].fill(Cell::Empty);
    }
    return cleared;
}

void Tetris::SpawnPiece()
{
    current_ = {nextType_, 0, 3, 0};
    nextType_ = RandomType();
    if (!IsValid(current_))
    {
        state_ = State::GameOver;
    }
}

float Tetris::FallInterval() const
{
    return std::max(0.08f, 0.8f - static_cast<float>(level_ - 1) * 0.06f);
}

void Tetris::Update(float dt)
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        finished_ = true;
        return;
    }

    if (state_ == State::GameOver)
    {
        if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER))
        {
            ResetGame();
        }
        else if (Ui::IsButtonClicked(RestartButtonRect()))
        {
            ResetGame();
        }
        else if (Ui::IsButtonClicked(GameOverMenuButtonRect()))
        {
            finished_ = true;
        }
        return;
    }

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) TryMove(-1, 0);
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) TryMove(1, 0);
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) Rotate();
    if (IsKeyPressed(KEY_SPACE))
    {
        HardDrop();
        return;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        if (TryMove(0, 1))
        {
            score_ += 1;
        }
        else
        {
            LockPiece();
        }
        return;
    }

    fallTimer_ += std::min(dt, 0.25f);
    while (fallTimer_ >= FallInterval() && state_ == State::Playing)
    {
        fallTimer_ -= FallInterval();
        if (!TryMove(0, 1))
        {
            LockPiece();
        }
    }

    if (Ui::IsButtonClicked(MenuButtonRect()))
    {
        finished_ = true;
    }
}

Rectangle Tetris::BoardRect() const
{
    const float width = static_cast<float>(BoardWidth * Theme::TetrisCellSize);
    const float height = static_cast<float>(BoardHeight * Theme::TetrisCellSize);
    return {static_cast<float>(Theme::TetrisBoardX), static_cast<float>(Theme::TetrisBoardY), width, height};
}

Rectangle Tetris::MenuButtonRect() const
{
    return {Theme::TetrisMenuX, Theme::TetrisMenuY, Theme::TetrisMenuW, Theme::TetrisMenuH};
}

Rectangle Tetris::RestartButtonRect() const
{
    return {Theme::TetrisButtonX, Theme::TetrisRestartY, Theme::OverlayButtonW, Theme::OverlayButtonH};
}

Rectangle Tetris::GameOverMenuButtonRect() const
{
    return {Theme::TetrisButtonX, Theme::TetrisMenuOverlayY, Theme::OverlayButtonW, Theme::OverlayButtonH};
}

Color Tetris::PieceColor(Cell type)
{
    static constexpr Color colors[] = {
        Theme::TetrisI, Theme::TetrisO, Theme::TetrisT,
        Theme::TetrisS, Theme::TetrisZ, Theme::TetrisJ, Theme::TetrisL
    };
    if (type == Cell::Empty)
    {
        return Theme::TextDim;
    }
    return colors[static_cast<int>(type)];
}

void Tetris::DrawPiece(const Piece& piece, Rectangle board, Color color, bool ghost)
{
    Color blockColor = ghost ? Fade(color, 0.25f) : color;
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
        {
            if (!Occupied(static_cast<int>(piece.type), x, y, piece.rotation))
            {
                continue;
            }
            const int boardX = piece.x + x;
            const int boardY = piece.y + y;
            if (boardY < 0)
            {
                continue;
            }
            const Rectangle block = {board.x + boardX * Theme::TetrisCellSize + Theme::TetrisBlockInset,
                                     board.y + boardY * Theme::TetrisCellSize + Theme::TetrisBlockInset,
                                     Theme::TetrisCellSize - 2.0f * Theme::TetrisBlockInset,
                                     Theme::TetrisCellSize - 2.0f * Theme::TetrisBlockInset};
            DrawRectangleRounded(block, Theme::TetrisBlockRounding, 4, blockColor);
            if (!ghost)
            {
                DrawLineEx({block.x + 2.0f, block.y + 2.0f}, {block.x + block.width - 2.0f, block.y + 2.0f}, 2.0f,
                           Fade(WHITE, 0.25f));
            }
        }
    }
}

void Tetris::Draw(const Font& font) const
{
    const Rectangle board = BoardRect();
    Ui::DrawTextCentered(font, "TETRIS", {0.0f, 18.0f, static_cast<float>(Theme::ScreenW), 34.0f},
                         static_cast<float>(Theme::HeadingSize), Theme::Accent);
    DrawRectangleRounded(board, Theme::PanelRounding, 8, Theme::Panel);
    for (int y = 0; y < BoardHeight; ++y)
    {
        for (int x = 0; x < BoardWidth; ++x)
        {
            DrawRectangleLines(static_cast<int>(board.x + x * Theme::TetrisCellSize),
                               static_cast<int>(board.y + y * Theme::TetrisCellSize),
                               Theme::TetrisCellSize, Theme::TetrisCellSize, Fade(Theme::Line, 0.45f));
            if (board_[y][x] != Cell::Empty)
            {
                const Rectangle block = {board.x + x * Theme::TetrisCellSize + Theme::TetrisBlockInset,
                                         board.y + y * Theme::TetrisCellSize + Theme::TetrisBlockInset,
                                         Theme::TetrisCellSize - 2.0f * Theme::TetrisBlockInset,
                                         Theme::TetrisCellSize - 2.0f * Theme::TetrisBlockInset};
                DrawRectangleRounded(block, Theme::TetrisBlockRounding, 4, PieceColor(board_[y][x]));
            }
        }
    }

    Piece ghost = current_;
    while (IsValid(Piece{ghost.type, ghost.rotation, ghost.x, ghost.y + 1}))
    {
        ++ghost.y;
    }
    DrawPiece(ghost, board, PieceColor(ghost.type), true);
    DrawPiece(current_, board, PieceColor(current_.type), false);

    const Rectangle side = {static_cast<float>(Theme::TetrisSideX), static_cast<float>(Theme::TetrisSideY),
                            static_cast<float>(Theme::TetrisSideW), static_cast<float>(Theme::TetrisSideH)};
    Ui::DrawPanel(side);
    Ui::DrawTextCentered(font, "NEXT", {side.x + 20.0f, side.y + 20.0f, side.width - 40.0f, 30.0f},
                         static_cast<float>(Theme::BodySize), Theme::Text);
    Piece preview = {nextType_, 0, 0, 0};
    DrawPiece(preview, {side.x + 148.0f, side.y + 58.0f, 96.0f, 96.0f}, PieceColor(nextType_), false);
    Ui::DrawTextCentered(font, "Score: " + std::to_string(score_), {side.x + 20.0f, side.y + 182.0f, side.width - 40.0f, 30.0f},
                         static_cast<float>(Theme::BodySize), Theme::Text);
    Ui::DrawTextCentered(font, "Level: " + std::to_string(level_), {side.x + 20.0f, side.y + 222.0f, side.width - 40.0f, 30.0f},
                         static_cast<float>(Theme::BodySize), Theme::Text);
    Ui::DrawTextCentered(font, "Lines: " + std::to_string(lines_), {side.x + 20.0f, side.y + 262.0f, side.width - 40.0f, 30.0f},
                         static_cast<float>(Theme::BodySize), Theme::Text);

    if (state_ == State::GameOver)
    {
        Ui::DrawOverlay(font, "GAME OVER", "Score: " + std::to_string(score_));
        Ui::Button(font, RestartButtonRect(), "RESTART (R / ENTER)");
        Ui::Button(font, GameOverMenuButtonRect(), "MAIN MENU");
    }
    else
    {
        Ui::Button(font, MenuButtonRect(), "MAIN MENU");
        Ui::DrawTextCentered(font, "Arrows / WASD: move + rotate   SPACE: drop", {0.0f, Theme::TetrisHintY, static_cast<float>(Theme::ScreenW), 40.0f},
                             static_cast<float>(Theme::SmallSize), Theme::TextDim);
    }
}

bool Tetris::IsFinished() const
{
    return finished_;
}
