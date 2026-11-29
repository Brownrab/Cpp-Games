#pragma once

#include <raylib.h>

namespace Theme
{
    inline constexpr int ScreenW = 800;
    inline constexpr int ScreenH = 600;
    inline constexpr int GuessScreenW = 1200;
    inline constexpr int GuessScreenH = 700;
    inline constexpr int GuessMaxDigits = 65;
    inline constexpr char GuessMaxValue[] =
        "10000000000000000000000000000000000000000000000000000000000000000";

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

    inline constexpr float OverlayW = 440.0f;
    inline constexpr float OverlayH = 260.0f;
    inline constexpr float OverlayX = (ScreenW - OverlayW) / 2.0f;
    inline constexpr float OverlayY = (ScreenH - OverlayH) / 2.0f;
    inline constexpr float OverlayButtonW = 260.0f;
    inline constexpr float OverlayButtonH = 42.0f;
    inline constexpr float OverlayButtonX = (ScreenW - OverlayButtonW) / 2.0f;
    inline constexpr float OverlayRestartY = OverlayY + 160.0f;
    inline constexpr float OverlayMenuY = OverlayY + 208.0f;

    inline constexpr float MenuButtonW = 360.0f;
    inline constexpr float MenuButtonH = 44.0f;
    inline constexpr float MenuButtonX = (ScreenW - MenuButtonW) / 2.0f;
    inline constexpr float MenuStartY = 150.0f;
    inline constexpr float MenuButtonGap = 8.0f;

    inline constexpr float DifficultyPanelW = 400.0f;
    inline constexpr float DifficultyPanelH = 440.0f;
    inline constexpr float DifficultyPanelY = (ScreenH - DifficultyPanelH) / 2.0f;
    inline constexpr float DifficultyButtonW = 240.0f;
    inline constexpr float DifficultyButtonH = 42.0f;
    inline constexpr float DifficultyButtonX = (ScreenW - DifficultyButtonW) / 2.0f;
    inline constexpr float DifficultyStartY = 205.0f;
    inline constexpr float DifficultyRowH = 70.0f;
    inline constexpr float TicFiveModeY = DifficultyStartY + 3.0f * DifficultyRowH + 4.0f;
    inline constexpr float TicBackY = TicFiveModeY + DifficultyButtonH + 8.0f;
    inline constexpr float TicFiveModeW = DifficultyButtonW;
    inline constexpr float TicFiveModeH = DifficultyButtonH;
    inline constexpr int TicFiveInitialRadius = 25;
    inline constexpr int TicFiveExpansionRadius = 20;
    inline constexpr float TicFiveInitialCellSize = 22.0f;
    inline constexpr float TicFiveMinCellSize = 8.0f;
    inline constexpr float TicFiveMaxCellSize = 48.0f;
    inline constexpr float TicFiveGridLineAlpha = 0.55f;

    inline constexpr float RangePanelW = 440.0f;
    inline constexpr float RangePanelH = 500.0f;
    inline constexpr float RangePanelY = (ScreenH - RangePanelH) / 2.0f;
    inline constexpr float RangeInputW = 280.0f;
    inline constexpr float RangeInputH = 52.0f;
    inline constexpr float RangeInputX = (ScreenW - RangeInputW) / 2.0f;
    inline constexpr float RangeInputStartY = RangePanelY + 128.0f;
    inline constexpr float RangeInputGap = 30.0f;
    inline constexpr float RangeButtonY = RangeInputStartY + 2.0f * (RangeInputH + RangeInputGap) + 10.0f;
    inline constexpr float RangeCancelY = RangeButtonY + RangeInputH + 14.0f;

    inline constexpr int TetrisBoardWidth = 10;
    inline constexpr int TetrisBoardHeight = 20;
    inline constexpr int TetrisCellSize = 24;
    inline constexpr int TetrisBoardX = 48;
    inline constexpr int TetrisBoardY = 72;
    inline constexpr int TetrisSideX = 360;
    inline constexpr int TetrisSideY = 72;
    inline constexpr int TetrisSideW = 392;
    inline constexpr int TetrisSideH = 480;
    inline constexpr float TetrisBlockInset = 2.0f;
    inline constexpr float TetrisBlockRounding = 0.12f;
    inline constexpr float TetrisMenuX = 476.0f;
    inline constexpr float TetrisMenuY = 496.0f;
    inline constexpr float TetrisMenuW = 160.0f;
    inline constexpr float TetrisMenuH = 40.0f;
    inline constexpr float TetrisHintY = 562.0f;
    inline constexpr float TetrisButtonX = OverlayButtonX;
    inline constexpr float TetrisRestartY = OverlayRestartY;
    inline constexpr float TetrisMenuOverlayY = OverlayMenuY;
    inline constexpr Color TetrisI = {80, 220, 230, 255};
    inline constexpr Color TetrisO = {255, 210, 70, 255};
    inline constexpr Color TetrisT = {180, 100, 230, 255};
    inline constexpr Color TetrisS = {90, 200, 120, 255};
    inline constexpr Color TetrisZ = {240, 90, 90, 255};
    inline constexpr Color TetrisJ = {90, 140, 240, 255};
    inline constexpr Color TetrisL = {245, 150, 70, 255};

    inline constexpr float TicCellSize = 116.0f;
    inline constexpr float TicBoardY = 174.0f;
    inline constexpr float TicTitleY = 24.0f;
    inline constexpr float TicDifficultyY = 70.0f;
    inline constexpr float TicStatusY = 108.0f;
    inline constexpr float TicLineThickness = 6.0f;

    inline constexpr float HangGallowsX = 32.0f;
    inline constexpr float HangGallowsY = 88.0f;
    inline constexpr float HangGallowsW = 300.0f;
    inline constexpr float HangGallowsH = 400.0f;
    inline constexpr float HangWordX = 352.0f;
    inline constexpr float HangWordY = 88.0f;
    inline constexpr float HangWordW = 416.0f;
    inline constexpr float HangWordH = 180.0f;
    inline constexpr float HangKeyboardX = 352.0f;
    inline constexpr float HangKeyboardY = 280.0f;
    inline constexpr float HangKeyboardW = 416.0f;
    inline constexpr float HangKeyboardH = 240.0f;
    inline constexpr float HangKeyW = 36.0f;
    inline constexpr float HangKeyH = 36.0f;
    inline constexpr float HangKeyGap = 6.0f;
    inline constexpr float HangKeyboardKeysH = 3.0f * HangKeyH + 2.0f * HangKeyGap;
    inline constexpr float HangKeyboardKeysY = HangKeyboardY + (HangKeyboardH - HangKeyboardKeysH) / 2.0f;
    inline constexpr float HangButtonY = 536.0f;
    inline constexpr float HangButtonW = 128.0f;
    inline constexpr float HangButtonH = 40.0f;
    inline constexpr float HangOverlayX = OverlayX;
    inline constexpr float HangOverlayY = OverlayY;
    inline constexpr float HangOverlayW = OverlayW;
    inline constexpr float HangOverlayH = OverlayH;

    inline constexpr int SnakeGridWidth = 28;
    inline constexpr int SnakeGridHeight = 20;
    inline constexpr int SnakeCellSize = 20;
    inline constexpr float SnakeBoardY = 112.0f;
    inline constexpr float SnakeMenuX = 32.0f;
    inline constexpr float SnakeMenuY = 530.0f;
    inline constexpr float SnakeHintY = 562.0f;
    inline constexpr float SnakeCellInset = 2.0f;
    inline constexpr float SnakeFoodInset = 5.0f;
    inline constexpr float SnakeButtonW = 128.0f;
    inline constexpr float SnakeButtonH = 40.0f;
}
