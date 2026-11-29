#include "Games/GuessNumber.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include <raylib.h>
#include <chrono>
#include <cstdlib>
#include <random>

GuessNumber::GuessNumber(long long l, long long r)
    : rng_(std::chrono::steady_clock::now().time_since_epoch().count()) {
    // Ensure valid range
    if (l >= r) {
        l = 1;
        r = 100;
    }
    if (r > 1000000000000000000LL) { // 1e18
        r = 1000000000000000000LL;
    }
    rangeL_ = l;
    rangeR_ = r;
    Init();
}

void GuessNumber::Init() {
    std::uniform_int_distribution<long long> dist(rangeL_, rangeR_);
    targetNumber_ = dist(rng_);
    attempts_ = 0;
    feedback_ = "Guess a number between " + std::to_string(rangeL_) + " and " + std::to_string(rangeR_);
    inputBuffer_ = "";
    won_ = false;
    finished_ = false;
}

void GuessNumber::Update(float) {
    if (won_) {
        if (IsKeyPressed(KEY_ENTER)) finished_ = true;
        return;
    }

    int key = GetCharPressed();
    while (key > 0) {
        if (key >= '0' && key <= '9' && inputBuffer_.length() < 20) {
            inputBuffer_ += (char)key;
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !inputBuffer_.empty()) {
        inputBuffer_.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER) && !inputBuffer_.empty()) {
        char* end = nullptr;
        const long long guess = std::strtoll(inputBuffer_.c_str(), &end, 10);
        if (end == inputBuffer_.c_str() || *end != '\0') {
            inputBuffer_.clear();
            return;
        }
        attempts_++;
        if (guess < targetNumber_) feedback_ = "Too Low!";
        else if (guess > targetNumber_) feedback_ = "Too High!";
        else {
            feedback_ = "Win! Correct number: " + std::to_string(targetNumber_);
            won_ = true;
        }
        inputBuffer_ = "";
    }
}

void GuessNumber::Draw(const Font& font) const {
    // Main panel centered
    float panelW = 440.0f;
    float panelH = 320.0f;
    Rectangle box = {(Theme::ScreenW - panelW) / 2.0f, (Theme::ScreenH - panelH) / 2.0f, panelW, panelH};
    Ui::DrawPanel(box);

    // Title area
    Rectangle titleArea = {box.x + 16, box.y + 20, box.width - 32, 40};
    Ui::DrawTextCentered(font, "GUESS THE NUMBER", titleArea, (float)Theme::HeadingSize, Theme::Accent);

    // Range info
    std::string rangeText = "Range: [" + std::to_string(rangeL_) + ", " + std::to_string(rangeR_) + "]";
    Rectangle rangeArea = {box.x + 16, box.y + 60, box.width - 32, 30};
    Ui::DrawTextCentered(font, rangeText, rangeArea, (float)Theme::SmallSize, Theme::TextDim);

    // Feedback area
    Rectangle feedbackArea = {box.x + 16, box.y + 90, box.width - 32, 50};
    Color feedbackColor = Theme::Text;
    if (feedback_.find("Too High") != std::string::npos) feedbackColor = Theme::Warn;
    else if (feedback_.find("Too Low") != std::string::npos) feedbackColor = Theme::Warn;
    else if (feedback_.find("Win") != std::string::npos) feedbackColor = Theme::Good;
    Ui::DrawTextCentered(font, feedback_, feedbackArea, (float)Theme::BodySize, feedbackColor);

    // Attempts counter
    std::string attemptText = "Attempts: " + std::to_string(attempts_);
    Rectangle attemptsArea = {box.x + 16, box.y + 140, box.width - 32, 30};
    Ui::DrawTextCentered(font, attemptText, attemptsArea, (float)Theme::SmallSize, Theme::TextDim);

    // Input box
    Rectangle inputRec = {box.x + 120, box.y + 185, 200, 56};
    Ui::DrawPanel(inputRec);

    // Show cursor blink when typing
    std::string displayText = inputBuffer_.empty() ? "—" : inputBuffer_;
    Ui::DrawTextCentered(font, displayText, inputRec, (float)Theme::HeadingSize, Theme::Accent);

    // Instruction
    Rectangle hintArea = {box.x + 16, box.y + 250, box.width - 32, 30};
    if (won_) {
        Ui::DrawTextCentered(font, "Press ENTER to return to menu", hintArea, (float)Theme::SmallSize, Theme::TextDim);
    } else {
        Ui::DrawTextCentered(font, "Type number & press ENTER to guess", hintArea, (float)Theme::SmallSize, Theme::TextDim);
    }
}

bool GuessNumber::IsFinished() const {
    return finished_;
}
