#include "Games/Hangman.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"
#include <raylib.h>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <fstream>

namespace {

std::string UppercaseWord(const std::string& text)
{
    std::string word;
    for (unsigned char character : text) {
        if (std::isalpha(character) != 0) {
            word.push_back(static_cast<char>(std::toupper(character)));
        }
    }
    return word;
}

const std::vector<std::string>& FallbackWords()
{
    static const std::vector<std::string> words = {
        "ARCADE", "COMPUTER", "GALAXY", "KEYBOARD", "PIXEL", "RAYLIB",
        "ROCKET", "SNAKE", "TETRIS", "TREASURE", "ADVENTURE", "ALGORITHM",
        "ANIMATION", "ASTEROID", "BUTTON", "CHALLENGE", "COLLISION", "CONSOLE",
        "CREATIVE", "DIFFICULTY", "DRAGON", "DUNGEON", "ELECTRIC", "ENEMY",
        "EXPLORE", "FANTASY", "FIREWORK", "FORTRESS", "FRIENDSHIP", "GAMING",
        "HANGMAN", "HERO", "JOURNEY", "KNIGHT", "LASER", "LEVEL", "MAZE",
        "MONSTER", "MOUNTAIN", "MYSTERY", "NETWORK", "NINJA", "OCEAN", "ORBIT",
        "PENGUIN", "PUZZLE", "QUEST", "RESTART", "SCORE", "SHIELD", "SPACE",
        "SPEED", "SPRING", "STARLIGHT", "STRATEGY", "SURVIVAL", "THUNDER",
        "VICTORY", "WIZARD"
    };
    return words;
}

Rectangle KeyboardButton(int index)
{
    constexpr float buttonWidth = Theme::HangKeyW;
    constexpr float buttonHeight = Theme::HangKeyH;
    constexpr float gap = Theme::HangKeyGap;
    constexpr float keyboardX = Theme::HangKeyboardX + 10.0f;
    constexpr float keyboardY = Theme::HangKeyboardKeysY;
    constexpr int rowSizes[3] = {9, 9, 8};

    int row = 0;
    int offset = index;
    while (row < 3 && offset >= rowSizes[row]) {
        offset -= rowSizes[row];
        ++row;
    }
    const float rowWidth = rowSizes[row] * buttonWidth + (rowSizes[row] - 1) * gap;
    const float rowX = keyboardX + (Theme::HangKeyboardW - 20.0f - rowWidth) * 0.5f;
    return {rowX + offset * (buttonWidth + gap), keyboardY + row * (buttonHeight + gap),
            buttonWidth, buttonHeight};
}

Rectangle MenuButton()
{
    return {Theme::HangKeyboardX + Theme::HangKeyboardW - Theme::HangButtonW, Theme::HangButtonY,
            Theme::HangButtonW, Theme::HangButtonH};
}

Rectangle OverlayRestartButton()
{
    return {Theme::OverlayButtonX, Theme::OverlayRestartY, Theme::OverlayButtonW, Theme::OverlayButtonH};
}

Rectangle OverlayMenuButton()
{
    return {Theme::OverlayButtonX, Theme::OverlayMenuY, Theme::OverlayButtonW, Theme::OverlayButtonH};
}

} // namespace

Hangman::Hangman(const std::string& wordPath)
    : wordPath_(wordPath), mistakes_(0), state_(State::Playing), finished_(false),
      rng_(static_cast<std::mt19937::result_type>(
          std::chrono::steady_clock::now().time_since_epoch().count()))
{
    Init();
}

void Hangman::Init()
{
    LoadWords();
    ResetRound();
}

void Hangman::LoadWords()
{
    words_.clear();
    std::ifstream input(wordPath_);
    std::string line;
    while (std::getline(input, line)) {
        std::string word = UppercaseWord(line);
        if (!word.empty()) {
            words_.push_back(word);
        }
    }
    if (words_.empty()) {
        words_ = FallbackWords();
    }
}

void Hangman::ResetRound()
{
    std::uniform_int_distribution<std::size_t> distribution(0, words_.size() - 1);
    word_ = words_[distribution(rng_)];
    guessedLetters_.clear();
    mistakes_ = 0;
    state_ = State::Playing;
    finished_ = false;
}

bool Hangman::IsGuessed(char letter) const
{
    return guessedLetters_.find(letter) != guessedLetters_.end();
}

bool Hangman::IsWordComplete() const
{
    return std::all_of(word_.begin(), word_.end(), [this](char letter) {
        return IsGuessed(letter);
    });
}

void Hangman::Guess(char letter)
{
    if (state_ != State::Playing || IsGuessed(letter)) {
        return;
    }

    guessedLetters_.insert(letter);
    if (word_.find(letter) == std::string::npos) {
        ++mistakes_;
    }
    if (IsWordComplete()) {
        state_ = State::Won;
    } else if (mistakes_ >= MaxMistakes) {
        state_ = State::Lost;
    }
}

void Hangman::Update(float)
{
    if (state_ != State::Playing) {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R)) {
            ResetRound();
        } else if (IsKeyPressed(KEY_M) || IsKeyPressed(KEY_ESCAPE)) {
            finished_ = true;
        }
        if (Ui::IsButtonClicked(OverlayRestartButton())) {
            ResetRound();
        } else if (Ui::IsButtonClicked(OverlayMenuButton())) {
            finished_ = true;
        }
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_M)) {
        finished_ = true;
        return;
    }

    for (int key = KEY_A; key <= KEY_Z; ++key) {
        if (IsKeyPressed(static_cast<KeyboardKey>(key))) {
            Guess(static_cast<char>('A' + key - KEY_A));
        }
    }

    for (int index = 0; index < 26; ++index) {
        if (Ui::IsButtonClicked(KeyboardButton(index))) {
            Guess(static_cast<char>('A' + index));
            return;
        }
    }
    if (Ui::IsButtonClicked(MenuButton())) {
        finished_ = true;
    }
}

void Hangman::DrawGallows() const
{
    const Vector2 baseLeft = {72.0f, 462.0f};
    const Vector2 baseRight = {292.0f, 462.0f};
    const Vector2 poleBottom = {142.0f, 462.0f};
    const Vector2 poleTop = {142.0f, 130.0f};
    const Vector2 beamEnd = {292.0f, 130.0f};
    const Vector2 ropeEnd = {292.0f, 164.0f};

    DrawLineEx(baseLeft, baseRight, 6.0f, Theme::Line);
    DrawLineEx(poleBottom, poleTop, 6.0f, Theme::Line);
    DrawLineEx(poleTop, beamEnd, 6.0f, Theme::Line);
    DrawLineEx(beamEnd, ropeEnd, 6.0f, Theme::Line);

    const Vector2 headCenter = {292.0f, 190.0f};
    if (mistakes_ >= 1) {
        DrawCircleLines(static_cast<int>(headCenter.x), static_cast<int>(headCenter.y), 25.0f, Theme::Text);
    }
    if (mistakes_ >= 2) {
        DrawLineEx({292.0f, 215.0f}, {292.0f, 302.0f}, 6.0f, Theme::Text);
    }
    if (mistakes_ >= 3) {
        DrawLineEx({292.0f, 236.0f}, {248.0f, 276.0f}, 6.0f, Theme::Text);
    }
    if (mistakes_ >= 4) {
        DrawLineEx({292.0f, 236.0f}, {326.0f, 276.0f}, 6.0f, Theme::Text);
    }
    if (mistakes_ >= 5) {
        DrawLineEx({292.0f, 302.0f}, {250.0f, 364.0f}, 6.0f, Theme::Text);
    }
    if (mistakes_ >= 6) {
        DrawLineEx({292.0f, 302.0f}, {326.0f, 364.0f}, 6.0f, Theme::Bad);
    }
}

void Hangman::DrawKeyboard(const Font& font) const
{
    for (int index = 0; index < 26; ++index) {
        const char letter = static_cast<char>('A' + index);
        const Rectangle button = KeyboardButton(index);
        const bool used = IsGuessed(letter);
        Color fill = Theme::Panel;
        Color outline = Theme::Line;
        Color text = Theme::Text;
        if (used) {
            const bool correct = word_.find(letter) != std::string::npos;
            fill = Fade(correct ? Theme::Good : Theme::Bad, 0.25f);
            outline = correct ? Theme::Good : Theme::Bad;
            text = correct ? Theme::Good : Theme::Bad;
        } else if (state_ != State::Playing) {
            text = Theme::TextDim;
        }
        DrawRectangleRounded(button, Theme::PanelRounding, 8, fill);
        DrawRectangleRoundedLinesEx(button, Theme::PanelRounding, 8, 2.0f, outline);
        Ui::DrawTextCentered(font, std::string(1, letter), button, (float)Theme::BodySize, text);
    }
}

void Hangman::Draw(const Font& font) const
{
    Rectangle gallowsPanel = {Theme::HangGallowsX, Theme::HangGallowsY, Theme::HangGallowsW, Theme::HangGallowsH};
    Rectangle wordPanel = {Theme::HangWordX, Theme::HangWordY, Theme::HangWordW, Theme::HangWordH};
    Rectangle keyboardPanel = {Theme::HangKeyboardX, Theme::HangKeyboardY, Theme::HangKeyboardW, Theme::HangKeyboardH};
    Ui::DrawPanel(gallowsPanel);
    Ui::DrawPanel(wordPanel);
    Ui::DrawPanel(keyboardPanel);

    Ui::DrawTextCentered(font, "HANGMAN", {0.0f, 24.0f, (float)Theme::ScreenW, 48.0f},
                         (float)Theme::HeadingSize, Theme::Accent);
    Ui::DrawTextCentered(font, "Mistakes: " + std::to_string(mistakes_) + "/" + std::to_string(MaxMistakes),
                         {Theme::ScreenMargin, 56.0f, 312.0f, 30.0f}, (float)Theme::SmallSize, Theme::TextDim);
    DrawGallows();

    std::string displayWord;
    for (char letter : word_) {
        displayWord += IsGuessed(letter) ? letter : '_';
        displayWord += ' ';
    }
    Ui::DrawTextCentered(font, displayWord, {368.0f, 126.0f, 384.0f, 58.0f},
                         (float)Theme::HeadingSize, Theme::Text);

    Color statusColor = Theme::Accent;
    std::string status = "Guess a letter";
    if (state_ == State::Won) {
        status = "You win!";
        statusColor = Theme::Good;
    } else if (state_ == State::Lost) {
        status = "Answer: " + word_;
        statusColor = Theme::Bad;
    }
    Ui::DrawTextCentered(font, status, {368.0f, 190.0f, 384.0f, 42.0f},
                         (float)Theme::BodySize, statusColor);
    Ui::DrawTextCentered(font, "Click a letter or press A-Z", {368.0f, 238.0f, 384.0f, 24.0f},
                         (float)Theme::SmallSize, Theme::TextDim);
    DrawKeyboard(font);

    if (state_ == State::Playing) {
        Ui::DrawTextCentered(font, "ESC or M: menu", {Theme::ScreenMargin, Theme::HangButtonY, 312.0f, Theme::HangButtonH},
                             (float)Theme::SmallSize, Theme::TextDim);
        Ui::Button(font, MenuButton(), "MENU", Theme::TextDim);
    } else {
        DrawRectangle(0, 0, Theme::ScreenW, Theme::ScreenH, Fade(BLACK, 0.65f));
        Rectangle overlay = {Theme::HangOverlayX, Theme::HangOverlayY, Theme::HangOverlayW, Theme::HangOverlayH};
        Ui::DrawPanel(overlay);
        Ui::DrawTextCentered(font, state_ == State::Won ? "YOU WIN" : "GAME OVER",
                             {overlay.x + 16.0f, overlay.y + 22.0f, overlay.width - 32.0f, 46.0f},
                             (float)Theme::HeadingSize, state_ == State::Won ? Theme::Good : Theme::Bad);
        if (state_ == State::Lost) {
            Ui::DrawTextCentered(font, "Answer: " + word_,
                                 {overlay.x + 16.0f, overlay.y + 82.0f, overlay.width - 32.0f, 36.0f},
                                 (float)Theme::BodySize, Theme::Warn);
        } else {
            Ui::DrawTextCentered(font, "Great job!", {overlay.x + 16.0f, overlay.y + 82.0f,
                                 overlay.width - 32.0f, 36.0f}, (float)Theme::BodySize, Theme::Good);
        }
        Ui::DrawTextCentered(font, "ENTER or R to restart", {overlay.x + 16.0f, overlay.y + 130.0f,
                             overlay.width - 32.0f, 30.0f}, (float)Theme::SmallSize, Theme::TextDim);
        Ui::Button(font, OverlayRestartButton(), "RESTART", Theme::Accent);
        Ui::Button(font, OverlayMenuButton(), "MENU", Theme::TextDim);
    }
}

bool Hangman::IsFinished() const
{
    return finished_;
}
