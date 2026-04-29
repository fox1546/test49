#pragma once
#include "Card.h"
#include <vector>
#include <algorithm>

enum CardComboType
{
    COMBO_INVALID = 0,
    COMBO_SINGLE,
    COMBO_PAIR,
    COMBO_TRIPLE,
    COMBO_TRIPLE_ONE,
    COMBO_TRIPLE_TWO,
    COMBO_STRAIGHT,
    COMBO_DOUBLE_STRAIGHT,
    COMBO_TRIPLE_STRAIGHT,
    COMBO_TRIPLE_STRAIGHT_ONE,
    COMBO_TRIPLE_STRAIGHT_TWO,
    COMBO_FOUR_TWO,
    COMBO_FOUR_TWO_PAIR,
    COMBO_BOMB,
    COMBO_ROCKET
};

class CardCombo
{
public:
    CardCombo();
    CardCombo(const std::vector<Card>& cards);
    ~CardCombo();

    bool IsValid() const { return m_type != COMBO_INVALID; }
    CardComboType GetType() const { return m_type; }
    int GetMainValue() const { return m_mainValue; }
    int GetLength() const { return (int)m_cards.size(); }
    const std::vector<Card>& GetCards() const { return m_cards; }

    bool CanBeat(const CardCombo& other) const;

    static CardComboType AnalyzeType(const std::vector<Card>& cards, int& mainValue);
    static bool IsStraight(const std::vector<int>& values, int length);
    static bool IsDoubleStraight(const std::vector<int>& values);
    static bool IsTripleStraight(const std::vector<int>& values);

private:
    void Analyze();
    static void GetValueCounts(const std::vector<Card>& cards, std::vector<int>& outValues, std::vector<int>& outCounts);
    static bool HasConsecutiveValues(const std::vector<int>& values, int start, int count);

    std::vector<Card> m_cards;
    CardComboType m_type;
    int m_mainValue;
};
