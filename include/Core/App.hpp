#pragma once
#include <raylib.h>
#include <memory>
#include <string>
#include "Game.hpp"
#include "Games/TicTacToe.hpp"
#include "Games/GuessNumber.hpp"

enum class AppState {
    MainMenu,
    Playing,
    SelectDifficulty,
    SelectRange
};

class App {
public:
    App();
    ~App();

    void Run();

private:
    void UpdateMainMenu();
    void UpdateTicTacToeDifficulty();
    void DrawTicTacToeDifficulty() const;
    void UpdateGuessNumberRange();
    void DrawGuessNumberRange() const;
    void StartGame(int id);
    void DrawMainMenu() const;
    void SetRangeInputFocus(bool left);
    bool TryStartGuessNumber();
    void RestoreMenuWindow();

    AppState state_;
    std::unique_ptr<Game> currentGame_;
    int currentGameId_;
    Font font_;
    bool running_;
    
    // TicTacToe difficulty settings
    TicTacToe::Difficulty ticTacToeDifficulty_;
    TicTacToe::Mode ticTacToeMode_;
    
    // GuessNumber range settings
    std::string guessNumberL_;
    std::string guessNumberR_;
    bool inputGuessNumberL_;
    bool inputGuessNumberR_;
    std::string inputBufferL_;
    std::string inputBufferR_;
};
