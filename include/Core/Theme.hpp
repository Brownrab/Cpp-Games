#pragma once
#include <raylib.h>

namespace Theme {
    inline constexpr int ScreenW = 800;
    inline constexpr int ScreenH = 600;

    inline constexpr Color Background = {18, 20, 28, 255};
    inline constexpr Color Panel = {30, 34, 48, 255};
    inline constexpr Color Line = {58, 64, 84, 255};
    inline constexpr Color Text = {235, 238, 245, 255};
    inline constexpr Color TextDim = {140, 148, 170, 255};
    inline constexpr Color Accent = {90, 160, 255, 255};
    inline constexpr Color Good = {80, 200, 120, 255};
    inline constexpr Color Warn = {255, 190, 70, 255};
    inline constexpr Color Bad = {240, 90, 90, 255};

    inline constexpr int TitleSize = 48;
    inline constexpr int HeadingSize = 32;
    inline constexpr int BodySize = 24;
    inline constexpr int SmallSize = 18;

    inline constexpr int SpacingUnit = 8;
    inline constexpr int ScreenMargin = 32;
    
    inline constexpr float PanelRounding = 0.1f;
}
