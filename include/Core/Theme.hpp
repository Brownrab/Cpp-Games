#pragma once
#include <raylib.h>

namespace Theme {
    inline constexpr int ScreenW = 1024;
    inline constexpr int ScreenH = 720;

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

    inline constexpr int TetrisBoardWidth = 10;
    inline constexpr int TetrisBoardHeight = 20;
    inline constexpr int TetrisCellSize = 24;
    inline constexpr int TetrisBoardX = 160;
    inline constexpr int TetrisBoardY = 86;
    inline constexpr int TetrisSideX = 600;
    inline constexpr int TetrisSideY = 120;
    inline constexpr int TetrisSideW = 360;
    inline constexpr int TetrisSideH = 480;
    inline constexpr int TetrisButtonY = 548;
    inline constexpr int TetrisButtonX = 650;
    inline constexpr int TetrisRestartY = 360;
    inline constexpr int TetrisMenuOverlayY = 430;
    inline constexpr float TetrisBlockInset = 2.0f;
    inline constexpr float TetrisBlockRounding = 0.12f;
    inline constexpr Color TetrisI = {80, 220, 230, 255};
    inline constexpr Color TetrisO = {255, 210, 70, 255};
    inline constexpr Color TetrisT = {180, 100, 230, 255};
    inline constexpr Color TetrisS = {90, 200, 120, 255};
    inline constexpr Color TetrisZ = {240, 90, 90, 255};
    inline constexpr Color TetrisJ = {90, 140, 240, 255};
    inline constexpr Color TetrisL = {245, 150, 70, 255};

    inline constexpr float TicCellSize = 140.0f;
    inline constexpr float TicBoardY = 190.0f;
    inline constexpr float TicTitleY = 42.0f;
    inline constexpr float TicDifficultyY = 94.0f;
    inline constexpr float TicStatusY = 130.0f;
    inline constexpr float TicLineThickness = 6.0f;

    inline constexpr float HangGallowsX = 48.0f;
    inline constexpr float HangGallowsY = 120.0f;
    inline constexpr float HangGallowsW = 360.0f;
    inline constexpr float HangGallowsH = 390.0f;
    inline constexpr float HangWordX = 440.0f;
    inline constexpr float HangWordY = 120.0f;
    inline constexpr float HangWordW = 536.0f;
    inline constexpr float HangWordH = 220.0f;
    inline constexpr float HangKeyboardX = 440.0f;
    inline constexpr float HangKeyboardY = 352.0f;
    inline constexpr float HangKeyboardW = 536.0f;
    inline constexpr float HangKeyboardH = 240.0f;
    inline constexpr float HangKeyW = 44.0f;
    inline constexpr float HangKeyH = 44.0f;
    inline constexpr float HangKeyGap = 8.0f;
    inline constexpr float HangButtonY = 650.0f;
    inline constexpr float HangButtonW = 240.0f;
    inline constexpr float HangButtonH = 52.0f;
    inline constexpr float HangOverlayX = 248.0f;
    inline constexpr float HangOverlayY = 220.0f;
    inline constexpr float HangOverlayW = 528.0f;
    inline constexpr float HangOverlayH = 300.0f;

    inline constexpr int SnakeGridWidth = 28;
    inline constexpr int SnakeGridHeight = 20;
    inline constexpr int SnakeCellSize = 24;
    inline constexpr float SnakeBoardY = 132.0f;
    inline constexpr float SnakeMenuY = 620.0f;
    inline constexpr float SnakeHintY = 650.0f;
    inline constexpr float SnakeCellInset = 2.0f;
    inline constexpr float SnakeFoodInset = 5.0f;
    inline constexpr float SnakeButtonW = 120.0f;
    inline constexpr float SnakeButtonH = 40.0f;

    inline constexpr float TetrisHintY = 670.0f;
    inline constexpr float TetrisMenuX = 600.0f;
    inline constexpr float TetrisMenuY = 620.0f;
}
