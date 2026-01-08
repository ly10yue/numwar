#ifndef GAME_INIT_H
#define GAME_INIT_H
// 在文件开头添加宏定义
#define _WIN32_WINNT 0x0601 // Windows 7 or later
#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS


// 网络头文件必须在 windows.h 之前
#include <winsock2.h>
#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <queue>
#include <mutex>
#include <string>

#define _MBCS // 使用多字节字符集
#undef _UNICODE
#undef UNICODE

// C++11兼容的头文件
#include <cstdlib>
#include <cstring>
#include <cstdio>

// 包含原有的头文件
#include "war_span/skill.h"
#include "war_span/nation.h"

#include "source/dlc_time.h"
#include "source/dlc_ascending.h"
#include "source/color.h"
#include "draw_it.h"
#include "core.h"
#include "network.h"

#include "war_span/skill_in.h"
#include "war_span/dlc_error.h"
#include "warmusic.h"
#include <shellapi.h>


extern GAME game;
int nameLength = 0;
int inputRoomLen = 0;

void fire(int turn)
{
    int r = game.a;
    int cs[r];
    randin(cs, r);
    for (int i = 0; i < game.a; i++)
    {
        game.tu[0][i] = cs[i] + game.a * game.a + turn * game.a;
    }
    return;
}

int firejudge(int turn)
{
    for (int i = 0; i < game.a; i++)
    {
        if (game.tu[0][i] != i + 1 + turn * game.a)
            return 0;
    }
    return 1;
}

void startNewGame()
{
    
    // 初始化游戏
    game.a = 3;
    game.kar = 0;
    game.nation = selectedNation;
    game.enemy = targetEnemy;
    currentTurn = 0;

    // 初始化棋盘
    int r = game.a * game.a;
    int cs[r];
    randin(cs, r);
    int cou = 0;

    for (int i = 0; i < game.a; i++)
    {
        for (int j = 0; j < game.a; j++)
        {
            game.tu[i][j] = cs[cou];
            cou++;
            if (game.tu[i][j] == 0)
            {
                game.ind[0] = i;
                game.ind[1] = j;
            }
        }
    }
    set_time(game.a * game.a * 5);
    initializeTimer();
    startTimer();
    choosenation(game.nation);
    openskill();
    currentState = IN_GAME;
    timeUp = false;
    if (game.nation == 1)
    {
        game.kar += 5;
        addTime(30);
    }
}

void clean()
{
    currentState = MAIN_MENU;
    timeUp = false;
    currentTurn = 0;
    game.kar = 0;
}

int mainlaunch()
{
    playMenuBgm();
    // 初始化图形窗口
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT, EW_SHOWCONSOLE);
    BeginBatchDraw();
    initGame();
    // 性能优化变量
    static GameState lastState = MAIN_MENU;
    static int lastTurn = 0;
    static int lastKar = 0;
    static int lastEnemy = 0;
    static int lastTimeLeft = 0;

    // 键盘状态跟踪变量
    static DWORD lastWPress = 0;
    static DWORD lastSPress = 0;
    static DWORD lastAPress = 0;
    static DWORD lastDPress = 0;
    static DWORD lastSpacePress = 0;
    // 主游戏循环
    while (gameRunning)
    {
        if (onlineMode && !network.isConnected())
        {
            onlineMode = false;
            currentState = MAIN_MENU;
            needsRedraw = true;
        }

        // 收消息
        if (onlineMode && network.isConnected())
            handleNetworkCommunication();

        static DWORD lastSendTime = 0;
        DWORD currentTime = GetTickCount();
        if (onlineMode && network.isConnected() && currentTime - lastSendTime > 100)
        {
            sendGameData();
            lastSendTime = currentTime;
        }
        switch (currentState)
        {
        case IN_GAME:
        {
            if ((GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState('w') & 0x8000) &&
                currentTime - lastWPress > 200)
            {
                if (game.ind[0] < game.a - 1)
                {
                    game.tu[game.ind[0]][game.ind[1]] = game.tu[game.ind[0] + 1][game.ind[1]];
                    game.tu[game.ind[0] + 1][game.ind[1]] = 0;
                    game.ind[0]++;
                    needsRedraw = true;
                }
                playClick();
                lastWPress = currentTime;
            }

            if ((GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState('s') & 0x8000) &&
                currentTime - lastSPress > 200)
            {
                if (game.ind[0])
                {
                    game.tu[game.ind[0]][game.ind[1]] = game.tu[game.ind[0] - 1][game.ind[1]];
                    game.tu[game.ind[0] - 1][game.ind[1]] = 0;
                    game.ind[0]--;
                    needsRedraw = true;
                }
                playClick();
                lastSPress = currentTime;
            }

            if ((GetAsyncKeyState('A') & 0x8000 || GetAsyncKeyState('a') & 0x8000) &&
                currentTime - lastAPress > 200)
            {
                if (game.ind[1] < game.a - 1)
                {
                    game.tu[game.ind[0]][game.ind[1]] = game.tu[game.ind[0]][game.ind[1] + 1];
                    game.tu[game.ind[0]][game.ind[1] + 1] = 0;
                    game.ind[1]++;
                    needsRedraw = true;
                }
                playClick();
                lastAPress = currentTime;
            }

            if ((GetAsyncKeyState('D') & 0x8000 || GetAsyncKeyState('d') & 0x8000) &&
                currentTime - lastDPress > 200)
            {
                if (game.ind[1])
                {
                    game.tu[game.ind[0]][game.ind[1]] = game.tu[game.ind[0]][game.ind[1] - 1];
                    game.tu[game.ind[0]][game.ind[1] - 1] = 0;
                    game.ind[1]--;
                    needsRedraw = true;
                }
                playClick();
                lastDPress = currentTime;
            }

            if ((GetAsyncKeyState(VK_SPACE) & 0x8000) &&
                currentTime - lastSpacePress > 500)
            {
                if (firejudge(currentTurn))
                {
                    int iderror = rand() % 100;
                    error(iderror);
                    playFireSound();
                    fire(currentTurn);
                    currentTurn++;
                    game.kar += 2;
                    addTime(5);
                    handle();
                    needsRedraw = true;

                    if (currentTurn >= game.enemy)
                    {
                        if (onlineMode && network.isConnected())
                        {
                            network.sendString("GAME_OVER|WIN"); // 简单发一条结果
                        }
                        currentState = INPUT_PLAYER_NAME;
                        needsRedraw = true;
                    }
                }
                lastSpacePress = currentTime;
            }

            static DWORD lastSkillPress[MAX_SKILLS] = {0};
            static DWORD lastCDUpdate = 0;

            checkSkillKeys(currentTime, selectedNation);
            updateSkillCooldowns(currentTime, needsRedraw);

            // 3. 检查时间是否用尽
            if (isTimeUp())
            {
                if (onlineMode && network.isConnected())
                {
                    // 通知服务器自己失败
                    network.sendString("GAME_OVER|LOSE");
                }
                timeUp = true;
                currentState = GAME_OVER;
                needsRedraw = true;
            }
            
            break;
        }
        case ONLINE_SET_ENEMY:
        {
            if (!isRoomCreator)
                break;

            if (GetAsyncKeyState(VK_ADD) & 0x8000 || GetAsyncKeyState('+') & 0x8000)
            {
                static DWORD lastPlusPress = 0;
                if (currentTime - lastPlusPress > 200)
                {
                    targetEnemy +=30;
                    needsRedraw = true;
                    lastPlusPress = currentTime;
                }
            }
            else if (GetAsyncKeyState(VK_SUBTRACT) & 0x8000 || GetAsyncKeyState('-') & 0x8000)
            {
                static DWORD lastMinusPress = 0;
                if (currentTime - lastMinusPress > 200)
                {
                    if (targetEnemy > 0)
                        targetEnemy -=10;
                    needsRedraw = true;
                    lastMinusPress = currentTime;
                }
            }
            else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                static DWORD lastEnterPress = 0;
                if (currentTime - lastEnterPress > 300)
                {
                    if (onlineMode && network.isConnected())
                    {
                        char buf[64];
                        sprintf(buf, "HOST_SETTINGS|%d|%d", hostNation, targetEnemy);
                        network.sendString(buf);
                    }
                    lastEnterPress = currentTime;
                }
            }
            else if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                static DWORD lastEscPress = 0;
                if (currentTime - lastEscPress > 300)
                {
                    currentState = ONLINE_CHOOSE_NATION; // 返回上一步
                    needsRedraw = true;
                    lastEscPress = currentTime;
                }
            }
            break;
        }
        case INPUT_ENEMY_COUNT:
        {
            if (GetAsyncKeyState(VK_ADD) & 0x8000 || GetAsyncKeyState('+') & 0x8000)
            {
                static DWORD lastPlusPress = 0;
                if (currentTime - lastPlusPress > 200)
                {
                    targetEnemy += 10;
                    needsRedraw = true;
                    lastPlusPress = currentTime;
                }
            }
            else if (GetAsyncKeyState(VK_SUBTRACT) & 0x8000 || GetAsyncKeyState('-') & 0x8000)
            {
                static DWORD lastMinusPress = 0;
                if (currentTime - lastMinusPress > 200)
                {
                    targetEnemy -= 3;
                    needsRedraw = true;
                    lastMinusPress = currentTime;
                }
            }
            else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                static DWORD lastEnterPress = 0;
                if (currentTime - lastEnterPress > 300)
                {
                    // 开始游戏
                    startNewGame();
                    currentState = IN_GAME;
                    needsRedraw = true;
                    lastEnterPress = currentTime;
                }
            }
            else if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                static DWORD lastEscPress = 0;
                if (currentTime - lastEscPress > 300)
                {
                    // 返回国家选择
                    currentState = NATION_SELECTION;
                    needsRedraw = true;
                    lastEscPress = currentTime;
                }
            }
            break;
        }
        case INPUT_PLAYER_NAME:
        {
            // ESC 返回主菜单
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                static DWORD lastEscPress = 0;
                if (currentTime - lastEscPress > 300)
                {
                    currentState = MAIN_MENU;
                    nameLength = 0;
                    playerName[0] = '\0';
                    needsRedraw = true;
                    lastEscPress = currentTime;
                }
            }
            // ENTER 提交 - 这是正确的位置
            else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                static DWORD lastEnterPress = 0;
                if (currentTime - lastEnterPress > 300)
                {
                    if (nameLength > 0)
                    {
                        // 保存到排行榜
                        saveRank(game.nation, targetEnemy, playerName);
                    }
                    else
                    {
                        saveRank(game.nation, targetEnemy, "Anonymous");
                    }

                    currentState = MAIN_MENU;
                    nameLength = 0;
                    playerName[0] = '\0';
                    needsRedraw = true;
                    lastEnterPress = currentTime;
                }
            }

            else if (GetAsyncKeyState(VK_BACK) & 0x8000)
            {
                static DWORD lastBackPress = 0;
                if (currentTime - lastBackPress > 100)
                {
                    if (nameLength > 0)
                    {
                        nameLength--;
                        playerName[nameLength] = '\0';
                        needsRedraw = true;
                    }
                    lastBackPress = currentTime;
                }
            }

            else if (nameLength < 20)
            {
                static DWORD lastCharPress = 0; // 所有字母数字共用一个防抖
                static DWORD lastSpacePress = 0;

                char ch = 0;

                // 1) 大写字母 A-Z
                char upperKeys[26];
                for (int i = 0; i < 26; ++i)
                    upperKeys[i] = 'A' + i;

                ch = readCharFromKeys(upperKeys, 26, currentTime, lastCharPress, 200);

                // 2) 小写字母 a-z（如果还没读到）
                if (!ch)
                {
                    char lowerKeys[26];
                    for (int i = 0; i < 26; ++i)
                        lowerKeys[i] = 'a' + i;

                    ch = readCharFromKeys(lowerKeys, 26, currentTime, lastCharPress, 200);
                }

                // 3) 数字 0-9（如果还没读到）
                if (!ch)
                {
                    char digitKeys[10];
                    for (int i = 0; i < 10; ++i)
                        digitKeys[i] = '0' + i;

                    ch = readCharFromKeys(digitKeys, 10, currentTime, lastCharPress, 200);
                }

                // 如果读到了某个字符，就追加到名字里
                if (ch)
                {
                    playerName[nameLength++] = ch;
                    playerName[nameLength] = '\0';
                    needsRedraw = true;
                }

                // 4) 空格（单独用更长的防抖间隔）
                if (GetAsyncKeyState(VK_SPACE) & 0x8000)
                {
                    if (currentTime - lastSpacePress > 250 && nameLength < 20)
                    {
                        playerName[nameLength++] = ' ';
                        playerName[nameLength] = '\0';
                        needsRedraw = true;
                        lastSpacePress = currentTime;
                    }
                }
            }

            break;
        }
        case ONLINE_MENU:
        {
            drawOnlineMenu();
            break;
        }
        case ONLINE_WAITING:
        {
            // 简单示例：按 ESC 返回
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                static DWORD lastEsc = 0;
                if (currentTime - lastEsc > 300)
                {
                    currentState = ONLINE_MENU;
                    inputRoomLen = 0;
                    inputRoomID[0] = '\0';
                    needsRedraw = true;
                    lastEsc = currentTime;
                }
            }
            // 回车：调用 joinRoom
            else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                static DWORD lastEnter = 0;
                if (currentTime - lastEnter > 300 && inputRoomLen > 0)
                {
                    joinRoom(inputRoomID);
                    lastEnter = currentTime;
                }
            }
            // 输入字符：R / 0-9
            else if (inputRoomLen < 10)
            {
                for (int k = '0'; k <= '9'; ++k)
                {
                    if (GetAsyncKeyState(k) & 0x8000)
                    {
                        static DWORD lastKey = 0;
                        if (currentTime - lastKey > 150)
                        {
                            inputRoomID[inputRoomLen++] = (char)k;
                            inputRoomID[inputRoomLen] = '\0';
                            needsRedraw = true;
                            lastKey = currentTime;
                        }
                    }
                }
                if (GetAsyncKeyState('R') & 0x8000 || GetAsyncKeyState('r') & 0x8000)
                {
                    static DWORD lastKey = 0;
                    if (currentTime - lastKey > 150)
                    {
                        inputRoomID[inputRoomLen++] = 'R';
                        inputRoomID[inputRoomLen] = '\0';
                        needsRedraw = true;
                        lastKey = currentTime;
                    }
                }
            }
            break;
        }
        case GAME_SETTINGS:
        //case NATION_SELECTION:
        {
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
                static DWORD lastEsc = 0;
                if (GetTickCount() - lastEsc > 300) {
                    currentState = MAIN_MENU;
                    needsRedraw = true;
                    lastEsc = GetTickCount();
                }
            } break;
        } 
        default:
            break;
        }
        MOUSEMSG mouseMsg;
        if (PeekMouseMsg(&mouseMsg) && mouseMsg.uMsg == WM_LBUTTONDOWN)
        {
            switch (currentState)
            {
            case INPUT_ENEMY_COUNT:
            {
                int buttonWidth = 180;
                int buttonHeight = 50;
                int buttonY = 400;

                // 点击开始战斗按钮
                if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight))
                {
                    startNewGame();
                    currentState = IN_GAME;
                    needsRedraw = true;
                }
                break;
            }
            case ONLINE_MENU:
            {
                int buttonWidth = 200;
                int buttonHeight = 50;
                int startY = 200;
                int spacing = 70;

                if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, startY,
                                buttonWidth, buttonHeight))
                {
                    createRoom();
                }
                else if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2,
                                     startY + spacing, buttonWidth, buttonHeight))
                {
                    currentState = ONLINE_WAITING; // 需要先输入房间号
                    needsRedraw = true;
                }
                else if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2,
                                     startY + spacing * 2, buttonWidth, buttonHeight))
                {
                    currentState = MAIN_MENU;
                    needsRedraw = true;
                }
                break;
            }
            case ONLINE_LOBBY:
            {
                int buttonWidth = 150;
                int buttonHeight = 40;
                int leaveButtonX = 50;
                int leaveButtonY = 500;

                // 离开房间按钮
                if (pointInRect(mouseMsg.x, mouseMsg.y, leaveButtonX, leaveButtonY, buttonWidth, buttonHeight))
                {
                    onlineMode = false;
                    network.disconnect();
                    currentState = ONLINE_MENU;
                    needsRedraw = true;
                }

                // 准备游戏按钮（如果没有在等待对手）
                if (!waitingForOpponent)
                {
                    int readyButtonWidth = 180;
                    int readyButtonHeight = 50;
                    int readyButtonY = 400;

                    if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - readyButtonWidth / 2,
                                    readyButtonY, readyButtonWidth, readyButtonHeight))
                    {
                        // 发送准备状态（不要带参数）
                        if (network.sendReady(true))
                        {
                            selfReady = true;
                            needsRedraw = true;
                        }
                    }
                }
                break;
            }
            case INPUT_PLAYER_NAME:
            {
                // 使用全局变量
                extern char playerName[50];
                extern int nameLength;

                int buttonWidth = 180;
                int buttonHeight = 50;
                int buttonY = 500;

                // 提交按钮
                if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight))
                {
                    if (nameLength > 0)
                    {
                        saveRank(game.nation, targetEnemy, playerName);
                    }
                    else
                    {
                        saveRank(game.nation, targetEnemy, "Anonymous");
                    }
                    currentState = MAIN_MENU;
                    nameLength = 0;
                    playerName[0] = '\0';
                    needsRedraw = true;
                }
                break;
            }
            case MAIN_MENU:
            {
                int buttonWidth = 200;
                int buttonHeight = 50;
                int startY = 250;
                int spacing = 70;

                if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, startY, buttonWidth, buttonHeight))
                {
                    currentState = NATION_SELECTION;
                    needsRedraw = true;
                }
                else if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing, buttonWidth, buttonHeight))
                {
                    currentState = ONLINE_MENU;
                    needsRedraw = true;
                }
                else if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 2, buttonWidth, buttonHeight))
                {
                    currentState = SHOW_RANKINGS;
                    needsRedraw = true;
                }
                else if (pointInRect(mouseMsg.x, mouseMsg.y,
                                     WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 3,
                                     buttonWidth, buttonHeight))
                {
                    currentState = GAME_SETTINGS;
                    needsRedraw = true;
                }
                break;
            }

            case NATION_SELECTION:
            {
                int buttonWidth = 250;
                int buttonHeight = 60;
                int startY = 200;
                int spacing = 80;

                for (int i = 0; i < 5; i++)
                {
                    int buttonY = startY + i * spacing;
                    if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight))
                    {
                        selectedNation = i + 1;
                        targetEnemy = 80;                 // 设置默认值
                        currentState = INPUT_ENEMY_COUNT; // 跳转到输入敌人数量界面
                        needsRedraw = true;
                        break;
                    }
                }
                break;
            }
            case ONLINE_CHOOSE_NATION:
            {
                int buttonWidth = 250;
                int buttonHeight = 60;
                int startY = 200;
                int spacing = 80;

                for (int i = 0; i < 5; i++)
                {
                    int buttonY = startY + i * spacing;
                    if (pointInRect(mouseMsg.x, mouseMsg.y,
                                    WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY,
                                    buttonWidth, buttonHeight))
                    {
                        selectedNation = i + 1;
                        if (isRoomCreator)
                        {
                            hostNation = selectedNation;
                            if (onlineMode && network.isConnected())
                            {
                                char buf[32];
                                sprintf(buf, "HOST_NATION|%d", hostNation);
                                network.sendString(buf);
                            }
                            currentState = ONLINE_SET_ENEMY;
                        }
                        else
                        {
                            guestNation = selectedNation;
                        }
                        needsRedraw = true;
                        break;
                    }
                }
                break;
            }
            case GAME_OVER:
            {
                int buttonWidth = 200;
                int buttonHeight = 50;
                int buttonY = 400;

                if (pointInRect(mouseMsg.x, mouseMsg.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight))
                {
                    currentState = MAIN_MENU;
                    clean();
                    needsRedraw = true;
                }
                break;
            }
            case SHOW_RANKINGS:
                showRanks(); // 调用图形化的排行榜显示
                break;
            }
            // 清空鼠标消息队列
            while (MouseHit())
            {
                GetMouseMsg();
            }
        }
        if (currentState != lastState)
        {
            if (currentState == IN_GAME)
                stopAllSound();
            needsRedraw = true;
            lastState = currentState;
        }
        if (currentState == IN_GAME)
        {
            int currentTimeLeft = getTimeLeft();
            int currentEnemyLeft = game.enemy - currentTurn;

            if (currentTurn != lastTurn ||
                game.kar != lastKar ||
                currentEnemyLeft != lastEnemy ||
                currentTimeLeft != lastTimeLeft)
            {
                needsRedraw = true;
                lastTurn = currentTurn;
                lastKar = game.kar;
                lastEnemy = currentEnemyLeft;
                lastTimeLeft = currentTimeLeft;
            }
        }
        if (needsRedraw)
        {
            cleardevice(); // 清屏
            switch (currentState)
            {
            case MAIN_MENU:
                drawMainMenu();
                break;
            case NATION_SELECTION:
                drawNationSelection();
                break;
            case ONLINE_MENU:
                drawOnlineMenu();
                break;
            case ONLINE_LOBBY:
                drawOnlineLobby();
                break;
            case INPUT_ENEMY_COUNT:
                drawEnemyCountInput();
                break;
            case IN_GAME:
                drawGameScreen();
                break;
            case GAME_OVER:
                playoverBgm();
                drawGameOver();
                break;
            case INPUT_PLAYER_NAME:
                drawPlayerNameInput();
                playvictoryBgm();
                break;
            case SHOW_RANKINGS:
                showRanks();
                break;
            case ONLINE_PLAYING:
                drawGameScreen();
                break;
            case ONLINE_WAITING:
                drawWaiting();
                break;
            case ONLINE_CHOOSE_NATION:
                drawNationSelection();
                break;
            case ONLINE_SET_ENEMY:
                drawEnemyCountInput(); // 复用现有敌人数界面
                break;
            case GAME_SETTINGS:
                drawGameSettings();
                break;
            }
            FlushBatchDraw();
            needsRedraw = false; // 重置重绘标志
        }
        else
            Sleep(16);
    }
    EndBatchDraw();
    clean();
    closegraph();
    return 0;
}

#endif // GAME_INIT_H