#include "framework.h"
#include "CardCombo.h"
#include <map>

CardCombo::CardCombo()
    : m_type(COMBO_INVALID), m_mainValue(0)
{
}

CardCombo::CardCombo(const std::vector<Card>& cards)
    : m_cards(cards), m_type(COMBO_INVALID), m_mainValue(0)
{
    Analyze();
}

CardCombo::~CardCombo()
{
}

void CardCombo::Analyze()
{
    m_type = COMBO_INVALID;
    m_mainValue = 0;

    if (m_cards.empty()) return;

    m_type = AnalyzeType(m_cards, m_mainValue);
}

void CardCombo::GetValueCounts(const std::vector<Card>& cards, std::vector<int>& outValues, std::vector<int>& outCounts)
{
    std::map<int, int> valueMap;
    for (const Card& card : cards)
    {
        int val = card.GetSortValue();
        valueMap[val]++;
    }

    outValues.clear();
    outCounts.clear();
    for (auto& pair : valueMap)
    {
        outValues.push_back(pair.first);
        outCounts.push_back(pair.second);
    }
}

bool CardCombo::HasConsecutiveValues(const std::vector<int>& values, int start, int count)
{
    if (start + count > (int)values.size()) return false;
    for (int i = start; i < start + count - 1; i++)
    {
        if (values[i + 1] - values[i] != 1) return false;
    }
    return true;
}

CardComboType CardCombo::AnalyzeType(const std::vector<Card>& cards, int& mainValue)
{
    mainValue = 0;
    int count = (int)cards.size();

    if (count == 0) return COMBO_INVALID;

    std::vector<int> values;
    std::vector<int> counts;
    GetValueCounts(cards, values, counts);

    int valueCount = (int)values.size();

    if (count == 2)
    {
        bool hasSmall = false, hasBig = false;
        for (const Card& c : cards)
        {
            if (c.GetSuit() == SUIT_SMALL_JOKER) hasSmall = true;
            if (c.GetSuit() == SUIT_BIG_JOKER) hasBig = true;
        }
        if (hasSmall && hasBig)
        {
            mainValue = 17;
            return COMBO_ROCKET;
        }
    }

    if (count == 1)
    {
        mainValue = values[0];
        return COMBO_SINGLE;
    }

    if (count == 2 && valueCount == 1 && counts[0] == 2)
    {
        mainValue = values[0];
        return COMBO_PAIR;
    }

    if (count == 3 && valueCount == 1 && counts[0] == 3)
    {
        mainValue = values[0];
        return COMBO_TRIPLE;
    }

    if (count == 4)
    {
        if (valueCount == 1 && counts[0] == 4)
        {
            mainValue = values[0];
            return COMBO_BOMB;
        }
        if (valueCount == 2)
        {
            for (int i = 0; i < (int)counts.size(); i++)
            {
                if (counts[i] == 3)
                {
                    mainValue = values[i];
                    return COMBO_TRIPLE_ONE;
                }
            }
        }
    }

    if (count == 5)
    {
        if (valueCount == 2)
        {
            int tripleVal = -1;
            int pairCount = 0;
            for (int i = 0; i < (int)counts.size(); i++)
            {
                if (counts[i] == 3) tripleVal = values[i];
                if (counts[i] == 2) pairCount++;
            }
            if (tripleVal > 0 && pairCount == 1)
            {
                mainValue = tripleVal;
                return COMBO_TRIPLE_TWO;
            }
        }
    }

    if (count >= 5 && valueCount == count)
    {
        std::sort(values.begin(), values.end());
        if (values.back() < VALUE_2 && IsStraight(values, count))
        {
            mainValue = values.back();
            return COMBO_STRAIGHT;
        }
    }

    if (count >= 6 && count % 2 == 0)
    {
        if (IsDoubleStraight(values))
        {
            std::sort(values.begin(), values.end());
            mainValue = values.back();
            return COMBO_DOUBLE_STRAIGHT;
        }
    }

    if (count >= 6)
    {
        if (IsTripleStraight(values))
        {
            std::sort(values.begin(), values.end());
            mainValue = values.back();
            return COMBO_TRIPLE_STRAIGHT;
        }
    }

    if (count == 6)
    {
        for (int i = 0; i < (int)counts.size(); i++)
        {
            if (counts[i] == 4)
            {
                mainValue = values[i];
                return COMBO_FOUR_TWO;
            }
        }
    }

    if (count == 8)
    {
        int fourCount = 0;
        int pairCount = 0;
        int fourValue = 0;
        for (int i = 0; i < (int)counts.size(); i++)
        {
            if (counts[i] == 4) { fourCount++; fourValue = values[i]; }
            if (counts[i] == 2) pairCount++;
        }
        if (fourCount == 1 && pairCount == 2)
        {
            mainValue = fourValue;
            return COMBO_FOUR_TWO_PAIR;
        }
    }

    return COMBO_INVALID;
}

bool CardCombo::IsStraight(const std::vector<int>& values, int length)
{
    if ((int)values.size() != length) return false;
    std::vector<int> sorted = values;
    std::sort(sorted.begin(), sorted.end());
    for (int i = 0; i < (int)sorted.size() - 1; i++)
    {
        if (sorted[i + 1] - sorted[i] != 1) return false;
    }
    if (sorted.back() >= VALUE_2) return false;
    return true;
}

bool CardCombo::IsDoubleStraight(const std::vector<int>& values)
{
    std::map<int, int> valueMap;
    for (int v : values)
    {
        valueMap[v]++;
    }

    std::vector<int> pairValues;
    for (auto& pair : valueMap)
    {
        if (pair.second != 2) return false;
        if (pair.first >= VALUE_2) return false;
        pairValues.push_back(pair.first);
    }

    std::sort(pairValues.begin(), pairValues.end());
    for (int i = 0; i < (int)pairValues.size() - 1; i++)
    {
        if (pairValues[i + 1] - pairValues[i] != 1) return false;
    }
    return (int)pairValues.size() >= 3;
}

bool CardCombo::IsTripleStraight(const std::vector<int>& values)
{
    std::map<int, int> valueMap;
    for (int v : values)
    {
        valueMap[v]++;
    }

    std::vector<int> tripleValues;
    for (auto& pair : valueMap)
    {
        if (pair.second != 3) return false;
        if (pair.first >= VALUE_2) return false;
        tripleValues.push_back(pair.first);
    }

    std::sort(tripleValues.begin(), tripleValues.end());
    for (int i = 0; i < (int)tripleValues.size() - 1; i++)
    {
        if (tripleValues[i + 1] - tripleValues[i] != 1) return false;
    }
    return (int)tripleValues.size() >= 2;
}

bool CardCombo::CanBeat(const CardCombo& other) const
{
    if (!IsValid()) return false;
    if (!other.IsValid()) return true;

    if (m_type == COMBO_ROCKET) return true;

    if (other.m_type == COMBO_ROCKET) return false;

    if (m_type == COMBO_BOMB)
    {
        if (other.m_type != COMBO_BOMB) return true;
        return m_mainValue > other.m_mainValue;
    }

    if (other.m_type == COMBO_BOMB) return false;

    if (m_type != other.m_type) return false;
    if (GetLength() != other.GetLength()) return false;

    return m_mainValue > other.m_mainValue;
}
