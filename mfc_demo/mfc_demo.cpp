// mfc_demo.cpp : 定义应用程序的入口点。
//

#include "framework.h"
#include "mfc_demo.h"
#include "Game.h"
#include "resource.h"
#include <vector>
#include <string>

#define MAX_LOADSTRING 100
#define CARD_WIDTH 70
#define CARD_HEIGHT 100
#define CARD_OVERLAP 25

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

Game g_game;
COLORREF g_bgColor = RGB(0, 128, 0);
bool g_gameStarted = false;
bool g_isAITurn = false;
UINT_PTR g_aiTimerId = 0;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    ConfigDlgProc(HWND, UINT, WPARAM, LPARAM);

void DrawCard(HDC hdc, int x, int y, const Card& card, bool selected, bool faceUp);
void DrawPlayerCards(HDC hdc, HWND hWnd, int playerIndex);
void DrawGameInfo(HDC hdc, HWND hWnd);
void DrawLastCombo(HDC hdc, HWND hWnd);
void OnPaint(HWND hWnd);
void OnLButtonDown(HWND hWnd, int x, int y);
void OnKeyDown(HWND hWnd, WPARAM wParam);
void StartGame(HWND hWnd);
void ProcessAITurn(HWND hWnd);
void HumanPlayCards(HWND hWnd);
void HumanPass(HWND hWnd);
void ShowGameOver(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MFCDEMO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MFCDEMO));

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MFCDEMO));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = CreateSolidBrush(g_bgColor);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_MFCDEMO);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance;

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, 1000, 700, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

void DrawCard(HDC hdc, int x, int y, const Card& card, bool selected, bool faceUp)
{
    int offsetY = selected ? -20 : 0;

    if (faceUp)
    {
        HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

        RoundRect(hdc, x, y + offsetY, x + CARD_WIDTH, y + CARD_HEIGHT + offsetY, 5, 5);

        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
        SelectObject(hdc, hOldBrush);
        DeleteObject(hBrush);

        COLORREF textColor;
        if (card.GetSuit() == SUIT_HEART || card.GetSuit() == SUIT_DIAMOND)
        {
            textColor = RGB(255, 0, 0);
        }
        else
        {
            textColor = RGB(0, 0, 0);
        }

        SetTextColor(hdc, textColor);
        SetBkMode(hdc, TRANSPARENT);

        WCHAR valueText[10] = {0};
        WCHAR suitText[10] = {0};

        switch (card.GetValue())
        {
        case VALUE_3: wcscpy_s(valueText, L"3"); break;
        case VALUE_4: wcscpy_s(valueText, L"4"); break;
        case VALUE_5: wcscpy_s(valueText, L"5"); break;
        case VALUE_6: wcscpy_s(valueText, L"6"); break;
        case VALUE_7: wcscpy_s(valueText, L"7"); break;
        case VALUE_8: wcscpy_s(valueText, L"8"); break;
        case VALUE_9: wcscpy_s(valueText, L"9"); break;
        case VALUE_10: wcscpy_s(valueText, L"10"); break;
        case VALUE_J: wcscpy_s(valueText, L"J"); break;
        case VALUE_Q: wcscpy_s(valueText, L"Q"); break;
        case VALUE_K: wcscpy_s(valueText, L"K"); break;
        case VALUE_A: wcscpy_s(valueText, L"A"); break;
        case VALUE_2: wcscpy_s(valueText, L"2"); break;
        case VALUE_SMALL_JOKER: wcscpy_s(valueText, L"小"); break;
        case VALUE_BIG_JOKER: wcscpy_s(valueText, L"大"); break;
        }

        switch (card.GetSuit())
        {
        case SUIT_SPADE: wcscpy_s(suitText, L"♠"); break;
        case SUIT_HEART: wcscpy_s(suitText, L"♥"); break;
        case SUIT_CLUB: wcscpy_s(suitText, L"♣"); break;
        case SUIT_DIAMOND: wcscpy_s(suitText, L"♦"); break;
        case SUIT_SMALL_JOKER:
        case SUIT_BIG_JOKER:
            wcscpy_s(suitText, L"王");
            if (card.GetSuit() == SUIT_SMALL_JOKER)
            {
                SetTextColor(hdc, RGB(0, 128, 0));
            }
            else
            {
                SetTextColor(hdc, RGB(255, 0, 0));
            }
            break;
        }

        TextOutW(hdc, x + 5, y + 5 + offsetY, valueText, (int)wcslen(valueText));
        TextOutW(hdc, x + 5, y + 20 + offsetY, suitText, (int)wcslen(suitText));

        if (card.GetSuit() != SUIT_SMALL_JOKER && card.GetSuit() != SUIT_BIG_JOKER)
        {
            TextOutW(hdc, x + CARD_WIDTH - 20, y + CARD_HEIGHT - 25 + offsetY, suitText, (int)wcslen(suitText));
            TextOutW(hdc, x + CARD_WIDTH - 25, y + CARD_HEIGHT - 10 + offsetY, valueText, (int)wcslen(valueText));
        }
    }
    else
    {
        HBRUSH hBrush = CreateSolidBrush(RGB(64, 64, 200));
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 128));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

        RoundRect(hdc, x, y + offsetY, x + CARD_WIDTH, y + CARD_HEIGHT + offsetY, 5, 5);

        HBRUSH hPatternBrush = CreateHatchBrush(HS_DIAGCROSS, RGB(200, 200, 255));
        HBRUSH hOldPattern = (HBRUSH)SelectObject(hdc, hPatternBrush);
        RoundRect(hdc, x + 5, y + 5 + offsetY, x + CARD_WIDTH - 5, y + CARD_HEIGHT - 5 + offsetY, 3, 3);

        SelectObject(hdc, hOldPattern);
        DeleteObject(hPatternBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
        SelectObject(hdc, hOldBrush);
        DeleteObject(hBrush);
    }
}

void DrawPlayerCards(HDC hdc, HWND hWnd, int playerIndex)
{
    RECT rect;
    GetClientRect(hWnd, &rect);

    const std::vector<Card>& cards = g_game.GetPlayer(playerIndex).GetCards();
    const std::vector<int>& selected = g_game.GetPlayer(playerIndex).GetSelectedIndices();
    int cardCount = (int)cards.size();

    if (cardCount == 0) return;

    int totalWidth = CARD_WIDTH + (cardCount - 1) * CARD_OVERLAP;
    int startX, startY;

    switch (playerIndex)
    {
    case 0:
        startX = (rect.right - totalWidth) / 2;
        startY = rect.bottom - CARD_HEIGHT - 50;
        break;
    case 1:
        startX = 50;
        startY = (rect.bottom - CARD_HEIGHT) / 2;
        break;
    case 2:
        startX = rect.right - 50 - totalWidth;
        startY = (rect.bottom - CARD_HEIGHT) / 2;
        break;
    default:
        return;
    }

    for (int i = 0; i < cardCount; i++)
    {
        bool isSelected = false;
        if (playerIndex == 0)
        {
            for (int idx : selected)
            {
                if (idx == i)
                {
                    isSelected = true;
                    break;
                }
            }
        }

        bool faceUp = (playerIndex == 0);
        DrawCard(hdc, startX + i * CARD_OVERLAP, startY, cards[i], isSelected, faceUp);
    }
}

void DrawLastCombo(HDC hdc, HWND hWnd)
{
    RECT rect;
    GetClientRect(hWnd, &rect);

    const CardCombo& lastCombo = g_game.GetLastCombo();
    if (!lastCombo.IsValid())
    {
        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkMode(hdc, TRANSPARENT);
        TextOutW(hdc, (rect.right - 200) / 2, rect.bottom / 2 - 10, L"请出牌或不出", 7);
        return;
    }

    const std::vector<Card>& cards = lastCombo.GetCards();
    int cardCount = (int)cards.size();

    int totalWidth = CARD_WIDTH + (cardCount - 1) * CARD_OVERLAP;
    int startX = (rect.right - totalWidth) / 2;
    int startY = (rect.bottom - CARD_HEIGHT) / 2;

    for (int i = 0; i < cardCount; i++)
    {
        DrawCard(hdc, startX + i * CARD_OVERLAP, startY, cards[i], false, true);
    }

    int lastPlayer = g_game.GetLastComboPlayer();
    WCHAR playerName[20] = {0};
    switch (lastPlayer)
    {
    case 0: wcscpy_s(playerName, L"你"); break;
    case 1: wcscpy_s(playerName, L"左边电脑"); break;
    case 2: wcscpy_s(playerName, L"右边电脑"); break;
    }

    SetTextColor(hdc, RGB(255, 255, 0));
    SetBkMode(hdc, TRANSPARENT);
    TextOutW(hdc, startX, startY - 30, playerName, (int)wcslen(playerName));
}

void DrawGameInfo(HDC hdc, HWND hWnd)
{
    RECT rect;
    GetClientRect(hWnd, &rect);

    SetTextColor(hdc, RGB(255, 255, 255));
    SetBkMode(hdc, TRANSPARENT);

    if (!g_gameStarted)
    {
        TextOutW(hdc, (rect.right - 200) / 2, (rect.bottom - 20) / 2, L"点击 目录->开始 开始游戏", 15);
        return;
    }

    WCHAR text[100] = {0};

    int landlord = g_game.GetLandlordIndex();
    if (landlord >= 0)
    {
        WCHAR landlordName[20] = {0};
        switch (landlord)
        {
        case 0: wcscpy_s(landlordName, L"你"); break;
        case 1: wcscpy_s(landlordName, L"左边电脑"); break;
        case 2: wcscpy_s(landlordName, L"右边电脑"); break;
        }
        swprintf_s(text, L"地主: %s", landlordName);
        TextOutW(hdc, 10, 10, text, (int)wcslen(text));
    }

    swprintf_s(text, L"剩余牌数 - 你: %d, 左边: %d, 右边: %d",
        g_game.GetPlayer(0).GetCardCount(),
        g_game.GetPlayer(1).GetCardCount(),
        g_game.GetPlayer(2).GetCardCount());
    TextOutW(hdc, 10, 35, text, (int)wcslen(text));

    int current = g_game.GetCurrentPlayer();
    if (current == 0)
    {
        TextOutW(hdc, 10, 60, L"轮到你出牌", 6);
        TextOutW(hdc, 10, 85, L"提示: 点击牌选择, 空格出牌, P键不出", 21);
    }
    else
    {
        WCHAR aiName[20] = {0};
        switch (current)
        {
        case 1: wcscpy_s(aiName, L"左边电脑"); break;
        case 2: wcscpy_s(aiName, L"右边电脑"); break;
        }
        swprintf_s(text, L"%s 思考中...", aiName);
        TextOutW(hdc, 10, 60, text, (int)wcslen(text));
    }

    if (g_game.GetPhase() == PHASE_CALL_LANDLORD)
    {
        TextOutW(hdc, (rect.right - 300) / 2, (rect.bottom - 50) / 2, L"叫地主阶段 - 按Y叫地主, N不叫", 17);
    }
}

void OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    RECT rect;
    GetClientRect(hWnd, &rect);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBitmap = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, memBitmap);

    HBRUSH hBrush = CreateSolidBrush(g_bgColor);
    FillRect(memDC, &rect, hBrush);
    DeleteObject(hBrush);

    if (g_gameStarted)
    {
        DrawPlayerCards(memDC, hWnd, 0);
        DrawPlayerCards(memDC, hWnd, 1);
        DrawPlayerCards(memDC, hWnd, 2);
        DrawLastCombo(memDC, hWnd);
    }

    DrawGameInfo(memDC, hWnd);

    BitBlt(hdc, 0, 0, rect.right, rect.bottom, memDC, 0, 0, SRCCOPY);

    SelectObject(memDC, oldBitmap);
    DeleteObject(memBitmap);
    DeleteDC(memDC);

    EndPaint(hWnd, &ps);
}

void OnLButtonDown(HWND hWnd, int x, int y)
{
    if (!g_gameStarted) return;
    if (g_game.GetPhase() != PHASE_PLAYING) return;
    if (g_game.GetCurrentPlayer() != 0) return;

    RECT rect;
    GetClientRect(hWnd, &rect);

    Player& player = g_game.GetPlayer(0);
    int cardCount = player.GetCardCount();

    if (cardCount == 0) return;

    int totalWidth = CARD_WIDTH + (cardCount - 1) * CARD_OVERLAP;
    int startX = (rect.right - totalWidth) / 2;
    int startY = rect.bottom - CARD_HEIGHT - 50;

    for (int i = cardCount - 1; i >= 0; i--)
    {
        int cardX = startX + i * CARD_OVERLAP;
        int cardY = startY;

        bool isSelected = false;
        const std::vector<int>& selected = player.GetSelectedIndices();
        for (int idx : selected)
        {
            if (idx == i)
            {
                isSelected = true;
                break;
            }
        }

        if (isSelected) cardY -= 20;

        if (x >= cardX && x < cardX + CARD_WIDTH &&
            y >= cardY && y < cardY + CARD_HEIGHT)
        {
            player.ToggleCardSelection(i);
            InvalidateRect(hWnd, nullptr, FALSE);
            break;
        }
    }
}

void HumanPlayCards(HWND hWnd)
{
    if (!g_gameStarted) return;
    if (g_game.GetPhase() != PHASE_PLAYING) return;
    if (g_game.GetCurrentPlayer() != 0) return;

    Player& player = g_game.GetPlayer(0);
    std::vector<Card> selectedCards = player.GetSelectedCards();

    if (selectedCards.empty()) return;

    CardCombo combo(selectedCards);

    if (!combo.IsValid())
    {
        MessageBoxW(hWnd, L"无效的牌型！", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    if (!g_game.IsValidPlay(combo))
    {
        MessageBoxW(hWnd, L"出牌必须大过上家！", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    g_game.PlayCards(0, combo);
    player.ClearSelection();

    if (g_game.GetPhase() == PHASE_GAME_OVER)
    {
        ShowGameOver(hWnd);
    }
    else
    {
        g_isAITurn = true;
        g_aiTimerId = SetTimer(hWnd, 1, 800, nullptr);
    }

    InvalidateRect(hWnd, nullptr, FALSE);
}

void HumanPass(HWND hWnd)
{
    if (!g_gameStarted) return;
    if (g_game.GetPhase() != PHASE_PLAYING) return;
    if (g_game.GetCurrentPlayer() != 0) return;

    int lastPlayer = g_game.GetLastComboPlayer();
    if (lastPlayer == -1 || lastPlayer == 0)
    {
        MessageBoxW(hWnd, L"你必须出牌！", L"提示", MB_OK | MB_ICONWARNING);
        return;
    }

    g_game.Pass(0);
    g_game.GetPlayer(0).ClearSelection();

    g_isAITurn = true;
    g_aiTimerId = SetTimer(hWnd, 1, 800, nullptr);

    InvalidateRect(hWnd, nullptr, FALSE);
}

void ProcessAITurn(HWND hWnd)
{
    if (!g_gameStarted) return;

    int current = g_game.GetCurrentPlayer();
    if (current == 0) return;

    if (g_game.GetPhase() == PHASE_CALL_LANDLORD)
    {
        bool call = (rand() % 2 == 0);
        g_game.CallLandlord(current, call);
    }
    else if (g_game.GetPhase() == PHASE_PLAYING)
    {
        AIPlayer ai;
        const std::vector<Card>& aiCards = g_game.GetPlayer(current).GetCards();
        for (const Card& c : aiCards)
        {
            ai.AddCard(c);
        }

        const CardCombo& lastCombo = g_game.GetLastCombo();
        CardCombo aiPlay;

        if (!lastCombo.IsValid() || g_game.GetLastComboPlayer() == current)
        {
            aiPlay = ai.PlayFirstCard();
        }
        else
        {
            aiPlay = ai.PlayCards(lastCombo);
        }

        bool actionTaken = false;
        if (aiPlay.IsValid())
        {
            actionTaken = g_game.PlayCards(current, aiPlay);
        }
        else
        {
            if (g_game.GetLastComboPlayer() != current && g_game.GetLastComboPlayer() != -1)
            {
                actionTaken = g_game.Pass(current);
            }
            else
            {
                CardCombo aiPlayFirst = ai.PlayFirstCard();
                if (aiPlayFirst.IsValid())
                {
                    actionTaken = g_game.PlayCards(current, aiPlayFirst);
                }
                if (!actionTaken)
                {
                    actionTaken = g_game.Pass(current);
                }
            }
        }

        if (!actionTaken && g_game.GetPhase() == PHASE_PLAYING)
        {
            g_game.Pass(current);
        }
    }

    if (g_game.GetPhase() == PHASE_GAME_OVER)
    {
        ShowGameOver(hWnd);
    }
    else if (g_game.GetCurrentPlayer() != 0)
    {
        g_aiTimerId = SetTimer(hWnd, 1, 800, nullptr);
    }
    else
    {
        g_isAITurn = false;
    }

    InvalidateRect(hWnd, nullptr, FALSE);
}

void ShowGameOver(HWND hWnd)
{
    int winner = g_game.GetWinner();
    WCHAR text[100] = {0};
    WCHAR title[50] = {0};

    bool humanWin = false;
    if (winner == 0)
    {
        if (g_game.GetPlayer(0).IsLandlord())
        {
            wcscpy_s(text, L"恭喜！你是地主，获胜了！");
        }
        else
        {
            wcscpy_s(text, L"恭喜！你是农民，获胜了！");
        }
        humanWin = true;
    }
    else
    {
        if (g_game.GetPlayer(0).IsLandlord())
        {
            wcscpy_s(text, L"你是地主，输了！");
        }
        else
        {
            wcscpy_s(text, L"你是农民，输了！");
        }
    }

    wcscpy_s(title, humanWin ? L"胜利" : L"失败");
    MessageBoxW(hWnd, text, title, MB_OK | (humanWin ? MB_ICONINFORMATION : MB_ICONEXCLAMATION));

    g_gameStarted = false;
    if (g_aiTimerId)
    {
        KillTimer(hWnd, g_aiTimerId);
        g_aiTimerId = 0;
    }
}

void StartGame(HWND hWnd)
{
    if (g_aiTimerId)
    {
        KillTimer(hWnd, g_aiTimerId);
        g_aiTimerId = 0;
    }

    srand((unsigned int)time(nullptr));
    g_game.StartNewGame();
    g_gameStarted = true;
    g_isAITurn = false;

    if (g_game.GetCurrentPlayer() != 0)
    {
        g_isAITurn = true;
        g_aiTimerId = SetTimer(hWnd, 1, 800, nullptr);
    }

    InvalidateRect(hWnd, nullptr, FALSE);
}

void OnKeyDown(HWND hWnd, WPARAM wParam)
{
    if (!g_gameStarted) return;

    if (g_game.GetPhase() == PHASE_CALL_LANDLORD && g_game.GetCurrentPlayer() == 0)
    {
        if (wParam == 'Y' || wParam == 'y')
        {
            g_game.CallLandlord(0, true);
            InvalidateRect(hWnd, nullptr, FALSE);

            if (g_game.GetPhase() == PHASE_PLAYING && g_game.GetCurrentPlayer() != 0)
            {
                g_isAITurn = true;
                g_aiTimerId = SetTimer(hWnd, 1, 800, nullptr);
            }
        }
        else if (wParam == 'N' || wParam == 'n')
        {
            g_game.CallLandlord(0, false);
            InvalidateRect(hWnd, nullptr, FALSE);

            if (g_game.GetPhase() == PHASE_CALL_LANDLORD && g_game.GetCurrentPlayer() != 0)
            {
                g_isAITurn = true;
                g_aiTimerId = SetTimer(hWnd, 1, 800, nullptr);
            }
        }
    }
    else if (g_game.GetPhase() == PHASE_PLAYING && g_game.GetCurrentPlayer() == 0)
    {
        if (wParam == VK_SPACE)
        {
            HumanPlayCards(hWnd);
        }
        else if (wParam == 'P' || wParam == 'p')
        {
            HumanPass(hWnd);
        }
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            switch (wmId)
            {
            case IDM_MENU_START:
                StartGame(hWnd);
                break;
            case IDM_MENU_CONFIG:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_CONFIG_DIALOG), hWnd, ConfigDlgProc);
                InvalidateRect(hWnd, nullptr, FALSE);
                break;
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        OnPaint(hWnd);
        break;
    case WM_LBUTTONDOWN:
        OnLButtonDown(hWnd, LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_KEYDOWN:
        OnKeyDown(hWnd, wParam);
        break;
    case WM_TIMER:
        if (wParam == 1 && g_aiTimerId)
        {
            KillTimer(hWnd, g_aiTimerId);
            g_aiTimerId = 0;
            ProcessAITurn(hWnd);
        }
        break;
    case WM_DESTROY:
        if (g_aiTimerId)
        {
            KillTimer(hWnd, g_aiTimerId);
        }
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

INT_PTR CALLBACK ConfigDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        {
            int radioId = IDC_COLOR_GREEN;
            if (g_bgColor == RGB(0, 0, 255)) radioId = IDC_COLOR_BLUE;
            else if (g_bgColor == RGB(255, 0, 0)) radioId = IDC_COLOR_RED;
            else if (g_bgColor == RGB(0, 0, 0)) radioId = IDC_COLOR_BLACK;
            CheckRadioButton(hDlg, IDC_COLOR_GREEN, IDC_COLOR_BLACK, radioId);
        }
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            if (wmId == IDOK)
            {
                if (IsDlgButtonChecked(hDlg, IDC_COLOR_GREEN) == BST_CHECKED)
                {
                    g_bgColor = RGB(0, 128, 0);
                }
                else if (IsDlgButtonChecked(hDlg, IDC_COLOR_BLUE) == BST_CHECKED)
                {
                    g_bgColor = RGB(0, 0, 200);
                }
                else if (IsDlgButtonChecked(hDlg, IDC_COLOR_RED) == BST_CHECKED)
                {
                    g_bgColor = RGB(180, 0, 0);
                }
                else if (IsDlgButtonChecked(hDlg, IDC_COLOR_BLACK) == BST_CHECKED)
                {
                    g_bgColor = RGB(0, 0, 0);
                }
                EndDialog(hDlg, IDOK);
                return (INT_PTR)TRUE;
            }
            else if (wmId == IDCANCEL)
            {
                EndDialog(hDlg, IDCANCEL);
                return (INT_PTR)TRUE;
            }
        }
        break;
    }
    return (INT_PTR)FALSE;
}
