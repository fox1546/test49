#include "framework.h"
#include "Game.h"

Game::Game()
    : m_phase(PHASE_IDLE), m_currentPlayer(0), m_landlordIndex(-1), m_winner(-1)
    , m_lastComboPlayer(-1), m_passCount(0), m_callCount(0)
{
    m_players[0].SetType(PLAYER_HUMAN);
    m_players[1].SetType(PLAYER_AI_LEFT);
    m_players[2].SetType(PLAYER_AI_RIGHT);
}

Game::~Game()
{
}

void Game::Init()
{
    m_phase = PHASE_IDLE;
    m_currentPlayer = 0;
    m_landlordIndex = -1;
    m_winner = -1;
    m_lastComboPlayer = -1;
    m_passCount = 0;
    m_callCount = 0;
    m_lastCombo = CardCombo();
    m_extraCards.clear();

    for (int i = 0; i < 3; i++)
    {
        m_players[i].ClearCards();
        m_players[i].SetLandlord(false);
    }
}

void Game::StartNewGame()
{
    Init();
    ShuffleAndDeal();
    m_phase = PHASE_CALL_LANDLORD;
    m_currentPlayer = 0;
}

void Game::ShuffleAndDeal()
{
    m_deck.Init();
    m_deck.Shuffle();

    for (int i = 0; i < 3; i++)
    {
        m_players[i].ClearCards();
    }

    for (int i = 0; i < 17; i++)
    {
        for (int p = 0; p < 3; p++)
        {
            Card card = m_deck.DealCard();
            m_players[p].AddCard(card);
        }
    }

    m_extraCards.clear();
    for (int i = 0; i < 3; i++)
    {
        m_extraCards.push_back(m_deck.DealCard());
    }

    for (int i = 0; i < 3; i++)
    {
        m_players[i].SortCards();
    }
}

bool Game::CallLandlord(int playerIndex, bool call)
{
    if (m_phase != PHASE_CALL_LANDLORD) return false;
    if (playerIndex != m_currentPlayer) return false;

    if (call)
    {
        m_landlordIndex = playerIndex;
        m_players[playerIndex].SetLandlord(true);

        for (const Card& card : m_extraCards)
        {
            m_players[playerIndex].AddCard(card);
        }
        m_players[playerIndex].SortCards();

        m_currentPlayer = playerIndex;
        m_phase = PHASE_PLAYING;
        m_lastComboPlayer = -1;
        m_passCount = 0;
        return true;
    }
    else
    {
        m_callCount++;
        if (m_callCount >= 3)
        {
            StartNewGame();
            return true;
        }
        NextPlayer();
        return true;
    }
}

bool Game::PlayCards(int playerIndex, const CardCombo& combo)
{
    if (m_phase != PHASE_PLAYING) return false;
    if (playerIndex != m_currentPlayer) return false;
    if (!combo.IsValid()) return false;

    if (!IsValidPlay(combo)) return false;

    m_players[playerIndex].RemoveCards(combo.GetCards());
    m_lastCombo = combo;
    m_lastComboPlayer = playerIndex;
    m_passCount = 0;

    if (CheckGameOver())
    {
        return true;
    }

    NextPlayer();
    return true;
}

bool Game::Pass(int playerIndex)
{
    if (m_phase != PHASE_PLAYING) return false;
    if (playerIndex != m_currentPlayer) return false;

    if (m_lastComboPlayer == playerIndex) return false;

    m_passCount++;

    if (CheckAllPass())
    {
        m_lastCombo = CardCombo();
        m_lastComboPlayer = -1;
        m_passCount = 0;
    }

    NextPlayer();
    return true;
}

AIPlayer& Game::GetAIPlayer(int index)
{
    if (index == 1) return m_aiPlayers[0];
    return m_aiPlayers[1];
}

void Game::NextPlayer()
{
    m_currentPlayer = (m_currentPlayer + 1) % 3;
}

bool Game::IsValidPlay(const CardCombo& combo)
{
    if (!combo.IsValid()) return false;

    if (m_lastComboPlayer == -1 || m_lastComboPlayer == m_currentPlayer)
    {
        return true;
    }

    return combo.CanBeat(m_lastCombo);
}

bool Game::CheckGameOver()
{
    for (int i = 0; i < 3; i++)
    {
        if (m_players[i].GetCardCount() == 0)
        {
            m_winner = i;
            m_phase = PHASE_GAME_OVER;
            return true;
        }
    }
    return false;
}

bool Game::CheckAllPass()
{
    int expectedPass = 0;
    if (m_lastComboPlayer != -1)
    {
        int next1 = (m_lastComboPlayer + 1) % 3;
        int next2 = (m_lastComboPlayer + 2) % 3;
        if (m_players[next1].HasCards()) expectedPass++;
        if (m_players[next2].HasCards()) expectedPass++;
    }
    return m_passCount >= expectedPass;
}

void Game::DetermineFirstPlayer()
{
    for (int i = 0; i < 3; i++)
    {
        for (const Card& card : m_players[i].GetCards())
        {
            if (card.GetSuit() == SUIT_SPADE && card.GetValue() == VALUE_3)
            {
                m_currentPlayer = i;
                return;
            }
        }
    }
}
