#ifndef CORE_H
#define CORE_H

#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 700
#define max(a,b) (a>b?a:b)
#define min(a, b) (a < b ? a : b)

#include <graphics.h> // 添加图形库头文件


char playerName[50] = "";
DWORD lastKeyPress[256] = {0};
char inputRoomID[20] = "";
DWORD lastRoomCheckTime = 0;
int targetEnemy = 50;


int hostNation = 0;
int guestNation = 0; 
bool bothNationSet = false;
bool hostSettingsSent = false;

typedef struct gameruler
{
    int a;
    int enemy;
    int tu[10][10];
    int ind[2];
    int kar;
    int nation;
} GAME;

GAME game;

enum GameState
{
    MAIN_MENU,
    NATION_SELECTION,
    INPUT_ENEMY_COUNT,
    IN_GAME,
    GAME_OVER,
    INPUT_PLAYER_NAME,
    SHOW_RANKINGS,
    ONLINE_MENU,
    JOIN_ROOM,
    ONLINE_LOBBY,   // 联机大厅
    ONLINE_WAITING, // 等待对手
    ONLINE_PLAYING, // 联机游戏中
    ONLINE_CHOOSE_NATION,
    ONLINE_SET_ENEMY,
    GAME_SETTINGS
};

void randin(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = i;
    }
    for (int i = size - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void clean(void);

void shakeWindow(int amplitude = 8, int times = 10, int delayMs = 15)
{
    HWND hWnd = GetHWnd();
    if (!hWnd)
        return;

    RECT rc;
    if (!GetWindowRect(hWnd, &rc))
        return;

    int originalX = rc.left;
    int originalY = rc.top;

    for (int i = 0; i < times; ++i)
    {
        int offsetX = (i % 2 == 0) ? amplitude : -amplitude;
        int offsetY = (i % 3 == 0) ? amplitude / 2 : -amplitude / 2;

        SetWindowPos(hWnd, NULL,
                     originalX + offsetX,
                     originalY + offsetY,
                     0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

        Sleep(delayMs);
    }

    SetWindowPos(hWnd, NULL,
                 originalX, originalY,
                 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}



#endif // CORE_H