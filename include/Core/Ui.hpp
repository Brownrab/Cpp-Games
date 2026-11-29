#pragma once
#include <raylib.h>
#include <string>
#include "Theme.hpp"

namespace Ui {
    bool IsButtonClicked(Rectangle rec);
    bool Button(const Font& font, Rectangle rec, const std::string& label, Color textColor = Theme::Text);
    void DrawTextCentered(const Font& font, const std::string& text, Rectangle area, float size, Color color);
    void DrawTextWrappedCentered(const Font& font, const std::string& text, Rectangle area, float size, Color color);
    void DrawPanel(Rectangle rec);
    void DrawOverlay(const Font& font, const std::string& title, const std::string& hint);
}
