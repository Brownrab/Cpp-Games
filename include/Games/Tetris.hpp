#pragma once

#include "Core/Game.hpp"
#include "Core/Theme.hpp"
#include <array>
#include <random>

class Tetris final : public Game
{
public:
    Tetris();

    void Init() override;
    void Update(float dt) override;
    void Draw(const Font& font) const override;
    bool IsFinished() const override;

private:
    enum class Cell : int
    {
        Empty = -1,
        I,
        O,
        T,
        S,
        Z,
        J,
        L
    };

    struct Piece
    {
        Cell type = Cell::I;
        int rotation = 0;
        int x = 3;
        int y = 0;
    };

    enum class State
    {
        Playing,
        GameOver
    };

    static constexpr int BoardWidth = Theme::TetrisBoardWidth;
    static constexpr int BoardHeight = Theme::TetrisBoardHeight;
    static constexpr int CellSize = Theme::TetrisCellSize;

    std::array<std::array<Cell, BoardWidth>, BoardHeight> board_{};
    Piece current_{};
    Cell nextType_ = Cell::I;
    State state_ = State::Playing;
    std::mt19937 rng_;
    float fallTimer_ = 0.0f;
    int score_ = 0;
    int lines_ = 0;
    int level_ = 1;
    bool finished_ = false;

    void ResetGame();
    Cell RandomType();
    bool IsValid(const Piece& piece) const;
    bool TryMove(int dx, int dy);
    void Rotate();
    void HardDrop();
    void LockPiece();
    int ClearLines();
    void SpawnPiece();
    float FallInterval() const;
    Rectangle BoardRect() const;
    Rectangle MenuButtonRect() const;
    Rectangle RestartButtonRect() const;
    Rectangle GameOverMenuButtonRect() const;
    static Color PieceColor(Cell type);
    static void DrawPiece(const Piece& piece, Rectangle board, Color color, bool ghost);
};
