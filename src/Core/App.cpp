#include "Core/App.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include "Games/GuessNumber.hpp"
#include "Games/TicTacToe.hpp"
#include <iostream>
#include <algorithm>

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
            if (currentGame_->IsFinished() || IsKeyPressed(KEY_ESCAPE)) {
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
    float btnWidth = 320.0f;
    float btnHeight = 44.0f;
    float btnX = (Theme::ScreenW - btnWidth) / 2.0f;
    float startY = 130.0f;
    float gap = 14.0f;

    Vector2 mousePos = GetMousePosition();

    for (int i = 0; i < 5; ++i) {
        Rectangle rec = {btnX, startY + i * (btnHeight + gap), btnWidth, btnHeight};
        if (CheckCollisionPointRec(mousePos, rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (i == 0) {
                state_ = AppState::SelectRange;
                inputBufferL_ = std::to_string(guessNumberL_);
                inputBufferR_ = std::to_string(guessNumberR_);
                inputGuessNumberL_ = true;
                inputGuessNumberR_ = false;
            } else if (i == 1) {
                state_ = AppState::SelectDifficulty;
            }
        }
    }

    Rectangle exitRec = {btnX, startY + 5 * (btnHeight + gap) + 12.0f, btnWidth, btnHeight};
    if (CheckCollisionPointRec(mousePos, exitRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        running_ = false;
    }
}

void App::UpdateTicTacToeDifficulty() {
    Vector2 mousePos = GetMousePosition();

    float btnWidth = 200.0f;
    float btnHeight = 40.0f;
    float btnX = (Theme::ScreenW - btnWidth) / 2.0f;
    float startY = 210.0f;
    float gap = 12.0f;

    for (int i = 0; i < 3; ++i) {
        Rectangle rec = {btnX, startY + i * (btnHeight + gap), btnWidth, btnHeight};
        if (CheckCollisionPointRec(mousePos, rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ticTacToeDifficulty_ = (TicTacToe::Difficulty)i;
            StartGame(2);
            return;
        }
    }

    Rectangle backRec = {btnX, startY + 3 * (btnHeight + gap) + 8.0f, btnWidth, btnHeight};
    if (CheckCollisionPointRec(mousePos, backRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        state_ = AppState::MainMenu;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = AppState::MainMenu;
    }
}

void App::DrawTicTacToeDifficulty() const {
    DrawRectangle(0, 0, Theme::ScreenW, Theme::ScreenH, Fade(BLACK, 0.7f));

    float panelW = 280.0f;
    float panelH = 280.0f;
    Rectangle box = {(Theme::ScreenW - panelW) / 2.0f, (Theme::ScreenH - panelH) / 2.0f, panelW, panelH};
    Ui::DrawPanel(box);

    Rectangle titleArea = {box.x + 16, box.y + 20, box.width - 32, 36};
    Ui::DrawTextCentered(font_, "SELECT DIFFICULTY", titleArea, (float)Theme::HeadingSize, Theme::Accent);

    Rectangle subArea = {box.x + 16, box.y + 58, box.width - 32, 26};
    Ui::DrawTextCentered(font_, "Choose AI difficulty", subArea, (float)Theme::SmallSize, Theme::TextDim);

    float btnWidth = 200.0f;
    float btnHeight = 40.0f;
    float btnX = (Theme::ScreenW - btnWidth) / 2.0f;
    float startY = 210.0f;
    float gap = 12.0f;

    const char* diffNames[3] = {"Easy", "Medium", "Hard"};
    const char* diffDesc[3] = {
        "Random moves (80%)",
        "Balanced (50% random)",
        "Unbeatable (Minimax)"
    };
    Color diffColors[3] = {Theme::Good, Theme::Warn, Theme::Bad};

    Vector2 mousePos = GetMousePosition();

    for (int i = 0; i < 3; ++i) {
        Rectangle rec = {btnX, startY + i * (btnHeight + gap), btnWidth, btnHeight};
        bool hovered = CheckCollisionPointRec(mousePos, rec);

        Color bgColor = Theme::Panel;
        Color outlineColor = Theme::Line;
        if (hovered) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            outlineColor = Theme::Accent;
        }

        DrawRectangleRounded(rec, Theme::PanelRounding, 8, bgColor);
        DrawRectangleRoundedLinesEx(rec, Theme::PanelRounding, 8, 2.0f, outlineColor);
        Ui::DrawTextCentered(font_, diffNames[i], rec, (float)Theme::BodySize, diffColors[i]);

        Rectangle descRec = {btnX, rec.y + btnHeight + 2, btnWidth, 16};
        Ui::DrawTextCentered(font_, diffDesc[i], descRec, (float)Theme::SmallSize, Theme::TextDim);
    }

    Rectangle backRec = {btnX, startY + 3 * (btnHeight + gap) + 8.0f, btnWidth, btnHeight};
    bool backHovered = CheckCollisionPointRec(mousePos, backRec);
    Color backBg = Theme::Panel;
    Color backOutline = Theme::Line;
    Color backText = Theme::TextDim;
    if (backHovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        backOutline = Theme::Accent;
        backText = Theme::Text;
    }
    DrawRectangleRounded(backRec, Theme::PanelRounding, 8, backBg);
    DrawRectangleRoundedLinesEx(backRec, Theme::PanelRounding, 8, 2.0f, backOutline);
    Ui::DrawTextCentered(font_, "Back", backRec, (float)Theme::BodySize, backText);
}

void App::UpdateGuessNumberRange() {
    Vector2 mousePos = GetMousePosition();

    float inputW = 180.0f;
    float inputH = 44.0f;
    float inputX = (Theme::ScreenW - inputW) / 2.0f;
    float startY = 210.0f;
    float gap = 14.0f;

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
        inputGuessNumberL_ = !inputGuessNumberL_;
        inputGuessNumberR_ = !inputGuessNumberR_;
    }

    if (IsKeyPressed(KEY_ENTER)) {
        long long l = inputBufferL_.empty() ? 1 : std::stoll(inputBufferL_);
        long long r = inputBufferR_.empty() ? 100 : std::stoll(inputBufferR_);
        if (l < r && r <= 1000000000000000000LL) {
            guessNumberL_ = l;
            guessNumberR_ = r;
            StartGame(1);
        }
    }

    Rectangle startRec = {inputX, startY + 2 * (inputH + gap) + 8.0f, inputW, inputH};
    if (CheckCollisionPointRec(mousePos, startRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        long long l = inputBufferL_.empty() ? 1 : std::stoll(inputBufferL_);
        long long r = inputBufferR_.empty() ? 100 : std::stoll(inputBufferR_);
        if (l < r && r <= 1000000000000000000LL) {
            guessNumberL_ = l;
            guessNumberR_ = r;
            StartGame(1);
        }
    }

    Rectangle cancelRec = {inputX, startY + 3 * (inputH + gap) + 8.0f, inputW, inputH};
    if (CheckCollisionPointRec(mousePos, cancelRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        state_ = AppState::MainMenu;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = AppState::MainMenu;
    }
}

void App::DrawGuessNumberRange() const {
    DrawRectangle(0, 0, Theme::ScreenW, Theme::ScreenH, Fade(BLACK, 0.7f));

    float panelW = 280.0f;
    float panelH = 320.0f;
    Rectangle box = {(Theme::ScreenW - panelW) / 2.0f, (Theme::ScreenH - panelH) / 2.0f, panelW, panelH};
    Ui::DrawPanel(box);

    Rectangle titleArea = {box.x + 16, box.y + 20, box.width - 32, 36};
    Ui::DrawTextCentered(font_, "SET RANGE", titleArea, (float)Theme::HeadingSize, Theme::Accent);

    Rectangle subArea = {box.x + 16, box.y + 58, box.width - 32, 26};
    Ui::DrawTextCentered(font_, "Enter range [L, R] for Guess the Number", subArea, (float)Theme::SmallSize, Theme::TextDim);

    float inputW = 180.0f;
    float inputH = 44.0f;
    float inputX = (Theme::ScreenW - inputW) / 2.0f;
    float startY = 210.0f;
    float gap = 14.0f;

    Rectangle leftRec = {inputX, startY, inputW, inputH};
    Rectangle rightRec = {inputX, startY + inputH + gap, inputW, inputH};

    Color leftBg = Theme::Panel;
    Color leftOutline = inputGuessNumberL_ ? Theme::Accent : Theme::Line;
    if (inputGuessNumberL_) SetMouseCursor(MOUSE_CURSOR_IBEAM);
    DrawRectangleRounded(leftRec, Theme::PanelRounding, 8, leftBg);
    DrawRectangleRoundedLinesEx(leftRec, Theme::PanelRounding, 8, 2.0f, leftOutline);
    
    Rectangle leftLabel = {box.x + 16, leftRec.y - 20, box.width - 32, 18};
    Ui::DrawTextCentered(font_, "L (min)", leftLabel, (float)Theme::SmallSize, Theme::TextDim);
    Ui::DrawTextCentered(font_, inputBufferL_.empty() ? "1" : inputBufferL_, leftRec, (float)Theme::HeadingSize, Theme::Text);

    Color rightBg = Theme::Panel;
    Color rightOutline = inputGuessNumberR_ ? Theme::Accent : Theme::Line;
    if (inputGuessNumberR_) SetMouseCursor(MOUSE_CURSOR_IBEAM);
    DrawRectangleRounded(rightRec, Theme::PanelRounding, 8, rightBg);
    DrawRectangleRoundedLinesEx(rightRec, Theme::PanelRounding, 8, 2.0f, rightOutline);
    
    Rectangle rightLabel = {box.x + 16, rightRec.y - 20, box.width - 32, 18};
    Ui::DrawTextCentered(font_, "R (max, ≤ 1e18)", rightLabel, (float)Theme::SmallSize, Theme::TextDim);
    Ui::DrawTextCentered(font_, inputBufferR_.empty() ? "100" : inputBufferR_, rightRec, (float)Theme::HeadingSize, Theme::Text);

    Vector2 mousePos = GetMousePosition();

    Rectangle startRec = {inputX, startY + 2 * (inputH + gap) + 8.0f, inputW, inputH};
    bool startHovered = CheckCollisionPointRec(mousePos, startRec);
    Color startBg = Theme::Panel;
    Color startOutline = Theme::Line;
    Color startText = Theme::Accent;
    if (startHovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        startOutline = Theme::Accent;
    }
    DrawRectangleRounded(startRec, Theme::PanelRounding, 8, startBg);
    DrawRectangleRoundedLinesEx(startRec, Theme::PanelRounding, 8, 2.0f, startOutline);
    Ui::DrawTextCentered(font_, "Start Game", startRec, (float)Theme::BodySize, startText);

    Rectangle cancelRec = {inputX, startY + 3 * (inputH + gap) + 8.0f, inputW, inputH};
    bool cancelHovered = CheckCollisionPointRec(mousePos, cancelRec);
    Color cancelBg = Theme::Panel;
    Color cancelOutline = Theme::Line;
    Color cancelText = Theme::TextDim;
    if (cancelHovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        cancelOutline = Theme::Accent;
        cancelText = Theme::Text;
    }
    DrawRectangleRounded(cancelRec, Theme::PanelRounding, 8, cancelBg);
    DrawRectangleRoundedLinesEx(cancelRec, Theme::PanelRounding, 8, 2.0f, cancelOutline);
    Ui::DrawTextCentered(font_, "Cancel", cancelRec, (float)Theme::BodySize, cancelText);
}

void App::StartGame(int id) {
    currentGameId_ = id;
    if (id == 1) {
        currentGame_ = std::make_unique<GuessNumber>(guessNumberL_, guessNumberR_);
    } else if (id == 2) {
        currentGame_ = std::make_unique<TicTacToe>(ticTacToeDifficulty_);
    } else {
        currentGame_ = nullptr;
    }
    state_ = AppState::Playing;
}

void App::DrawMainMenu() const {
    Rectangle titleArea = {(Theme::ScreenW - 600) / 2.0f, 32, 600, 50};
    Ui::DrawTextCentered(font_, "RAYLIB ARCADE", titleArea, (float)Theme::TitleSize, Theme::Accent);

    Rectangle subtitleArea = {(Theme::ScreenW - 600) / 2.0f, 85, 600, 30};
    Ui::DrawTextCentered(font_, "Select a game to play", subtitleArea, (float)Theme::SmallSize, Theme::TextDim);

    const char* gameNames[5] = {
        "Level 1: Guess the Number",
        "Level 2: Tic-Tac-Toe",
        "Level 3: Hangman (Locked)",
        "Level 4: Real-Time Snake (Locked)",
        "Level 5: Tetris (Locked)"
    };

    float btnWidth = 320.0f;
    float btnHeight = 44.0f;
    float btnX = (Theme::ScreenW - btnWidth) / 2.0f;
    float startY = 130.0f;
    float gap = 14.0f;

    Vector2 mousePos = GetMousePosition();

    for (int i = 0; i < 5; ++i) {
        Rectangle rec = {btnX, startY + i * (btnHeight + gap), btnWidth, btnHeight};
        bool hovered = CheckCollisionPointRec(mousePos, rec);
        
        Color bgColor = Theme::Panel;
        Color outlineColor = Theme::Line;
        Color textColor = (i <= 1) ? Theme::Text : Theme::TextDim;

        if (hovered) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            outlineColor = Theme::Accent;
            if (i == 0 || i == 1) textColor = Theme::Accent;
        }

        DrawRectangleRounded(rec, Theme::PanelRounding, 8, bgColor);
        DrawRectangleRoundedLinesEx(rec, Theme::PanelRounding, 8, 2.0f, outlineColor);
        Ui::DrawTextCentered(font_, gameNames[i], rec, (float)Theme::BodySize, textColor);
    }

    Rectangle exitRec = {btnX, startY + 5 * (btnHeight + gap) + 12.0f, btnWidth, btnHeight};
    bool exitHovered = CheckCollisionPointRec(mousePos, exitRec);
    Color exitBg = Theme::Panel;
    Color exitOutline = Theme::Line;
    Color exitText = Theme::Bad;

    if (exitHovered) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        exitOutline = Theme::Bad;
    }

    DrawRectangleRounded(exitRec, Theme::PanelRounding, 8, exitBg);
    DrawRectangleRoundedLinesEx(exitRec, Theme::PanelRounding, 8, 2.0f, exitOutline);
    Ui::DrawTextCentered(font_, "Exit Arcade", exitRec, (float)Theme::BodySize, exitText);

    Rectangle hintRec = {0, Theme::ScreenH - 40, Theme::ScreenW, 30};
    Ui::DrawTextCentered(font_, "Press ESC during any game to return to main menu", hintRec, (float)Theme::SmallSize, Theme::TextDim);
}
