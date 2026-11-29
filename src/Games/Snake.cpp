#include "Games/Snake.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>

namespace
{
Vector2 Add(Vector2 left, Vector2 right)
{
    return {left.x + right.x, left.y + right.y};
}

bool SameCell(Vector2 left, Vector2 right)
{
    return left.x == right.x && left.y == right.y;
}
}

Snake::Snake()
    : rng_(static_cast<std::mt19937::result_type>(
          std::chrono::steady_clock::now().time_since_epoch().count()))
{
    Init();
}

void Snake::Init()
{
    ResetGame();
}

void Snake::ResetGame()
{
    snake_.clear();
    snake_.push_front({GridWidth / 2.0f, GridHeight / 2.0f});
    snake_.push_back({snake_.front().x - 1.0f, snake_.front().y});
    snake_.push_back({snake_.front().x - 2.0f, snake_.front().y});
    direction_ = {1.0f, 0.0f};
    bufferedDirection_ = direction_;
    moveTimer_ = 0.0f;
    moveInterval_ = 0.16f;
    score_ = 0;
    state_ = State::Playing;
    finished_ = false;
    SpawnFood();
}

void Snake::SetDirection(Vector2 direction)
{
    if (!SameCell(direction, {0.0f, 0.0f}) && !SameCell(direction, {-bufferedDirection_.x, -bufferedDirection_.y}))
    {
        bufferedDirection_ = direction;
    }
}

bool Snake::Contains(const Vector2& cell, std::size_t count) const
{
    const std::size_t limit = std::min(count, snake_.size());
    for (std::size_t i = 0; i < limit; ++i)
    {
        if (SameCell(snake_[i], cell))
        {
            return true;
        }
    }
    return false;
}

void Snake::SpawnFood()
{
    std::uniform_int_distribution<int> xDistribution(0, GridWidth - 1);
    std::uniform_int_distribution<int> yDistribution(0, GridHeight - 1);
    do
    {
        food_ = {static_cast<float>(xDistribution(rng_)), static_cast<float>(yDistribution(rng_))};
    } while (Contains(food_, snake_.size()));
}

void Snake::Advance()
{
    direction_ = bufferedDirection_;
    const Vector2 next = Add(snake_.front(), direction_);
    const bool outside = next.x < 0.0f || next.x >= static_cast<float>(GridWidth) ||
                         next.y < 0.0f || next.y >= static_cast<float>(GridHeight);
    const bool growing = SameCell(next, food_);
    const std::size_t collisionCount = growing ? snake_.size() : snake_.size() - 1;

    if (outside || Contains(next, collisionCount))
    {
        state_ = State::GameOver;
        return;
    }

    snake_.push_front(next);
    if (growing)
    {
        ++score_;
        moveInterval_ = std::max(0.07f, 0.16f - static_cast<float>(score_) * 0.004f);
        SpawnFood();
    }
    else
    {
        snake_.pop_back();
    }
}

void Snake::Update(float dt)
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        finished_ = true;
        return;
    }

    if (state_ == State::GameOver)
    {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R))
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

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) SetDirection({0.0f, -1.0f});
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) SetDirection({0.0f, 1.0f});
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) SetDirection({-1.0f, 0.0f});
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) SetDirection({1.0f, 0.0f});

    moveTimer_ += std::min(dt, 0.25f);
    while (moveTimer_ >= moveInterval_ && state_ == State::Playing)
    {
        moveTimer_ -= moveInterval_;
        Advance();
    }

    if (Ui::IsButtonClicked(MenuButtonRect()))
    {
        finished_ = true;
    }
}

Rectangle Snake::BoardRect() const
{
    const float width = static_cast<float>(GridWidth * CellSize);
    const float height = static_cast<float>(GridHeight * CellSize);
    return {(Theme::ScreenW - width) / 2.0f, Theme::SnakeBoardY, width, height};
}

Rectangle Snake::MenuButtonRect() const
{
    return {Theme::SnakeMenuX, Theme::SnakeMenuY, Theme::SnakeButtonW, Theme::SnakeButtonH};
}

Rectangle Snake::RestartButtonRect() const
{
    return {Theme::OverlayButtonX, Theme::OverlayRestartY, Theme::OverlayButtonW, Theme::OverlayButtonH};
}

Rectangle Snake::GameOverMenuButtonRect() const
{
    return {Theme::OverlayButtonX, Theme::OverlayMenuY, Theme::OverlayButtonW, Theme::OverlayButtonH};
}

void Snake::Draw(const Font& font) const
{
    const Rectangle board = BoardRect();
    Rectangle title = {0.0f, 28.0f, static_cast<float>(Theme::ScreenW), 42.0f};
    Ui::DrawTextCentered(font, "SNAKE", title, static_cast<float>(Theme::HeadingSize), Theme::Accent);

    const std::string scoreText = "Score: " + std::to_string(score_);
    const std::string speedText = "Speed: " + std::to_string(static_cast<int>(std::round(1.0f / moveInterval_))) + " tiles/s";
    Ui::DrawTextCentered(font, scoreText, {board.x, 70.0f, 180.0f, 28.0f}, static_cast<float>(Theme::SmallSize), Theme::Text);
    Ui::DrawTextCentered(font, speedText, {board.x + board.width - 180.0f, 70.0f, 180.0f, 28.0f}, static_cast<float>(Theme::SmallSize), Theme::TextDim);

    DrawRectangleRounded(board, Theme::PanelRounding, 8, Theme::Panel);
    for (int y = 0; y < GridHeight; ++y)
    {
        for (int x = 0; x < GridWidth; ++x)
        {
            if ((x + y) % 2 == 0)
            {
                DrawRectangle(static_cast<int>(board.x + x * CellSize), static_cast<int>(board.y + y * CellSize),
                              CellSize, CellSize, Fade(Theme::Line, 0.16f));
            }
        }
    }

    const Rectangle foodRect = {board.x + food_.x * CellSize + Theme::SnakeFoodInset,
                                board.y + food_.y * CellSize + Theme::SnakeFoodInset,
                                CellSize - 2.0f * Theme::SnakeFoodInset,
                                CellSize - 2.0f * Theme::SnakeFoodInset};
    DrawCircle(static_cast<int>(foodRect.x + foodRect.width / 2.0f), static_cast<int>(foodRect.y + foodRect.height / 2.0f),
               foodRect.width / 2.0f, Theme::Bad);

    for (std::size_t i = snake_.size(); i-- > 0;)
    {
        const Vector2& segment = snake_[i];
        const Rectangle segmentRect = {board.x + segment.x * CellSize + Theme::SnakeCellInset,
                                       board.y + segment.y * CellSize + Theme::SnakeCellInset,
                                       CellSize - 2.0f * Theme::SnakeCellInset,
                                       CellSize - 2.0f * Theme::SnakeCellInset};
        DrawRectangleRounded(segmentRect, 0.2f, 4, i == 0 ? Theme::Good : Fade(Theme::Good, 0.68f));
    }

    if (state_ == State::GameOver)
    {
        Ui::DrawOverlay(font, "GAME OVER", "Score: " + std::to_string(score_));
        Ui::Button(font, RestartButtonRect(), "RESTART (R / ENTER)");
        Ui::Button(font, GameOverMenuButtonRect(), "MAIN MENU");
    }
    else
    {
        Ui::Button(font, MenuButtonRect(), "MAIN MENU");
        Ui::DrawTextCentered(font, "Arrow keys / WASD to move", {160.0f, Theme::SnakeHintY, 480.0f, 28.0f},
                             static_cast<float>(Theme::SmallSize), Theme::TextDim);
    }
}

bool Snake::IsFinished() const
{
    return finished_;
}
