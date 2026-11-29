#pragma once

#include "Core/Game.hpp"
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

class Hangman : public Game {
public:
    explicit Hangman(const std::string& wordPath = "assets/words.txt");

    void Init() override;
    void Update(float dt) override;
    void Draw(const Font& font) const override;
    bool IsFinished() const override;

private:
    enum class State { Playing, Won, Lost };

    static constexpr int MaxMistakes = 6;

    std::string wordPath_;
    std::vector<std::string> words_;
    std::string word_;
    std::unordered_set<char> guessedLetters_;
    int mistakes_;
    State state_;
    bool finished_;
    std::mt19937 rng_;

    void LoadWords();
    void ResetRound();
    void Guess(char letter);
    bool IsWordComplete() const;
    bool IsGuessed(char letter) const;
    void DrawGallows() const;
    void DrawKeyboard(const Font& font) const;
};
