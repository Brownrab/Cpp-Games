#pragma once

#include "Core/Game.hpp"
#include "Core/Theme.hpp"
#include <deque>
#include <random>

class Snake final : public Game
{
public:
    Snake();

    void Init() override;
    void Update(float dt) override;
    void Draw(const Font& font) const override;
    bool IsFinished() const override;

private:
    enum class State
    {
        Playing,
        GameOver
    };

    static constexpr int GridWidth = Theme::SnakeGridWidth;
    static constexpr int GridHeight = Theme::SnakeGridHeight;
    static constexpr int CellSize = Theme::SnakeCellSize;

    std::deque<Vector2> snake_;
    Vector2 food_{};
    Vector2 direction_{};
    Vector2 bufferedDirection_{};
    State state_ = State::Playing;
    float moveTimer_ = 0.0f;
    float moveInterval_ = 0.16f;
    int score_ = 0;
    bool finished_ = false;
    std::mt19937 rng_;

    void ResetGame();
    void SetDirection(Vector2 direction);
    void Advance();
    void SpawnFood();
    bool Contains(const Vector2& cell, std::size_t count) const;
    Rectangle BoardRect() const;
    Rectangle MenuButtonRect() const;
    Rectangle RestartButtonRect() const;
    Rectangle GameOverMenuButtonRect() const;
};
