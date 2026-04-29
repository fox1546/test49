#include "framework.h"
#include "Card.h"

Card::Card()
    : m_suit(SUIT_SPADE), m_value(VALUE_3)
{
}

Card::Card(CardSuit suit, CardValue value)
    : m_suit(suit), m_value(value)
{
}

Card::~Card()
{
}

int Card::GetSortValue() const
{
    if (m_suit == SUIT_SMALL_JOKER) return 16;
    if (m_suit == SUIT_BIG_JOKER) return 17;
    return (int)m_value;
}

bool Card::operator<(const Card& other) const
{
    return GetSortValue() < other.GetSortValue();
}

bool Card::operator==(const Card& other) const
{
    return m_suit == other.m_suit && m_value == other.m_value;
}
