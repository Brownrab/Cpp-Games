#pragma once
#include "Core/Game.hpp"
#include <array>
#include <optional>
#include <unordered_map>
#include <vector>

class TicTacToe : public Game {
public:
    enum class Difficulty { Easy, Medium, Hard };
    enum class Mode { Classic, FiveInARow };

    TicTacToe(Difficulty diff = Difficulty::Hard, Mode mode = Mode::Classic);
    void Init() override;
    void Update(float dt) override;
    void Draw(const Font& font) const override;
    bool IsFinished() const override;
    void SetDifficulty(Difficulty diff);
    void SetMode(Mode mode);

private:
    struct GridPosition {
        int x;
        int y;

        bool operator==(const GridPosition& other) const;
    };

    struct GridPositionHash {
        std::size_t operator()(const GridPosition& position) const;
    };

    enum class Cell { Empty, X, O };
    enum class Player { Human, AI };
    enum class GameState { Playing, XWins, OWins, Draw };

    using FiveBoard = std::unordered_map<GridPosition, Cell, GridPositionHash>;

    std::array<Cell, 9> board_;
    Player currentPlayer_;
    GameState state_;
    std::array<int, 3> winLine_;
    bool hasWinLine_;
    bool finished_;
    bool waitingForRestart_;
    Difficulty difficulty_;
    Mode mode_;

    FiveBoard fiveBoard_;
    std::vector<GridPosition> fiveWinLine_;
    int fiveMinX_;
    int fiveMaxX_;
    int fiveMinY_;
    int fiveMaxY_;
    float fiveCameraX_;
    float fiveCameraY_;
    float fiveCellSize_;
    bool fiveDragging_;
    Vector2 fiveLastMouse_;

    void CheckWin();
    void CheckFiveWin(const GridPosition& position);
    int Minimax(std::array<Cell, 9>& board, Player player, int depth);
    int BestMove();
    int RandomMove();
    void ResetGame();
    void UpdateFiveInARow();
    void DrawFiveInARow(const Font& font) const;
    void ExpandFiveBounds(const GridPosition& position);
    bool IsInsideFiveBounds(const GridPosition& position) const;
    bool IsFiveCellEmpty(const GridPosition& position) const;
    bool IsFiveWinAt(const GridPosition& position, Cell cell) const;
    std::vector<GridPosition> FiveCandidateMoves() const;
    GridPosition BestFiveMove();
    int FiveLineScore(const GridPosition& position, Cell cell) const;
    Vector2 FiveScreenToWorld(Vector2 screenPosition) const;
    Vector2 FiveWorldToScreen(const GridPosition& position) const;
    GridPosition FiveMouseCell(Vector2 screenPosition) const;
    void PlaceFiveMove(const GridPosition& position, Cell cell);
};
