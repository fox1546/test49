#pragma once
#include "Card.h"
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>

class Deck
{
public:
    Deck();
    ~Deck();

    void Init();
    void Shuffle();
    Card DealCard();
    bool IsEmpty() const { return m_cards.empty(); }
    int GetRemainingCount() const { return (int)m_cards.size(); }

private:
    std::vector<Card> m_cards;
    int m_currentIndex;
};
