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
    const float maxWidth = std::max(12.0f, area.width - 16.0f);
    const float maxHeight = std::max(12.0f, area.height - 8.0f);

    float spacing = currentSize / 12.0f;
    Vector2 textSize = MeasureTextEx(font, text.c_str(), currentSize, spacing);
    if (textSize.x > maxWidth && textSize.x > 0.0f) {
        currentSize *= maxWidth / textSize.x;
    }

    spacing = currentSize / 12.0f;
    textSize = MeasureTextEx(font, text.c_str(), currentSize, spacing);
    if (textSize.y > maxHeight && textSize.y > 0.0f) {
        currentSize *= maxHeight / textSize.y;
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

    Rectangle box = {Theme::OverlayX, Theme::OverlayY, Theme::OverlayW, Theme::OverlayH};
    DrawPanel(box);

    Rectangle titleArea = {box.x + 16, box.y + 25, box.width - 32, 50};
    DrawTextCentered(font, title, titleArea, (float)Theme::HeadingSize, Theme::Good);

    Rectangle hintArea = {box.x + 16, box.y + 103, box.width - 32, 34};
    DrawTextCentered(font, hint, hintArea, (float)Theme::BodySize, Theme::TextDim);
}

} // namespace Ui
