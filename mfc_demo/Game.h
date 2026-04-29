#pragma once
#include "Deck.h"
#include "Player.h"
#include "AIPlayer.h"
#include "CardCombo.h"
#include <vector>

enum GamePhase
{
    PHASE_IDLE = 0,
    PHASE_CALL_LANDLORD,
    PHASE_PLAYING,
    PHASE_GAME_OVER
};

enum PlayerPosition
{
    POS_BOTTOM = 0,
    POS_LEFT = 1,
    POS_RIGHT = 2
};

class Game
{
public:
    Game();
    ~Game();

    void Init();
    void StartNewGame();

    void ShuffleAndDeal();
    bool CallLandlord(int playerIndex, bool call);
    bool PlayCards(int playerIndex, const CardCombo& combo);
    bool Pass(int playerIndex);

    GamePhase GetPhase() const { return m_phase; }
    int GetCurrentPlayer() const { return m_currentPlayer; }
    int GetLandlordIndex() const { return m_landlordIndex; }

    Player& GetPlayer(int index) { return m_players[index]; }
    AIPlayer& GetAIPlayer(int index);

    const CardCombo& GetLastCombo() const { return m_lastCombo; }
    int GetLastComboPlayer() const { return m_lastComboPlayer; }

    int GetPassCount() const { return m_passCount; }

    const std::vector<Card>& GetExtraCards() const { return m_extraCards; }

    bool CheckGameOver();
    int GetWinner() const { return m_winner; }

    bool IsValidPlay(const CardCombo& combo);
    void NextPlayer();

private:
    void DetermineFirstPlayer();
    bool CheckAllPass();

    Deck m_deck;
    Player m_players[3];
    AIPlayer m_aiPlayers[2];
    GamePhase m_phase;
    int m_currentPlayer;
    int m_landlordIndex;
    int m_winner;

    CardCombo m_lastCombo;
    int m_lastComboPlayer;
    int m_passCount;

    std::vector<Card> m_extraCards;
    int m_callCount;
};
