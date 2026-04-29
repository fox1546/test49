#pragma once

enum CardSuit
{
    SUIT_SPADE = 0,
    SUIT_HEART = 1,
    SUIT_CLUB = 2,
    SUIT_DIAMOND = 3,
    SUIT_SMALL_JOKER = 4,
    SUIT_BIG_JOKER = 5
};

enum CardValue
{
    VALUE_3 = 3,
    VALUE_4 = 4,
    VALUE_5 = 5,
    VALUE_6 = 6,
    VALUE_7 = 7,
    VALUE_8 = 8,
    VALUE_9 = 9,
    VALUE_10 = 10,
    VALUE_J = 11,
    VALUE_Q = 12,
    VALUE_K = 13,
    VALUE_A = 14,
    VALUE_2 = 15,
    VALUE_SMALL_JOKER = 16,
    VALUE_BIG_JOKER = 17
};

class Card
{
public:
    Card();
    Card(CardSuit suit, CardValue value);
    ~Card();

    CardSuit GetSuit() const { return m_suit; }
    CardValue GetValue() const { return m_value; }
    int GetSortValue() const;

    bool IsJoker() const { return m_suit == SUIT_SMALL_JOKER || m_suit == SUIT_BIG_JOKER; }
    bool operator<(const Card& other) const;
    bool operator==(const Card& other) const;

private:
    CardSuit m_suit;
    CardValue m_value;
};
