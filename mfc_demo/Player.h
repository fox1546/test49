#pragma once
#include "Card.h"
#include "CardCombo.h"
#include <vector>
#include <algorithm>

enum PlayerType
{
    PLAYER_HUMAN = 0,
    PLAYER_AI_LEFT,
    PLAYER_AI_RIGHT
};

class Player
{
public:
    Player();
    ~Player();

    void SetType(PlayerType type) { m_type = type; }
    PlayerType GetType() const { return m_type; }

    void SetLandlord(bool isLandlord) { m_isLandlord = isLandlord; }
    bool IsLandlord() const { return m_isLandlord; }

    void AddCard(const Card& card);
    void RemoveCards(const std::vector<Card>& cards);
    void SortCards();
    void ClearCards();

    const std::vector<Card>& GetCards() const { return m_cards; }
    int GetCardCount() const { return (int)m_cards.size(); }
    bool HasCards() const { return !m_cards.empty(); }

    void SetSelectedCards(const std::vector<int>& indices);
    const std::vector<int>& GetSelectedIndices() const { return m_selectedIndices; }
    void ClearSelection();
    std::vector<Card> GetSelectedCards() const;

    void ToggleCardSelection(int index);

protected:
    PlayerType m_type;
    bool m_isLandlord;
    std::vector<Card> m_cards;
    std::vector<int> m_selectedIndices;
};
