#pragma once
#include "Core/Game.hpp"
#include <array>
#include <optional>

class TicTacToe : public Game {
public:
    enum class Difficulty { Easy, Medium, Hard };

    TicTacToe(Difficulty diff = Difficulty::Hard);
    void Init() override;
    void Update(float dt) override;
    void Draw(const Font& font) const override;
    bool IsFinished() const override;
    void SetDifficulty(Difficulty diff);

private:
    enum class Cell { Empty, X, O };
    enum class Player { Human, AI };
    enum class GameState { Playing, XWins, OWins, Draw };

    std::array<Cell, 9> board_;
    Player currentPlayer_;
    GameState state_;
    std::array<int, 3> winLine_;
    bool hasWinLine_;
    bool finished_;
    bool waitingForRestart_;
    Difficulty difficulty_;

    void CheckWin();
    int Minimax(std::array<Cell, 9>& board, Player player, int depth);
    int BestMove();
    int RandomMove();
    void ResetGame();
};
