#pragma once
#include "Player.h"
#include "CardCombo.h"
#include <vector>
#include <map>

class AIPlayer : public Player
{
public:
    AIPlayer();
    ~AIPlayer();

    CardCombo PlayCards(const CardCombo& lastCombo);
    CardCombo PlayFirstCard();

    bool ShouldPass(const CardCombo& lastCombo);

private:
    void AnalyzeHand(std::map<int, int>& valueCount, std::map<int, std::vector<Card>>& valueCards);

    CardCombo FindSingle(int targetValue);
    CardCombo FindPair(int targetValue);
    CardCombo FindTriple(int targetValue);
    CardCombo FindTripleOne(int targetValue);
    CardCombo FindTripleTwo(int targetValue);
    CardCombo FindBomb(int targetValue);
    CardCombo FindStraight(int targetValue, int length);
    CardCombo FindDoubleStraight(int targetValue);
    CardCombo FindTripleStraight(int targetValue);
    CardCombo FindTripleStraightOne(int targetValue);
    CardCombo FindTripleStraightTwo(int targetValue);
    CardCombo FindFourTwo(int targetValue);
    CardCombo FindFourTwoPair(int targetValue);

    CardCombo FindAnyCombo();
    CardCombo FindSmallestCombo();

    std::map<int, int> m_valueCount;
    std::map<int, std::vector<Card>> m_valueCards;
};
