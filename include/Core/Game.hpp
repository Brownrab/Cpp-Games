#pragma once
#include <raylib.h>

class Game {
public:
    virtual ~Game() = default;
    virtual void Init() = 0;
    virtual void Update(float dt) = 0;
    virtual void Draw(const Font& font) const = 0;
    virtual bool IsFinished() const = 0; // returns true if user wants to return to Main Menu
};
