#pragma once

#include <algorithm>
#include <cctype>
#include <string>

namespace BigNumber
{
inline std::string Normalize(const std::string& value)
{
    const auto first = value.find_first_not_of('0');
    if (first == std::string::npos)
    {
        return "0";
    }
    return value.substr(first);
}

inline bool IsUnsignedDecimal(const std::string& value)
{
    if (value.empty())
    {
        return false;
    }

    return std::all_of(value.begin(), value.end(), [](unsigned char character)
    {
        return std::isdigit(character) != 0;
    });
}

inline int Compare(const std::string& left, const std::string& right)
{
    const std::string normalizedLeft = Normalize(left);
    const std::string normalizedRight = Normalize(right);

    if (normalizedLeft.size() != normalizedRight.size())
    {
        return normalizedLeft.size() < normalizedRight.size() ? -1 : 1;
    }
    if (normalizedLeft == normalizedRight)
    {
        return 0;
    }
    return normalizedLeft < normalizedRight ? -1 : 1;
}

inline std::string Add(const std::string& left, const std::string& right)
{
    std::string result;
    std::size_t leftIndex = left.size();
    std::size_t rightIndex = right.size();
    int carry = 0;

    while (leftIndex > 0 || rightIndex > 0 || carry != 0)
    {
        int sum = carry;
        if (leftIndex > 0)
        {
            sum += left[--leftIndex] - '0';
        }
        if (rightIndex > 0)
        {
            sum += right[--rightIndex] - '0';
        }
        result.push_back(static_cast<char>('0' + sum % 10));
        carry = sum / 10;
    }

    std::reverse(result.begin(), result.end());
    return Normalize(result);
}

inline std::string Subtract(const std::string& left, const std::string& right)
{
    std::string result;
    std::size_t leftIndex = left.size();
    std::size_t rightIndex = right.size();
    int borrow = 0;

    while (leftIndex > 0)
    {
        int difference = (left[--leftIndex] - '0') - borrow;
        if (rightIndex > 0)
        {
            difference -= right[--rightIndex] - '0';
        }
        if (difference < 0)
        {
            difference += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }
        result.push_back(static_cast<char>('0' + difference));
    }

    std::reverse(result.begin(), result.end());
    return Normalize(result);
}
}
