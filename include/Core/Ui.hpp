#pragma once
#include <raylib.h>
#include <string>
#include "Theme.hpp"

namespace Ui {
    bool Button(const Font& font, Rectangle rec, const std::string& label);
    void DrawTextCentered(const Font& font, const std::string& text, Rectangle area, float size, Color color);
    void DrawPanel(Rectangle rec);
    void DrawOverlay(const Font& font, const std::string& title, const std::string& hint);
}
