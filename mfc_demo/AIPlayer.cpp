#include "framework.h"
#include "AIPlayer.h"
#include <algorithm>

AIPlayer::AIPlayer()
{
}

AIPlayer::~AIPlayer()
{
}

void AIPlayer::AnalyzeHand(std::map<int, int>& valueCount, std::map<int, std::vector<Card>>& valueCards)
{
    valueCount.clear();
    valueCards.clear();
    for (const Card& card : m_cards)
    {
        int val = card.GetSortValue();
        valueCount[val]++;
        valueCards[val].push_back(card);
    }
}

CardCombo AIPlayer::PlayCards(const CardCombo& lastCombo)
{
    if (!lastCombo.IsValid())
    {
        return PlayFirstCard();
    }

    AnalyzeHand(m_valueCount, m_valueCards);

    CardCombo result;

    switch (lastCombo.GetType())
    {
    case COMBO_SINGLE:
        result = FindSingle(lastCombo.GetMainValue());
        break;
    case COMBO_PAIR:
        result = FindPair(lastCombo.GetMainValue());
        break;
    case COMBO_TRIPLE:
        result = FindTriple(lastCombo.GetMainValue());
        break;
    case COMBO_TRIPLE_ONE:
        result = FindTripleOne(lastCombo.GetMainValue());
        break;
    case COMBO_TRIPLE_TWO:
        result = FindTripleTwo(lastCombo.GetMainValue());
        break;
    case COMBO_STRAIGHT:
        result = FindStraight(lastCombo.GetMainValue(), lastCombo.GetLength());
        break;
    case COMBO_DOUBLE_STRAIGHT:
        result = FindDoubleStraight(lastCombo.GetMainValue());
        break;
    case COMBO_TRIPLE_STRAIGHT:
        result = FindTripleStraight(lastCombo.GetMainValue());
        break;
    case COMBO_BOMB:
        result = FindBomb(lastCombo.GetMainValue());
        break;
    case COMBO_FOUR_TWO:
        result = FindFourTwo(lastCombo.GetMainValue());
        break;
    case COMBO_FOUR_TWO_PAIR:
        result = FindFourTwoPair(lastCombo.GetMainValue());
        break;
    default:
        break;
    }

    if (!result.IsValid())
    {
        result = FindBomb(lastCombo.GetMainValue());
    }

    if (!result.IsValid())
    {
        bool hasSmall = false, hasBig = false;
        for (const Card& c : m_cards)
        {
            if (c.GetSuit() == SUIT_SMALL_JOKER) hasSmall = true;
            if (c.GetSuit() == SUIT_BIG_JOKER) hasBig = true;
        }
        if (hasSmall && hasBig)
        {
            std::vector<Card> rocket;
            for (const Card& c : m_cards)
            {
                if (c.GetSuit() == SUIT_SMALL_JOKER || c.GetSuit() == SUIT_BIG_JOKER)
                {
                    rocket.push_back(c);
                }
            }
            result = CardCombo(rocket);
        }
    }

    return result;
}

CardCombo AIPlayer::PlayFirstCard()
{
    AnalyzeHand(m_valueCount, m_valueCards);
    return FindSmallestCombo();
}

bool AIPlayer::ShouldPass(const CardCombo& lastCombo)
{
    if (!lastCombo.IsValid()) return false;
    CardCombo test = PlayCards(lastCombo);
    return !test.IsValid();
}

CardCombo AIPlayer::FindSingle(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second >= 1)
        {
            return CardCombo(m_valueCards[pair.first]);
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindPair(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second >= 2)
        {
            std::vector<Card> cards;
            cards.push_back(m_valueCards[pair.first][0]);
            cards.push_back(m_valueCards[pair.first][1]);
            return CardCombo(cards);
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindTriple(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second >= 3)
        {
            std::vector<Card> cards;
            cards.push_back(m_valueCards[pair.first][0]);
            cards.push_back(m_valueCards[pair.first][1]);
            cards.push_back(m_valueCards[pair.first][2]);
            return CardCombo(cards);
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindTripleOne(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second >= 3)
        {
            std::vector<Card> cards;
            cards.push_back(m_valueCards[pair.first][0]);
            cards.push_back(m_valueCards[pair.first][1]);
            cards.push_back(m_valueCards[pair.first][2]);

            for (auto& singlePair : m_valueCount)
            {
                if (singlePair.first != pair.first && singlePair.second >= 1)
                {
                    cards.push_back(m_valueCards[singlePair.first][0]);
                    return CardCombo(cards);
                }
            }
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindTripleTwo(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second >= 3)
        {
            std::vector<Card> cards;
            cards.push_back(m_valueCards[pair.first][0]);
            cards.push_back(m_valueCards[pair.first][1]);
            cards.push_back(m_valueCards[pair.first][2]);

            for (auto& pair2 : m_valueCount)
            {
                if (pair2.first != pair.first && pair2.second >= 2)
                {
                    cards.push_back(m_valueCards[pair2.first][0]);
                    cards.push_back(m_valueCards[pair2.first][1]);
                    return CardCombo(cards);
                }
            }
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindBomb(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second == 4)
        {
            return CardCombo(m_valueCards[pair.first]);
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindStraight(int targetValue, int length)
{
    std::vector<int> values;
    for (auto& pair : m_valueCount)
    {
        if (pair.second >= 1 && pair.first < VALUE_2)
        {
            values.push_back(pair.first);
        }
    }
    std::sort(values.begin(), values.end());

    for (int i = 0; i <= (int)values.size() - length; i++)
    {
        bool valid = true;
        for (int j = 0; j < length - 1; j++)
        {
            if (values[i + j + 1] - values[i + j] != 1)
            {
                valid = false;
                break;
            }
        }
        if (valid && values[i + length - 1] > targetValue)
        {
            std::vector<Card> cards;
            for (int j = 0; j < length; j++)
            {
                cards.push_back(m_valueCards[values[i + j]][0]);
            }
            return CardCombo(cards);
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindDoubleStraight(int targetValue)
{
    std::vector<int> pairValues;
    for (auto& pair : m_valueCount)
    {
        if (pair.second >= 2 && pair.first < VALUE_2)
        {
            pairValues.push_back(pair.first);
        }
    }
    std::sort(pairValues.begin(), pairValues.end());

    for (int len = 3; len <= (int)pairValues.size(); len++)
    {
        for (int i = 0; i <= (int)pairValues.size() - len; i++)
        {
            bool valid = true;
            for (int j = 0; j < len - 1; j++)
            {
                if (pairValues[i + j + 1] - pairValues[i + j] != 1)
                {
                    valid = false;
                    break;
                }
            }
            if (valid && pairValues[i + len - 1] > targetValue)
            {
                std::vector<Card> cards;
                for (int j = 0; j < len; j++)
                {
                    cards.push_back(m_valueCards[pairValues[i + j]][0]);
                    cards.push_back(m_valueCards[pairValues[i + j]][1]);
                }
                return CardCombo(cards);
            }
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindTripleStraight(int targetValue)
{
    std::vector<int> tripleValues;
    for (auto& pair : m_valueCount)
    {
        if (pair.second >= 3 && pair.first < VALUE_2)
        {
            tripleValues.push_back(pair.first);
        }
    }
    std::sort(tripleValues.begin(), tripleValues.end());

    for (int len = 2; len <= (int)tripleValues.size(); len++)
    {
        for (int i = 0; i <= (int)tripleValues.size() - len; i++)
        {
            bool valid = true;
            for (int j = 0; j < len - 1; j++)
            {
                if (tripleValues[i + j + 1] - tripleValues[i + j] != 1)
                {
                    valid = false;
                    break;
                }
            }
            if (valid && tripleValues[i + len - 1] > targetValue)
            {
                std::vector<Card> cards;
                for (int j = 0; j < len; j++)
                {
                    cards.push_back(m_valueCards[tripleValues[i + j]][0]);
                    cards.push_back(m_valueCards[tripleValues[i + j]][1]);
                    cards.push_back(m_valueCards[tripleValues[i + j]][2]);
                }
                return CardCombo(cards);
            }
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindTripleStraightOne(int targetValue)
{
    return CardCombo();
}

CardCombo AIPlayer::FindTripleStraightTwo(int targetValue)
{
    return CardCombo();
}

CardCombo AIPlayer::FindFourTwo(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second == 4)
        {
            std::vector<Card> cards = m_valueCards[pair.first];
            int added = 0;
            for (auto& p : m_valueCount)
            {
                if (p.first != pair.first && added < 2)
                {
                    cards.push_back(m_valueCards[p.first][0]);
                    added++;
                }
            }
            if (added >= 2)
            {
                return CardCombo(cards);
            }
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindFourTwoPair(int targetValue)
{
    for (auto& pair : m_valueCount)
    {
        if (pair.first > targetValue && pair.second == 4)
        {
            std::vector<Card> cards = m_valueCards[pair.first];
            int pairCount = 0;
            for (auto& p : m_valueCount)
            {
                if (p.first != pair.first && p.second >= 2 && pairCount < 2)
                {
                    cards.push_back(m_valueCards[p.first][0]);
                    cards.push_back(m_valueCards[p.first][1]);
                    pairCount++;
                }
            }
            if (pairCount >= 2)
            {
                return CardCombo(cards);
            }
        }
    }
    return CardCombo();
}

CardCombo AIPlayer::FindSmallestCombo()
{
    AnalyzeHand(m_valueCount, m_valueCards);

    if (!m_valueCount.empty())
    {
        int smallestVal = m_valueCount.begin()->first;
        std::vector<Card> cards;
        cards.push_back(m_valueCards[smallestVal][0]);
        return CardCombo(cards);
    }
    return CardCombo();
}

CardCombo AIPlayer::FindAnyCombo()
{
    return FindSmallestCombo();
}
