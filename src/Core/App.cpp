#include "Core/App.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include "Games/GuessNumber.hpp"
#include "Games/Hangman.hpp"
#include "Games/Snake.hpp"
#include "Games/Tetris.hpp"
#include "Games/TicTacToe.hpp"
#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstdlib>

App::App()
    : state_(AppState::MainMenu), currentGameId_(0), running_(true),
      ticTacToeDifficulty_(TicTacToe::Difficulty::Hard),
      guessNumberL_(1), guessNumberR_(100),
      inputGuessNumberL_(false), inputGuessNumberR_(false) {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(Theme::ScreenW, Theme::ScreenH, "Raylib Arcade Collection");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    font_ = LoadFontEx("assets/font.ttf", 64, nullptr, 0);
    if (font_.texture.id == 0) {
        font_ = GetFontDefault();
    } else {
        SetTextureFilter(font_.texture, TEXTURE_FILTER_BILINEAR);
    }
}

App::~App() {
    if (font_.texture.id != GetFontDefault().texture.id) {
        UnloadFont(font_);
    }
    CloseWindow();
}

void App::Run() {
    while (running_ && !WindowShouldClose()) {
        float dt = GetFrameTime();
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);

        if (state_ == AppState::Playing && IsKeyPressed(KEY_ESCAPE)) {
            state_ = AppState::MainMenu;
            currentGame_.reset();
        }

        // Update
        if (state_ == AppState::MainMenu) {
            UpdateMainMenu();
        } else if (state_ == AppState::SelectDifficulty) {
            UpdateTicTacToeDifficulty();
        } else if (state_ == AppState::SelectRange) {
            UpdateGuessNumberRange();
        } else if (state_ == AppState::Playing && currentGame_) {
            currentGame_->Update(dt);
            if (currentGame_->IsFinished()) {
                state_ = AppState::MainMenu;
                currentGame_.reset();
            }
        }

        // Draw
        BeginDrawing();
        ClearBackground(Theme::Background);

        if (state_ == AppState::MainMenu) {
            DrawMainMenu();
        } else if (state_ == AppState::SelectDifficulty) {
            DrawTicTacToeDifficulty();  // Full screen draw (includes overlay)
        } else if (state_ == AppState::SelectRange) {
            DrawGuessNumberRange();  // Full screen draw
        } else if (state_ == AppState::Playing && currentGame_) {
            currentGame_->Draw(font_);
        }

        EndDrawing();
    }
}

void App::UpdateMainMenu() {
    const float btnWidth = Theme::MenuButtonW;
    const float btnHeight = Theme::MenuButtonH;
    const float btnX = Theme::MenuButtonX;
    const float startY = Theme::MenuStartY;
    const float gap = Theme::MenuButtonGap;

    for (int i = 0; i < 5; ++i) {
        Rectangle rec = {btnX, startY + i * (btnHeight + gap), btnWidth, btnHeight};
        if (Ui::IsButtonClicked(rec)) {
            if (i == 0) {
                state_ = AppState::SelectRange;
                inputBufferL_ = std::to_string(guessNumberL_);
                inputBufferR_ = std::to_string(guessNumberR_);
                SetRangeInputFocus(true);
            } else if (i == 1) {
                state_ = AppState::SelectDifficulty;
            } else if (i >= 2) {
                StartGame(i + 1);
            }
            return;
        }
    }

    Rectangle exitRec = {btnX, startY + 5 * (btnHeight + gap) + 12.0f, btnWidth, btnHeight};
    if (Ui::IsButtonClicked(exitRec)) {
        running_ = false;
    }
}

void App::UpdateTicTacToeDifficulty() {
    const float btnWidth = Theme::DifficultyButtonW;
    const float btnHeight = Theme::DifficultyButtonH;
    const float btnX = Theme::DifficultyButtonX;
    const float startY = Theme::DifficultyStartY;
    const float rowHeight = Theme::DifficultyRowH;

    for (int i = 0; i < 3; ++i) {
        Rectangle rec = {btnX, startY + i * rowHeight, btnWidth, btnHeight};
        if (Ui::IsButtonClicked(rec)) {
            ticTacToeDifficulty_ = (TicTacToe::Difficulty)i;
            StartGame(2);
            return;
        }
    }

    Rectangle backRec = {btnX, startY + 3.0f * rowHeight + 4.0f, btnWidth, btnHeight};
    if (Ui::IsButtonClicked(backRec)) {
        state_ = AppState::MainMenu;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = AppState::MainMenu;
    }
}

void App::DrawTicTacToeDifficulty() const {
    DrawRectangle(0, 0, Theme::ScreenW, Theme::ScreenH, Fade(BLACK, 0.7f));

    const float panelW = Theme::DifficultyPanelW;
    const float panelH = Theme::DifficultyPanelH;
    Rectangle box = {(Theme::ScreenW - panelW) / 2.0f, Theme::DifficultyPanelY, panelW, panelH};
    Ui::DrawPanel(box);

    Rectangle titleArea = {box.x + 16, box.y + 20, box.width - 32, 36};
    Ui::DrawTextCentered(font_, "SELECT DIFFICULTY", titleArea, (float)Theme::HeadingSize, Theme::Accent);

    Rectangle subArea = {box.x + 16, box.y + 58, box.width - 32, 26};
    Ui::DrawTextCentered(font_, "Choose AI difficulty", subArea, (float)Theme::SmallSize, Theme::TextDim);

    const float btnWidth = Theme::DifficultyButtonW;
    const float btnHeight = Theme::DifficultyButtonH;
    const float btnX = Theme::DifficultyButtonX;
    const float startY = Theme::DifficultyStartY;
    const float rowHeight = Theme::DifficultyRowH;

    const char* diffNames[3] = {"Easy", "Medium", "Hard"};
    const char* diffDesc[3] = {
        "Random moves (80%)",
        "Balanced (50% random)",
        "Unbeatable (Minimax)"
    };
    Color diffColors[3] = {Theme::Good, Theme::Warn, Theme::Bad};

    for (int i = 0; i < 3; ++i) {
        Rectangle rec = {btnX, startY + i * rowHeight, btnWidth, btnHeight};
        Ui::Button(font_, rec, diffNames[i], diffColors[i]);
        Rectangle descRec = {btnX, rec.y + btnHeight + 2.0f, btnWidth, 20.0f};
        Ui::DrawTextCentered(font_, diffDesc[i], descRec, (float)Theme::SmallSize, Theme::TextDim);
    }

    Rectangle backRec = {btnX, startY + 3.0f * rowHeight + 4.0f, btnWidth, btnHeight};
    Ui::Button(font_, backRec, "Back", Theme::TextDim);
}

void App::UpdateGuessNumberRange() {
    const Vector2 mousePos = GetMousePosition();

    const float inputW = Theme::RangeInputW;
    const float inputH = Theme::RangeInputH;
    const float inputX = Theme::RangeInputX;
    const float startY = Theme::RangeInputStartY;
    const float gap = Theme::RangeInputGap;

    Rectangle leftRec = {inputX, startY, inputW, inputH};
    Rectangle rightRec = {inputX, startY + inputH + gap, inputW, inputH};

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mousePos, leftRec)) {
            inputGuessNumberL_ = true;
            inputGuessNumberR_ = false;
        } else if (CheckCollisionPointRec(mousePos, rightRec)) {
            inputGuessNumberL_ = false;
            inputGuessNumberR_ = true;
        } else {
            inputGuessNumberL_ = false;
            inputGuessNumberR_ = false;
        }
    }

    int key = GetCharPressed();
    while (key > 0) {
        if (key >= '0' && key <= '9') {
            if (inputGuessNumberL_ && inputBufferL_.length() < 19) {
                inputBufferL_ += (char)key;
            } else if (inputGuessNumberR_ && inputBufferR_.length() < 19) {
                inputBufferR_ += (char)key;
            }
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
        if (inputGuessNumberL_ && !inputBufferL_.empty()) inputBufferL_.pop_back();
        else if (inputGuessNumberR_ && !inputBufferR_.empty()) inputBufferR_.pop_back();
    }

    if (IsKeyPressed(KEY_TAB)) {
        SetRangeInputFocus(inputGuessNumberR_);
    }

    if (IsKeyPressed(KEY_ENTER)) {
        TryStartGuessNumber();
    }

    Rectangle startRec = {inputX, Theme::RangeButtonY, inputW, inputH};
    if (Ui::IsButtonClicked(startRec)) {
        TryStartGuessNumber();
    }

    Rectangle cancelRec = {inputX, Theme::RangeCancelY, inputW, inputH};
    if (Ui::IsButtonClicked(cancelRec)) {
        state_ = AppState::MainMenu;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = AppState::MainMenu;
    }
}

void App::DrawGuessNumberRange() const {
    DrawRectangle(0, 0, Theme::ScreenW, Theme::ScreenH, Fade(BLACK, 0.7f));

    const float panelW = Theme::RangePanelW;
    const float panelH = Theme::RangePanelH;
    const float panelY = Theme::RangePanelY;
    Rectangle box = {(Theme::ScreenW - panelW) / 2.0f, panelY, panelW, panelH};
    Ui::DrawPanel(box);

    Rectangle titleArea = {box.x + 16, box.y + 20, box.width - 32, 36};
    Ui::DrawTextCentered(font_, "SET RANGE", titleArea, (float)Theme::HeadingSize, Theme::Accent);

    Rectangle subArea = {box.x + 16, box.y + 58, box.width - 32, 26};
    Ui::DrawTextCentered(font_, "Enter range [L, R] for Guess the Number", subArea, (float)Theme::SmallSize, Theme::TextDim);

    const float inputW = Theme::RangeInputW;
    const float inputH = Theme::RangeInputH;
    const float inputX = Theme::RangeInputX;
    const float startY = Theme::RangeInputStartY;
    const float gap = Theme::RangeInputGap;

    Rectangle leftRec = {inputX, startY, inputW, inputH};
    Rectangle rightRec = {inputX, startY + inputH + gap, inputW, inputH};

    Color leftBg = Theme::Panel;
    Color leftOutline = inputGuessNumberL_ ? Theme::Accent : Theme::Line;
    if (inputGuessNumberL_) SetMouseCursor(MOUSE_CURSOR_IBEAM);
    DrawRectangleRounded(leftRec, Theme::PanelRounding, 8, leftBg);
    DrawRectangleRoundedLinesEx(leftRec, Theme::PanelRounding, 8, 2.0f, leftOutline);
    
    Rectangle leftLabel = {box.x + 16, leftRec.y - 25, box.width - 32, 20};
    Ui::DrawTextCentered(font_, "L (min)", leftLabel, (float)Theme::SmallSize, Theme::TextDim);
    Ui::DrawTextCentered(font_, inputBufferL_.empty() ? "1" : inputBufferL_, leftRec, (float)Theme::HeadingSize, Theme::Text);

    Color rightBg = Theme::Panel;
    Color rightOutline = inputGuessNumberR_ ? Theme::Accent : Theme::Line;
    if (inputGuessNumberR_) SetMouseCursor(MOUSE_CURSOR_IBEAM);
    DrawRectangleRounded(rightRec, Theme::PanelRounding, 8, rightBg);
    DrawRectangleRoundedLinesEx(rightRec, Theme::PanelRounding, 8, 2.0f, rightOutline);
    
    Rectangle rightLabel = {box.x + 16, rightRec.y - 25, box.width - 32, 20};
    Ui::DrawTextCentered(font_, "R (max, <= 1e18)", rightLabel, (float)Theme::SmallSize, Theme::TextDim);
    Ui::DrawTextCentered(font_, inputBufferR_.empty() ? "100" : inputBufferR_, rightRec, (float)Theme::HeadingSize, Theme::Text);

    Rectangle startRec = {inputX, Theme::RangeButtonY, inputW, inputH};
    Ui::Button(font_, startRec, "Start Game", Theme::Accent);

    Rectangle cancelRec = {inputX, Theme::RangeCancelY, inputW, inputH};
    Ui::Button(font_, cancelRec, "Cancel", Theme::TextDim);
}

void App::SetRangeInputFocus(bool left)
{
    inputGuessNumberL_ = left;
    inputGuessNumberR_ = !left;
}

bool App::TryStartGuessNumber()
{
    auto parseRangeValue = [](const std::string& text, long long fallback, long long& value) {
        if (text.empty()) {
            value = fallback;
            return true;
        }
        char* end = nullptr;
        errno = 0;
        const long long parsed = std::strtoll(text.c_str(), &end, 10);
        if (errno == ERANGE || end == text.c_str() || *end != '\0') {
            return false;
        }
        value = parsed;
        return true;
    };

    long long left = 0;
    long long right = 0;
    if (!parseRangeValue(inputBufferL_, 1, left) || !parseRangeValue(inputBufferR_, 100, right) ||
        left < 1 || left >= right || right > 1000000000000000000LL) {
        return false;
    }
    guessNumberL_ = left;
    guessNumberR_ = right;
    StartGame(1);
    return true;
}

void App::StartGame(int id)
{
    currentGameId_ = id;
    switch (id) {
        case 1:
            currentGame_ = std::make_unique<GuessNumber>(guessNumberL_, guessNumberR_);
            break;
        case 2:
            currentGame_ = std::make_unique<TicTacToe>(ticTacToeDifficulty_);
            break;
        case 3:
            currentGame_ = std::make_unique<Hangman>();
            break;
        case 4:
            currentGame_ = std::make_unique<Snake>();
            break;
        case 5:
            currentGame_ = std::make_unique<Tetris>();
            break;
        default:
            currentGame_.reset();
            break;
    }
    if (currentGame_) {
        state_ = AppState::Playing;
    }
}

void App::DrawMainMenu() const {
    Rectangle titleArea = {(Theme::ScreenW - 700) / 2.0f, 42, 700, 58};
    Ui::DrawTextCentered(font_, "RAYLIB ARCADE", titleArea, (float)Theme::TitleSize, Theme::Accent);

    Rectangle subtitleArea = {(Theme::ScreenW - 700) / 2.0f, 106, 700, 30};
    Ui::DrawTextCentered(font_, "Select a game to play", subtitleArea, (float)Theme::SmallSize, Theme::TextDim);

    const char* gameNames[5] = {
        "Level 1: Guess the Number",
        "Level 2: Tic-Tac-Toe",
        "Level 3: Hangman",
        "Level 4: Real-Time Snake",
        "Level 5: Tetris"
    };

    const float btnWidth = Theme::MenuButtonW;
    const float btnHeight = Theme::MenuButtonH;
    const float btnX = Theme::MenuButtonX;
    const float startY = Theme::MenuStartY;
    const float gap = Theme::MenuButtonGap;

    for (int i = 0; i < 5; ++i) {
        Rectangle rec = {btnX, startY + i * (btnHeight + gap), btnWidth, btnHeight};
        Ui::Button(font_, rec, gameNames[i]);
    }

    Rectangle exitRec = {btnX, startY + 5 * (btnHeight + gap) + 12.0f, btnWidth, btnHeight};
    Ui::Button(font_, exitRec, "Exit Arcade", Theme::Bad);

    Rectangle hintRec = {0, Theme::ScreenH - 42, static_cast<float>(Theme::ScreenW), 30};
    Ui::DrawTextCentered(font_, "Press ESC during any game to return to main menu", hintRec, (float)Theme::SmallSize, Theme::TextDim);
}
