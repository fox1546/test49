#include "framework.h"
#include "Player.h"

Player::Player()
    : m_type(PLAYER_HUMAN), m_isLandlord(false)
{
}

Player::~Player()
{
}

void Player::AddCard(const Card& card)
{
    m_cards.push_back(card);
}

void Player::RemoveCards(const std::vector<Card>& cards)
{
    for (const Card& removeCard : cards)
    {
        for (auto it = m_cards.begin(); it != m_cards.end(); ++it)
        {
            if (*it == removeCard)
            {
                m_cards.erase(it);
                break;
            }
        }
    }
}

void Player::SortCards()
{
    std::sort(m_cards.begin(), m_cards.end());
}

void Player::ClearCards()
{
    m_cards.clear();
    m_selectedIndices.clear();
}

void Player::SetSelectedCards(const std::vector<int>& indices)
{
    m_selectedIndices = indices;
}

void Player::ClearSelection()
{
    m_selectedIndices.clear();
}

std::vector<Card> Player::GetSelectedCards() const
{
    std::vector<Card> result;
    for (int idx : m_selectedIndices)
    {
        if (idx >= 0 && idx < (int)m_cards.size())
        {
            result.push_back(m_cards[idx]);
        }
    }
    return result;
}

void Player::ToggleCardSelection(int index)
{
    if (index < 0 || index >= (int)m_cards.size()) return;

    for (auto it = m_selectedIndices.begin(); it != m_selectedIndices.end(); ++it)
    {
        if (*it == index)
        {
            m_selectedIndices.erase(it);
            return;
        }
    }
    m_selectedIndices.push_back(index);
}
