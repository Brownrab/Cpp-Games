#include "Core/Ui.hpp"
#include <algorithm>

namespace Ui {

bool IsButtonClicked(Rectangle rec) {
    return CheckCollisionPointRec(GetMousePosition(), rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool Button(const Font& font, Rectangle rec, const std::string& label, Color textColor) {
    Vector2 mousePos = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mousePos, rec);
    bool clicked = false;

    Color bgColor = Theme::Panel;
    Color outlineColor = Theme::Line;
    if (hovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        outlineColor = Theme::Accent;
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            bgColor = Theme::Accent;
            textColor = Theme::Background;
        } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            clicked = true;
        }
    }

    DrawRectangleRounded(rec, Theme::PanelRounding, 8, bgColor);
    DrawRectangleRoundedLinesEx(rec, Theme::PanelRounding, 8, 2.0f, outlineColor);

    DrawTextCentered(font, label, rec, (float)Theme::BodySize, textColor);

    return clicked;
}

void DrawTextCentered(const Font& font, const std::string& text, Rectangle area, float size, Color color) {
    if (text.empty()) return;

    float currentSize = size;
    float maxW = area.width - 16.0f; // 8px padding on each side
    if (maxW < 10.0f) maxW = area.width;

    float spacing = currentSize / 12.0f;
    Vector2 textSize = MeasureTextEx(font, text.c_str(), currentSize, spacing);

    // Auto scale down if text exceeds area width
    if (textSize.x > maxW && textSize.x > 0.0f) {
        float scale = maxW / textSize.x;
        currentSize *= scale;
        if (currentSize < 12.0f) currentSize = 12.0f;
        spacing = currentSize / 12.0f;
        textSize = MeasureTextEx(font, text.c_str(), currentSize, spacing);
    }

    float x = area.x + (area.width - textSize.x) * 0.5f;
    float y = area.y + (area.height - textSize.y) * 0.5f;
    DrawTextEx(font, text.c_str(), {x, y}, currentSize, spacing, color);
}

void DrawPanel(Rectangle rec) {
    DrawRectangleRounded(rec, Theme::PanelRounding, 8, Theme::Panel);
    DrawRectangleRoundedLinesEx(rec, Theme::PanelRounding, 8, 2.0f, Theme::Line);
}

void DrawOverlay(const Font& font, const std::string& title, const std::string& hint) {
    DrawRectangle(0, 0, Theme::ScreenW, Theme::ScreenH, Fade(BLACK, 0.75f));
    
    Rectangle box = {(Theme::ScreenW - 440) / 2.0f, (Theme::ScreenH - 220) / 2.0f, 440, 220};
    DrawPanel(box);

    Rectangle titleArea = {box.x + 16, box.y + 35, box.width - 32, 50};
    DrawTextCentered(font, title, titleArea, (float)Theme::HeadingSize, Theme::Good);

    Rectangle hintArea = {box.x + 16, box.y + 115, box.width - 32, 40};
    DrawTextCentered(font, hint, hintArea, (float)Theme::BodySize, Theme::TextDim);
}

} // namespace Ui
