#pragma once
#include "Core/Game.hpp"
#include <string>
#include <random>

class GuessNumber : public Game {
public:
    GuessNumber(long long l = 1, long long r = 100);
    void Init() override;
    void Update(float dt) override;
    void Draw(const Font& font) const override;
    bool IsFinished() const override;

private:
    long long targetNumber_;
    long long rangeL_;
    long long rangeR_;
    int attempts_;
    std::string feedback_;
    std::string inputBuffer_;
    bool won_;
    bool finished_;
    std::mt19937_64 rng_;
};
