#include "framework.h"
#include "Deck.h"

Deck::Deck()
    : m_currentIndex(0)
{
    Init();
}

Deck::~Deck()
{
}

void Deck::Init()
{
    m_cards.clear();
    m_currentIndex = 0;

    CardSuit suits[] = { SUIT_SPADE, SUIT_HEART, SUIT_CLUB, SUIT_DIAMOND };
    CardValue values[] = { VALUE_3, VALUE_4, VALUE_5, VALUE_6, VALUE_7, VALUE_8, VALUE_9,
                            VALUE_10, VALUE_J, VALUE_Q, VALUE_K, VALUE_A, VALUE_2 };

    for (int s = 0; s < 4; s++)
    {
        for (int v = 0; v < 13; v++)
        {
            m_cards.push_back(Card(suits[s], values[v]));
        }
    }

    m_cards.push_back(Card(SUIT_SMALL_JOKER, VALUE_SMALL_JOKER));
    m_cards.push_back(Card(SUIT_BIG_JOKER, VALUE_BIG_JOKER));
}

void Deck::Shuffle()
{
    std::mt19937 rng((unsigned int)time(nullptr));
    std::shuffle(m_cards.begin(), m_cards.end(), rng);
    m_currentIndex = 0;
}

Card Deck::DealCard()
{
    if (m_currentIndex < (int)m_cards.size())
    {
        return m_cards[m_currentIndex++];
    }
    return Card();
}
