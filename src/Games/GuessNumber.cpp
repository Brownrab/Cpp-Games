#include "Games/GuessNumber.hpp"

#include "Core/BigNumber.hpp"
#include "Core/Theme.hpp"
#include "Core/Ui.hpp"

#include <chrono>
#include <random>
#include <string>

namespace
{
std::string MaxGuessValue()
{
    return std::string(Theme::GuessMaxValue);
}

std::string RandomBelow(const std::string& upperExclusive, std::mt19937_64& rng)
{
    const std::string upper = BigNumber::Normalize(upperExclusive);
    if (upper == "1")
    {
        return "0";
    }

    std::uniform_int_distribution<int> digitDistribution(0, 9);
    while (true)
    {
        std::string candidate;
        candidate.reserve(upper.size());
        for (std::size_t index = 0; index < upper.size(); ++index)
        {
            candidate.push_back(static_cast<char>('0' + digitDistribution(rng)));
        }

        candidate = BigNumber::Normalize(candidate);
        if (BigNumber::Compare(candidate, upper) < 0)
        {
            return candidate;
        }
    }
}

}

GuessNumber::GuessNumber(std::string l, std::string r)
    : rng_(std::chrono::steady_clock::now().time_since_epoch().count())
{
    l = BigNumber::Normalize(l);
    r = BigNumber::Normalize(r);

    if (!BigNumber::IsUnsignedDecimal(l) ||
        !BigNumber::IsUnsignedDecimal(r) ||
        BigNumber::Compare(l, "1") < 0 ||
        BigNumber::Compare(l, r) >= 0 ||
        BigNumber::Compare(r, MaxGuessValue()) > 0)
    {
        l = "1";
        r = "100";
    }

    rangeL_ = l;
    rangeR_ = r;
    Init();
}

void GuessNumber::Init()
{
    const std::string rangeSize = BigNumber::Add(
        BigNumber::Subtract(rangeR_, rangeL_),
        "1");
    const std::string offset = RandomBelow(rangeSize, rng_);

    targetNumber_ = BigNumber::Add(rangeL_, offset);
    attempts_ = 0;
    feedback_ = "Guess a number between " + rangeL_ + " and " + rangeR_;
    inputBuffer_.clear();
    won_ = false;
    finished_ = false;
}

void GuessNumber::Update(float)
{
    if (won_)
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            finished_ = true;
        }
        return;
    }

    int key = GetCharPressed();
    while (key > 0)
    {
        if (key >= '0' && key <= '9' &&
            inputBuffer_.size() < static_cast<std::size_t>(Theme::GuessMaxDigits))
        {
            inputBuffer_.push_back(static_cast<char>(key));
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !inputBuffer_.empty())
    {
        inputBuffer_.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER) && !inputBuffer_.empty())
    {
        const std::string guess = BigNumber::Normalize(inputBuffer_);
        ++attempts_;

        const int comparison = BigNumber::Compare(guess, targetNumber_);
        if (comparison < 0)
        {
            feedback_ = "Too Low!";
        }
        else if (comparison > 0)
        {
            feedback_ = "Too High!";
        }
        else
        {
            feedback_ = "Win! Correct number: " + targetNumber_;
            won_ = true;
        }
        inputBuffer_.clear();
    }
}

void GuessNumber::Draw(const Font& font) const
{
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    const float panelWidth = screenWidth - 96.0f;
    const float panelHeight = screenHeight - 96.0f;
    const Rectangle box = {
        (screenWidth - panelWidth) * 0.5f,
        (screenHeight - panelHeight) * 0.5f,
        panelWidth,
        panelHeight
    };
    Ui::DrawPanel(box);

    const Rectangle titleArea = {box.x + 24.0f, box.y + 24.0f, box.width - 48.0f, 46.0f};
    Ui::DrawTextCentered(
        font,
        "GUESS THE NUMBER",
        titleArea,
        static_cast<float>(Theme::HeadingSize),
        Theme::Accent);

    const std::string rangeText = "Range: [" + rangeL_ + ", " + rangeR_ + "]";
    const Rectangle rangeArea = {box.x + 32.0f, box.y + 78.0f, box.width - 64.0f, 42.0f};
    Ui::DrawTextWrappedCentered(font, rangeText, rangeArea, 20.0f, Theme::TextDim);

    Color feedbackColor = Theme::Text;
    if (feedback_.find("Too High") != std::string::npos ||
        feedback_.find("Too Low") != std::string::npos)
    {
        feedbackColor = Theme::Warn;
    }
    else if (feedback_.find("Win") != std::string::npos)
    {
        feedbackColor = Theme::Good;
    }
    const Rectangle feedbackArea = {box.x + 32.0f, box.y + 124.0f, box.width - 64.0f, 64.0f};
    Ui::DrawTextWrappedCentered(font, feedback_, feedbackArea, 24.0f, feedbackColor);

    const std::string attemptText = "Attempts: " + std::to_string(attempts_);
    const Rectangle attemptsArea = {box.x + 32.0f, box.y + 190.0f, box.width - 64.0f, 32.0f};
    Ui::DrawTextCentered(font, attemptText, attemptsArea, 18.0f, Theme::TextDim);

    const Rectangle inputRec = {box.x + 32.0f, box.y + 238.0f, box.width - 64.0f, 110.0f};
    Ui::DrawPanel(inputRec);
    const std::string displayText = inputBuffer_.empty() ? "_" : inputBuffer_;
    Ui::DrawTextWrappedCentered(font, displayText, inputRec, 30.0f, Theme::Accent);

    const Rectangle hintArea = {box.x + 32.0f, box.y + 372.0f, box.width - 64.0f, 44.0f};
    const std::string hint = won_
        ? "Press ENTER to return to menu"
        : "Type digits, use BACKSPACE, then press ENTER";
    Ui::DrawTextCentered(font, hint, hintArea, 18.0f, Theme::TextDim);
}

bool GuessNumber::IsFinished() const
{
    return finished_;
}
