#ifndef DRAW_IT_H
#define DRAW_IT_H

#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#include "war_span/skill.h"
#include "core.h"
#include "network.h"
// 窗口大小
#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 700
#define CELL_SIZE 80
#define BOARD_OFFSET_X 150
#define BOARD_OFFSET_Y 250

extern char inputRoomID[20];
    // 颜色定义
const COLORREF BACKGROUND_COLOR = RGB(20, 20, 40);
const COLORREF BOARD_COLOR = RGB(40, 40, 60);
const COLORREF CELL_COLOR = RGB(60, 60, 80);
const COLORREF CELL_BORDER_COLOR = RGB(100, 100, 150);
const COLORREF TEXT_COLOR = RGB(220, 220, 220);
const COLORREF HIGHLIGHT_COLOR = RGB(100, 150, 255);
const COLORREF ENEMY_COLOR = RGB(255, 100, 100);
const COLORREF KAR_COLOR = RGB(255, 215, 0);
const COLORREF SKILL_READY_COLOR = RGB(100, 255, 100);
const COLORREF SKILL_COOLDOWN_COLOR = RGB(255, 150, 50);
const COLORREF HP_COLOR = RGB(50, 200, 50);
const COLORREF TIME_COLOR = RGB(100, 200, 255);
const COLORREF BUTTON_COLOR = RGB(70, 70, 100);
const COLORREF BUTTON_HOVER_COLOR = RGB(90, 90, 130);
const COLORREF BUTTON_TEXT_COLOR = RGB(240, 240, 240);

const COLORREF GRAY_LIGHT = RGB(180, 180, 180);
const COLORREF GRAY_MEDIUM = RGB(120, 120, 120);
const COLORREF GRAY_DARK = RGB(80, 80, 80);


const COLORREF ORANGE = RGB(255, 150, 50);
const COLORREF PURPLE = RGB(180, 80, 220);


// 全局变量声明
extern GAME game;
extern enum GameState currentState;
extern bool gameRunning;
extern bool timeUp;
extern int selectedNation;
extern int currentTurn;
extern int targetEnemy;
extern int remainingTime;
extern int totalTime;
extern char playerName[50];     // 添加这个
extern char roomID[20];         // 添加这个
extern bool waitingForOpponent; // 添加这个

// 工具函数：转换char*到TCHAR*
TCHAR *charToTCHAR(const char *str)
{
    static TCHAR buffer[256];
#ifdef UNICODE
    MultiByteToWideChar(CP_ACP, 0, str, -1, buffer, 256);
#else
    strcpy(buffer, str);
#endif
    return buffer;
}


IMAGE imgMenu,imgenemy,imgcs,imgfield;

void initGame()
{
    loadimage(&imgMenu, _T("./source/picture/menu.jpeg"), WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&imgenemy, _T("./source/picture/enemy.png"), WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&imgcs, _T("./source/picture/choose.png"), WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&imgfield, _T("./source/picture/field.png"), WINDOW_WIDTH, WINDOW_HEIGHT);
}

// 图形界面函数实现
void drawButton(int x, int y, int w, int h, const char *text, bool hover)
{
    if (hover)
    {
        setfillcolor(BUTTON_HOVER_COLOR);
    }
    else
    {
        setfillcolor(BUTTON_COLOR);
    }
    setlinecolor(CELL_BORDER_COLOR);
    solidrectangle(x, y, x + w, y + h);
    settextcolor(BUTTON_TEXT_COLOR);
    settextstyle(20, 0, _T("Courier New"));
    int tx = x + (w - textwidth(charToTCHAR(text))) / 2;
    int ty = y + (h - textheight(charToTCHAR(text))) / 2;
    outtextxy(tx, ty, charToTCHAR(text));
}

bool pointInRect(int x, int y, int rectX, int rectY, int rectW, int rectH)
{
    return x >= rectX && x <= rectX + rectW && y >= rectY && y <= rectY + rectH;
}

void drawMainMenu()
{
    // 绘制背景
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();
    putimage(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, &imgMenu, 0, 0, SRCCOPY);

    // 标题
    setbkmode(TRANSPARENT);
    settextcolor(GRAY_LIGHT);
    settextstyle(48, 0, _T("Arial"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("NUMWAR")) / 2, 80, _T("NUMWAR"));

    settextstyle(16, 0, _T("Consolas"));
    settextcolor(RED);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Old soldiers never die; they just fade away.")) / 2,
              150,
              _T("Old soldiers never die; they just fade away."));

    // 按钮
    int buttonWidth = 200;
    int buttonHeight = 50;
    int startY = 250;
    int spacing = 70;

    MOUSEMSG m = {0};
    if (MouseHit())
        m = GetMouseMsg();

    // start game
    bool hoverStart = pointInRect(m.x, m.y,
                                  WINDOW_WIDTH / 2 - buttonWidth / 2, startY,
                                  buttonWidth, buttonHeight);
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY,
               buttonWidth, buttonHeight, "start game", hoverStart);

    // battle mode
    bool hoverOnline = pointInRect(m.x, m.y,
                                   WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing,
                                   buttonWidth, buttonHeight);
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing,
               buttonWidth, buttonHeight, "battle mode", hoverOnline);

    // show ranks
    bool hoverRank = pointInRect(m.x, m.y,
                                 WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 2,
                                 buttonWidth, buttonHeight);
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 2,
               buttonWidth, buttonHeight, "show ranks", hoverRank);

    // game settings（原 exit）
    bool hoverSettings = pointInRect(m.x, m.y,
                                     WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 3,
                                     buttonWidth, buttonHeight);
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 3,
               buttonWidth, buttonHeight, "game help", hoverSettings);
}

void drawGameSettings()
{
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();

    setbkmode(TRANSPARENT);
    settextcolor(GRAY_LIGHT);
    settextstyle(36, 0, _T("Arial"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("GAME HELP")) / 2,
              60, _T("GAME HELP"));

    settextstyle(18, 0, _T("Consolas"));
    settextcolor(WHITE);

    int x = 80;
    int y = 140;
    int dy = 30;

    outtextxy(x, y, _T("Innov:welcome to numwar."));
    outtextxy(x, y += dy, _T("the most IMPORTANT thing--when you sort the first line,press space to fire."));
    outtextxy(x, y += dy, _T("if you have fired,then you get 2 kar,5 health typically...?"));
    outtextxy(x, y += dy, _T("- kar: special resource for skills.press number to use them."));
    outtextxy(x, y += dy, _T("- enemy: total targets to destroy.when it goes to 0,you win."));
    outtextxy(x, y += dy, _T("- health: when it goes to 0,you lose."));
    outtextxy(x, y += dy, _T("remember,your rival may try to ATTACK you.be careful!"));

    y += dy * 2;
    settextcolor(RED);
    outtextxy(x, y, _T("Press ESC to go back"));

    // 也可以加一个“Back”按钮
}

void drawBoard()
{
    int boardSize = game.a * CELL_SIZE;
    int startX = BOARD_OFFSET_X;
    int startY = BOARD_OFFSET_Y;

    setfillcolor(BOARD_COLOR);
    solidrectangle(startX - 10, startY - 10, startX + boardSize + 10, startY + boardSize + 10);

    for (int i = 0; i < game.a; i++)
    {
        for (int j = 0; j < game.a; j++)
        {
            int cellX = startX + j * CELL_SIZE;
            int cellY = startY + i * CELL_SIZE;

            if (game.tu[i][j] == 0)
            {
                setfillcolor(HIGHLIGHT_COLOR);
            }
            else
            {
                setfillcolor(CELL_COLOR);
            }
            setlinecolor(CELL_BORDER_COLOR);
            solidrectangle(cellX, cellY, cellX + CELL_SIZE, cellY + CELL_SIZE);
            rectangle(cellX, cellY, cellX + CELL_SIZE, cellY + CELL_SIZE);

            // 绘制数字
            if (game.tu[i][j] != 0)
            {
                char numStr[10];
                sprintf(numStr, "%d", game.tu[i][j]);

                settextcolor(TEXT_COLOR);
                settextstyle(24, 0, _T("Courier New"));
                int tx = cellX + (CELL_SIZE - textwidth(charToTCHAR(numStr))) / 2;
                int ty = cellY + (CELL_SIZE - textheight(charToTCHAR(numStr))) / 2;
                outtextxy(tx, ty, charToTCHAR(numStr));
            }
        }
    }

    // 绘制第一行目标数字
    if (currentState == IN_GAME && game.a > 0)
    {
        settextstyle(16, 0, _T("Courier New"));
        settextcolor(HIGHLIGHT_COLOR);
        outtextxy(startX, startY - 40, _T("Target for FIRE:"));

        char targetStr[100] = "";
        for (int i = 0; i < game.a; i++)
        {
            char temp[10];
            sprintf(temp, "%d ", i + 1 + currentTurn * game.a);
            strcat(targetStr, temp);
        }
        outtextxy(startX, startY - 20, charToTCHAR(targetStr));
    }
}

void drawSkills()
{
    int startX = BOARD_OFFSET_X + game.a * CELL_SIZE + 50;
    int startY = BOARD_OFFSET_Y;
    int skillWidth = 280; 
    int skillHeight = 50;
    int spacing = 15;

    settextcolor(HIGHLIGHT_COLOR);
    settextstyle(22, 0, _T("Courier New"));
    outtextxy(startX, startY - 40, _T("Active Skills"));

    // 只统计激活的技能数量
    int activeSkillCount = 0;
    for (int i = 0; i < MAX_SKILLS; i++)
    {
        if (skillManager.skills[i].isActive)
        {
            activeSkillCount++;
        }
    }

    // 从 startY 开始绘制激活的技能
    int currentSkillY = startY;
    int skillIndex = 0;

    for (int i = 0; i < MAX_SKILLS; i++)
    {
        Skill *skill = &skillManager.skills[i];

        // 只处理激活的技能
        if (skill->isActive)
        {
            int skillY = currentSkillY + skillIndex * (skillHeight + spacing);
            skillIndex++;
            // 显示技能信息
            char skillText[100];
            if (skill->isReady)
            {
                sprintf(skillText, "%c. %s - READY", skill->vkCode, skill->name);
                settextcolor(RGB(255, 215, 0));
            }
            else
            {
                sprintf(skillText, "%c. %s - CD: %ds", skill->vkCode, skill->name, skill->remainingCD);
                settextcolor(CELL_BORDER_COLOR);
            }
            // 使用更大的字体显示技能信息
            settextstyle(16, 0, _T("Courier New")); // 从 12 增加到 16

            // 计算文本位置
            int tx = startX + 15; // 增加左边距
            int ty = skillY + (skillHeight - textheight(charToTCHAR(skillText))) / 2;
            outtextxy(tx, ty, charToTCHAR(skillText));
        }
    }
}

void drawStatus()
{
    int startX = 50;
    int startY = 50;

    settextcolor(TEXT_COLOR);
    settextstyle(16, 0, _T("Courier New"));

    char status[200];

    // 显示敌人数量
    settextcolor(ENEMY_COLOR);
    sprintf(status, "Enemies Left: %d", game.enemy - currentTurn);
    outtextxy(startX, startY, charToTCHAR(status));

    // 显示卡牌数量
    settextcolor(KAR_COLOR);
    sprintf(status, "Kars: %d", game.kar);
    outtextxy(startX, startY + 30, charToTCHAR(status));

    // 显示回合数
    settextcolor(HIGHLIGHT_COLOR);
    sprintf(status, "Turn: %d", currentTurn);
    outtextxy(startX, startY + 60, charToTCHAR(status));

    // 显示时间 - 使用你的时间系统
    int timeLeft = getTimeLeft();   // 使用你的getTimeLeft函数
    int totalTime = 45;

    settextcolor(TIME_COLOR);
    sprintf(status, "Health: %d", timeLeft);    
    outtextxy(startX, startY + 90, charToTCHAR(status));

    // 绘制时间条
    if (totalTime > 0)
    {
        if(timeLeft>45)
            timeLeft = 45;
        int barWidth = 200;
        int barHeight = 20;
        int barX = startX;
        int barY = startY + 120;

        // 背景条
        setfillcolor(RGB(60, 60, 80));
        solidrectangle(barX, barY, barX + barWidth, barY + barHeight);

        // 进度条
        float timeRatio = (float)timeLeft / totalTime;
        int fillWidth = (int)(barWidth * timeRatio);

        if (timeRatio > 0.3)
            setfillcolor(HP_COLOR);
        else if (timeRatio > 0.1)
            setfillcolor(RGB(255, 200, 50));
        else
            setfillcolor(ENEMY_COLOR);

        solidrectangle(barX, barY, barX + fillWidth, barY + barHeight);

        // 边框
        setlinecolor(CELL_BORDER_COLOR);
        rectangle(barX, barY, barX + barWidth, barY + barHeight);
    }
}
void drawButton2Lines(int x, int y, int w, int h,
                      const char *text1, const char *text2,
                      COLORREF bgColor, bool hover)
{
    // 按钮背景：使用传入的背景色，hover时稍微变亮
    COLORREF currentBg = hover ? RGB(
                                     min(255, GetRValue(bgColor) + 30),
                                     min(255, GetGValue(bgColor) + 30),
                                     min(255, GetBValue(bgColor) + 30))
                               : bgColor;

    setfillcolor(currentBg);
    solidrectangle(x, y, x + w, y + h);

    setlinecolor(RGB(100, 100, 120));
    rectangle(x, y, x + w, y + h);

    // 第一行文字（国家名）
    settextcolor(BUTTON_TEXT_COLOR);
    settextstyle(25, 0, _T("Courier New"));
    TCHAR *t1 = charToTCHAR(text1);
    int tx1 = x + (w - textwidth(t1)) / 2;
    int ty1 = y + h / 2 - textheight(t1) - 5; // 偏上
    outtextxy(tx1, ty1, t1);

    // 第二行文字（状态描述）
    settextstyle(14, 0, _T("Arial"));
    TCHAR *t2 = charToTCHAR(text2);
    int tx2 = x + (w - textwidth(t2)) / 2;
    int ty2 = y + h / 2 + 5; // 偏下
    outtextxy(tx2, ty2, t2);
}
void drawNationSelection()
{
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();
    putimage(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, &imgenemy, 0, 0, SRCCOPY);
    settextcolor(HIGHLIGHT_COLOR);
    settextstyle(36, 0, _T("Arial Black"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Choose Your Nation")) / 2, 80, _T("Choose Your Nation"));

    int buttonWidth = 250;
    int buttonHeight = 60;
    int startY = 200;
    int spacing = 80;

    MOUSEMSG m;
    if (MouseHit())
    {
        m = GetMouseMsg();
    }

    // 使用结构体存储两行文本和背景色
    struct NationInfo
    {
        const char *line1;
        const char *line2;
        COLORREF bgColor;
    };

    const NationInfo nations[] = {
        {"SOVIET", "order 227", RGB(255, 100, 50)},     // 橙红
        {"USA", "pedal to the metal", RGB(0, 100, 50)}, // 墨绿
        {"JAPAN", "home defense", RGB(255, 255, 200)},  // 黄白
        {"GERMANY", "grind fest", RGB(80, 80, 90)},     // 灰黑
        {"BRITAIN", "finest hour", RGB(200, 200, 150)}  // 灰黄
    };

    for (int i = 0; i < 5; i++)
    {
        int buttonY = startY + i * spacing;
        bool hover = pointInRect(m.x, m.y,
                                 WINDOW_WIDTH / 2 - buttonWidth / 2,
                                 buttonY, buttonWidth, buttonHeight);

        // 调用新的双行按钮绘制函数，传入背景色
        drawButton2Lines(WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY,
                         buttonWidth, buttonHeight,
                         nations[i].line1, nations[i].line2,
                         nations[i].bgColor, hover);
    }
}

// 辅助函数：绘制双行文本按钮，接受背景色参数

void drawOpponentInfo()
{
    if (!onlineMode)
        return;

    settextcolor(LIGHTGRAY);
    settextstyle(20, 0, _T("宋体"));

    // 绘制对手信息框
    setfillcolor(0x202020);
    solidrectangle(WINDOW_WIDTH - 250, 20, WINDOW_WIDTH - 20, 200); // 高度略增
    TCHAR progress[100];
    _stprintf(progress, _T("your opponent state:"));
    outtextxy(WINDOW_WIDTH - 240, 60, progress);

    _stprintf(progress, _T("turns: %d/%d"), opponentTurn, opponentEnemy);
    outtextxy(WINDOW_WIDTH - 240, 90, progress);

    _stprintf(progress, _T("kars: %d"), opponentKar);
    outtextxy(WINDOW_WIDTH - 240, 120, progress);

    _stprintf(progress, _T("health: %d"), opponentTimeLeft); // 新增
    outtextxy(WINDOW_WIDTH - 240, 150, progress);
}

// 添加联机模式选择界面
void drawOnlineMenu()
{
    cleardevice();

    // 标题
    settextcolor(YELLOW);
    settextstyle(48, 0, _T("宋体"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("battle mode")) / 2, 50, _T("battle mode"));

    // 按钮
    int buttonWidth = 200;
    int buttonHeight = 50;
    int startY = 200;
    int spacing = 70;

    // 创建房间按钮
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY, buttonWidth, buttonHeight,
               "create room", false);
    // 加入房间按钮
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing, buttonWidth, buttonHeight,
               "join room", false);
    // 返回按钮
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, startY + spacing * 2, buttonWidth, buttonHeight,
               "return", false);
    FlushBatchDraw();
}
void drawGameScreen()
{
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();
    drawOpponentInfo();
    // 绘制游戏标题
    settextcolor(HIGHLIGHT_COLOR);
    settextstyle(44, 0, _T("Arial"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("FRONTLINE")) / 2, 20, _T("FRONTLINE"));

    // 绘制状态信息
    drawStatus();

    // 绘制棋盘
    drawBoard();

    // 绘制技能列表
    drawSkills();

    // 绘制控制说明
    settextstyle(14, 0, _T("Consolas"));
    settextcolor(TEXT_COLOR);
    outtextxy(50, WINDOW_HEIGHT - 80, _T("Controls: W/A/S/D to move, SPACE to FIRE"));
}

void drawGameOver()
{
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();
    settextcolor(ENEMY_COLOR);
    settextstyle(48, 0, _T("Arial"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("YOU LOSE IN THE WAR.")) / 2, 150, _T("YOU LOSE IN THE WAR."));

    settextstyle(20, 0, _T("Consolas"));
    settextcolor(TEXT_COLOR);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Your headquarter was destroyed.")) / 2, 250,
            _T("Your headquarter was destroyed."));
    // 绘制继续按钮
    int buttonWidth = 200;
    int buttonHeight = 50;
    int buttonY = 400;

    MOUSEMSG m;
    if (MouseHit())
    {
        m = GetMouseMsg();
    }

    bool hoverContinue = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight);
    drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight, "Continue", hoverContinue);
}
void drawEnemyCountInput(void)
{
   
    // 绘制背景
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();

    putimage(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, &imgcs, 0, 0, SRCCOPY);

    // 绘制标题
    settextcolor(HIGHLIGHT_COLOR);
    settextstyle(36, 0, _T("Lucida Console"));
    outtextxy(10, 50, _T("Set Enemy Count"));

    // 绘制当前选择的敌人数量框
    int inputBoxWidth = 200;
    int inputBoxHeight = 60;
    int inputBoxX = WINDOW_WIDTH / 2 - inputBoxWidth / 2;
    int inputBoxY = 220;

    // 显示当前敌人数量
    char enemyCountText[20];
    sprintf(enemyCountText, "%d", targetEnemy);
    settextcolor(HIGHLIGHT_COLOR);
    settextstyle(32, 0, _T("Lucida Console"));
    int textX = inputBoxX + (inputBoxWidth - textwidth(charToTCHAR(enemyCountText))) / 2;
    int textY = inputBoxY + (inputBoxHeight - textheight(charToTCHAR(enemyCountText))) / 2;
    outtextxy(textX, textY, charToTCHAR(enemyCountText));

    // 绘制控制说明
    settextstyle(16, 0, _T("Consolas"));
    settextcolor(HIGHLIGHT_COLOR);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Press +/- to adjust, ENTER to confirm and esc to return")) / 2, 320,
              _T("Press +/- to adjust, ENTER to confirm and esc to return"));
}
void drawPlayerNameInput(void)
{
    // 使用全局变量
    extern char playerName[50];
    extern int nameLength;

    // 绘制背景
    setbkcolor(RGB(20, 30, 50));
    cleardevice();
    putimage(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, &imgfield, 0, 0, SRCCOPY);
    // 绘制标题
    settextcolor(RGB(255, 215, 0));
    settextstyle(48, 0, _T("Arial"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("VICTORY!")) / 2, 80, _T("VICTORY!"));

    // 显示输入的名字
    settextstyle(28, 0, _T("Arial"));
    settextcolor(RGB(240, 240, 240));

    if (nameLength > 0)
    {
        outtextxy(WINDOW_WIDTH / 2 - textwidth(charToTCHAR(playerName)) / 2, 200, charToTCHAR(playerName));
    }

    // 绘制提示
    settextstyle(18, 0, _T("Consolas"));
    settextcolor(RGB(180, 220, 255));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Enter your name (press ENTER to submit)")) / 2, 280,
              _T("Enter your name (press ENTER to submit)"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Press ESC to skip")) / 2, 320,
              _T("Press ESC to skip"));
}

void drawOnlineLobby()
{
    cleardevice();

    // 标题
    settextcolor(YELLOW);
    settextstyle(36, 0, _T("宋体"));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("field")) / 2, 50, _T("field"));

    // 显示房间信息
    settextstyle(24, 0, _T("宋体"));
    settextcolor(LIGHTGRAY);

    char roomInfo[100];
    sprintf(roomInfo, "room number: %s", roomID);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(charToTCHAR(roomInfo)) / 2, 150, charToTCHAR(roomInfo));

    if (waitingForOpponent)
    {
        settextcolor(RGB(255, 200, 50));
        outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("wait for rival...")) / 2, 280, _T("wait for rival..."));
    }
    else
    {
        settextcolor(SKILL_READY_COLOR);
        outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("ok.")) / 2, 280, _T("ok."));
    }

    // 显示对手信息（如果有）
    if (!waitingForOpponent)
    {
        int buttonWidth = 180;
        int buttonHeight = 50;
        int buttonY = 400;

        MOUSEMSG m;
        if (MouseHit())
        {
            m = GetMouseMsg();
        }

        bool hoverReady = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight);
        drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight, "ready", hoverReady);
    }

    // 离开房间按钮
    int buttonWidth = 150;
    int buttonHeight = 40;
    int buttonX = 50;
    int buttonY = 500;

    MOUSEMSG m;
    if (MouseHit())
    {
        m = GetMouseMsg();
    }

    bool hoverLeave = pointInRect(m.x, m.y, buttonX, buttonY, buttonWidth, buttonHeight);
    drawButton(buttonX, buttonY, buttonWidth, buttonHeight, "exit", hoverLeave);
}

void drawWaiting(){
    settextcolor(WHITE);
    settextstyle(30, 0, _T("Consolas"));
    outtextxy(100, 200, _T("please input the room number(for example R1234):"));
    outtextxy(100, 260, charToTCHAR(inputRoomID));
}

char readCharFromKeys(const char *keys, int keyCount, DWORD currentTime,DWORD &lastPressTime, int intervalMs)
{
    if (currentTime - lastPressTime < (DWORD)intervalMs)
        return 0;

    for (int i = 0; i < keyCount; ++i)
    {
        int vk = keys[i];
        if (GetAsyncKeyState(vk) & 0x8000)
        {
            lastPressTime = currentTime;
            return (char)vk;
        }
    }
    return 0;
}

#endif // DRAW_IT_H