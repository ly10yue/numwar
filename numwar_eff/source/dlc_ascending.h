#ifndef DLC_ASCENDING_H
#define DLC_ASCENDING_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#include "color.h"
#include "../core.h"
#include "../draw_it.h"

typedef struct
{
    char name[50];
    int en;
    int nations;
    time_t date;
} RankRecord;


void showRanks();
int compareRanks(const void *a, const void *b);

// 比较函数用于排序
int compareRanks(const void *a, const void *b)
{
    RankRecord *ra = (RankRecord *)a;
    RankRecord *rb = (RankRecord *)b;
    return rb->en - ra->en;
}


void saveRank(int nations, int en, const char *playerName)
{
    FILE *file = fopen("level.txt", "a");
    fprintf(file, "%s,%d,%d,%ld\n", playerName, en, nations, time(NULL));
    fclose(file);
}

void showRanks()
{
    // 清屏
    setbkcolor(RGB(20, 20, 40));
    cleardevice();

    // 显示标题
    settextcolor(RGB(255, 215, 0)); // 金色
    settextstyle(36, 0, _T("Arial"));
    setbkmode(TRANSPARENT);
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("NUMWAR RANKINGS")) / 2, 50, _T("NUMWAR RANKINGS"));

    // 显示国家选择提示
    settextstyle(18, 0, _T("Consolas"));
    settextcolor(RGB(220, 220, 220));
    outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("Choose Your Nation:")) / 2, 120, _T("Choose Your Nation:"));

    // 国家名称数组
    const char *nations[] = {
        "The Soviet Nation",
        "The United States",
        "JAPAN",
        "Germany",
        "British"};

    int selectedNation = -1;

    // 主循环，等待选择
    while (selectedNation == -1)
    {
        // 绘制国家选择按钮
        int buttonWidth = 300;
        int buttonHeight = 50;
        int startY = 170;
        int spacing = 15;

        if (MouseHit())
        {
            MOUSEMSG m = GetMouseMsg();
            for (int i = 0; i < 5; i++)
            {
                int buttonY = startY + i * (buttonHeight + spacing);
                bool hover = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight);

                // 绘制国家按钮
                drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight, nations[i], hover);

                // 如果点击了按钮
                if (hover && m.uMsg == WM_LBUTTONDOWN)
                {
                    selectedNation = i + 1;
                    Sleep(100);            
                    break;
                }
            }

            // 检查返回按钮
            int backButtonWidth = 200;
            int backButtonHeight = 45;
            int backButtonY = 520;
            bool hoverBack = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight);
            drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Menu", hoverBack);

            if (hoverBack && m.uMsg == WM_LBUTTONDOWN)
            {
                currentState = MAIN_MENU;
                return;
            }
        }
        else
        {
            // 没有鼠标点击时，只绘制按钮（无悬停效果）
            for (int i = 0; i < 5; i++)
            {
                int buttonY = startY + i * (buttonHeight + spacing);
                drawButton(WINDOW_WIDTH / 2 - buttonWidth / 2, buttonY, buttonWidth, buttonHeight, nations[i], false);
            }
            int backButtonWidth = 200;
            int backButtonHeight = 45;
            int backButtonY = 520;
            drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Menu", false);
        }

        FlushBatchDraw();
        Sleep(10);
    }

    char filepath[MAX_PATH];
    sprintf(filepath, "level.txt");

    FILE *file = fopen(filepath, "r");
    if (file == NULL)
    {
        // 显示无记录信息
        cleardevice();
        settextstyle(24, 0, _T("Consolas"));
        settextcolor(RGB(255, 100, 100));
        outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("No records found!")) / 2, 250, _T("No records found!"));

        // 绘制返回按钮
        int backButtonWidth = 200;
        int backButtonHeight = 45;
        int backButtonY = 350;

        while (true)
        {
            if (MouseHit())
            {
                MOUSEMSG m = GetMouseMsg();
                bool hoverBack = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight);
                drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Rankings", hoverBack);

                if (hoverBack && m.uMsg == WM_LBUTTONDOWN)
                {
                    // 重新显示国家选择
                    showRanks();
                    return;
                }
            }
            else
            {
                drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Rankings", false);
            }
            FlushBatchDraw();
            Sleep(10);
        }
        return;
    }

    RankRecord records[100];
    int count = 0;
    char rline[256];

    // 读取所有记录
    while (fgets(rline, sizeof(rline), file) && count < 100)
    {
        char name[50];
        int en_val, nations_val;
        time_t date_val;
        int ex = -1;

        // 清理换行符
        rline[strcspn(rline, "\n")] = 0;

        sscanf(rline, "%49[^,],%d,%d,%ld,%d", name, &en_val, &nations_val, &date_val);
        
            if (nations_val == selectedNation)
            {
                strcpy(records[count].name, name);
                records[count].en = en_val;
                records[count].nations = nations_val;
                records[count].date = date_val;
                count++;
            }
        
    }
    fclose(file);

    if (count == 0)
    {
        // 显示无记录信息
        cleardevice();
        settextstyle(24, 0, _T("Consolas"));
        settextcolor(RGB(255, 100, 100));
        outtextxy(WINDOW_WIDTH / 2 - textwidth(_T("No records found for this nation!")) / 2, 250, _T("No records found for this nation!"));
        int backButtonWidth = 200;
        int backButtonHeight = 45;
        int backButtonY = 350;
        while (true)
        {
            if (MouseHit())
            {
                MOUSEMSG m = GetMouseMsg();
                bool hoverBack = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight);
                drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Rankings", hoverBack);

                if (hoverBack && m.uMsg == WM_LBUTTONDOWN)
                {
                    // 重新显示国家选择
                    showRanks();
                    return;
                }
            }
            else
            {
                drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Rankings", false);
            }
            FlushBatchDraw();
            Sleep(10);
        }
        return;
    }
    qsort(records, count, sizeof(RankRecord), compareRanks);
    bool returnToSelection = false;
    while (!returnToSelection)
    {
        cleardevice();

        settextcolor(RGB(100, 200, 255));
        settextstyle(32, 0, _T("Arial"));
        setbkmode(TRANSPARENT);

        // 国家名称显示
        const char *nationality;
        switch (selectedNation)
        {
        case 1:
            nationality = "The Soviet Nation";
            break;
        case 2:
            nationality = "The United States";
            break;
        case 3:
            nationality = "JAPAN";
            break;
        case 4:
            nationality = "Germany";
            break;
        case 5:
            nationality = "British";
            break;
        default:
            nationality = "Unknown";
        }

        char title[100];
        sprintf(title, "%s Ranklist", nationality);
        outtextxy(WINDOW_WIDTH / 2 - textwidth(charToTCHAR(title)) / 2, 40, charToTCHAR(title));

        // 显示排行榜表格标题
        int tableStartY = 100;
        int rowHeight = 30;

        settextstyle(20, 0, _T("Consolas"));
        settextcolor(RGB(180, 180, 255));

        // 列标题
        outtextxy(100, tableStartY, _T("Rank"));
        outtextxy(200, tableStartY, _T("Name"));
        outtextxy(500, tableStartY, _T("Enemies"));
        outtextxy(700, tableStartY, _T("Date"));

        // 绘制分隔线
        setlinecolor(RGB(100, 100, 150));
        line(50, tableStartY + 30, WINDOW_WIDTH - 50, tableStartY + 30);

        // 显示前10名记录
        int display_count = (count > 10) ? 10 : count;

        for (int i = 0; i < display_count; i++)
        {
            int rowY = tableStartY + 50 + i * rowHeight;

            // 设置不同行的颜色
            if (i < 3) // 前三名特殊颜色
            {
                if (i == 0)
                    settextcolor(RGB(255, 215, 0)); // 第一名：金色
                else if (i == 1)
                    settextcolor(RGB(200, 200, 200)); // 第二名：银色
                else
                    settextcolor(RGB(205, 127, 50)); // 第三名：铜色
            }
            else
            {
                settextcolor(RGB(220, 220, 220));
            }

            // 显示排名
            char rankStr[10];
            sprintf(rankStr, "%d.", i + 1);
            outtextxy(100, rowY, charToTCHAR(rankStr));

            // 显示名字（截断过长名字）
            char displayName[20];
            strncpy(displayName, records[i].name, 15);
            displayName[15] = '\0';
            if (strlen(records[i].name) > 15)
            {
                strcpy(displayName + 12, "...");
            }
            outtextxy(200, rowY, charToTCHAR(displayName));

            // 显示敌人数量
            char enStr[20];
            sprintf(enStr, "%d", records[i].en);
            outtextxy(500, rowY, charToTCHAR(enStr));

            // 显示日期
            char dateStr[20];
            struct tm *timeinfo = localtime(&records[i].date);
            strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", timeinfo);
            outtextxy(700, rowY, charToTCHAR(dateStr));

        }

        // 显示总记录数
        settextstyle(16, 0, _T("Consolas"));
        settextcolor(RGB(150, 200, 150));

        char countStr[50];
        sprintf(countStr, "Total records: %d", count);
        outtextxy(WINDOW_WIDTH / 2 - textwidth(charToTCHAR(countStr)) / 2, 450, charToTCHAR(countStr));

        int messageY = 490;

        // 绘制返回按钮
        int backButtonWidth = 200;
        int backButtonHeight = 45;
        int backButtonY = 550;

        if (MouseHit())
        {
            MOUSEMSG m = GetMouseMsg();
            bool hoverBack = pointInRect(m.x, m.y, WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight);
            drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Rankings", hoverBack);

            if (hoverBack && m.uMsg == WM_LBUTTONDOWN)
            {
                // 重新显示国家选择
                showRanks();
                return;
            }
        }
        else
        {
            drawButton(WINDOW_WIDTH / 2 - backButtonWidth / 2, backButtonY, backButtonWidth, backButtonHeight, "Back to Rankings", false);
        }

        FlushBatchDraw();
        Sleep(10);
    }
}


#endif // DLC_ASCENDING_H