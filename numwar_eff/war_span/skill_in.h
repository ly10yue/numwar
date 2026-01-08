#ifndef SKILL_IN_H
#define SKILL_IN_H

#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "skill.h"
#include "nation.h"

#include "../source/dlc_time.h"
#include "../core.h"

extern GAME game;
int activate[10];
const char *skill_names[10] = {NULL};
int skill_weights[10] = {0};
int skc[1];

void isk(int i);
void dsk(int i);
int randomSkillByWeight()
{
    int totalWeight = 0;

    for (int i = 1; i <= SNUM; i++)
    {
        if (!activate[i])
        {
            totalWeight += skill_weights[i];
        }
    }

    if (totalWeight == 0)
        return -1;

    int rnd = rand() % totalWeight;
    int sum = 0;

    for (int i = 1; i <= SNUM; i++)
    {
        if (!activate[i])
        {
            sum += skill_weights[i];
            if (rnd < sum)
            {
                return i;
            }
        }
    }
    return -1;
}

void ranadd()
{
    int id = randomSkillByWeight();
    if (id != -1)
    {
        isk(id);
    }
    if (game.nation == 5)
        addTime(5);
    if (game.nation == 3)
        game.enemy -= 2;
    if (game.nation == 2)
        game.kar += 1;
}

void skill_ExtraHealth()
{
    if (game.kar < 2)
        return;
    game.kar -= 2;
    addTime(30);
    ranadd();
    dsk(1);
}

void skill_Exchange()
{
    if (game.kar < 2)
        return;
    game.kar -= 2;
    for (int i = 0; i < game.a; i++)
    {
        for (int j = 0; j < game.a - 1; j++)
        {
            int minIdx = j;
            for (int k = j + 1; k < game.a; k++)
            {
                if (game.tu[i][k] < game.tu[i][minIdx])
                {
                    minIdx = k;
                }
            }
            if (minIdx != j)
            {
                int temp = game.tu[i][j];
                game.tu[i][j] = game.tu[i][minIdx];
                game.tu[i][minIdx] = temp;
            }
        }
        for (int i = 0; i < game.a; i++)
        {
            for (int j = 0; j < game.a; j++)
            {
                if (game.tu[i][j] == 0)
                {
                    game.ind[1] = j; 
                    break;
                }
            }
        }
    }

    ranadd();
    dsk(2);
}

void skill_upon()
{
    if (game.kar < 1)
        return;
    game.kar -= 1;
    int temp[game.a];
    for (int i = 0; i < game.a; i++)
    {
        temp[i] = game.tu[0][i];
    }
    for (int i = 1; i < game.a; i++)
    {
        for (int j = 0; j < game.a; j++)
        {
            game.tu[i - 1][j] = game.tu[i][j];
        }
    }
    for (int i = 0; i < game.a; i++)
    {
        game.tu[game.a - 1][i] = temp[i];
    }
    game.ind[0] = (game.ind[0] - 1 + game.a) % game.a;
    ranadd();
    dsk(3);
}

void skill_machine()
{
    if (game.kar < 3)
        return;
    game.kar -= 3;
    skc[0] += 5;
    ranadd();
    dsk(4);
}

void skill_kill()
{
    
    if (game.kar < 1)
        return;
    game.kar -= 1;
    game.enemy -= 3;
    ranadd();
    dsk(5);
}

void skill_add()
{
    if (game.kar < 2)
        return;
    game.kar -= 2;
    ranadd();
    Sleep(50);
    ranadd();
    dsk(6);
}


void skill_pro()
{
    int winW = getwidth();
    int winH = getheight();
    int stepH = 3;
    for (int y = 0; y < winH; y += stepH)
    {
        setrop2(R2_MASKPEN);
        setfillcolor(RGB(170, 80, 80)); 
        solidrectangle(0, y, winW, y + stepH);
        setrop2(R2_MERGEPEN);
        setfillcolor(RGB(30, 30, 30)); 
        solidrectangle(0, y, winW, y + stepH);

        FlushBatchDraw();
    }
    setrop2(R2_COPYPEN);
    FlushBatchDraw();

    Sleep(200);

    shakeWindow(10, 12, 12);
    /*

    */
    switch(game.nation){
        case 1:{
            if (game.kar < 5)
                return;
            game.kar -= 5;
            ranadd();
            Sleep(50);
            ranadd();
            Sleep(50);
            addTime(-40);
            skc[0] += 20;
            game.enemy -= 15;
            if (onlineMode && network.isConnected())
            {
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_STRENGTHEN_ENEMY");
            }
            else
                game.enemy -= 15;
            break;
        }
        case 2:{
            if (game.kar < 20)
                return;
            game.kar -= 20;
            ranadd();
            Sleep(50);
            addTime(50);
            skc[0] += 12;
            game.enemy -= 15;
            if (onlineMode && network.isConnected())
            {
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_STRENGTHEN_ENEMY");
            }
            else
                game.enemy -= 15;
            break;
        }
        case 3:{    
            if(game.a<4){
            game.a++;
            int r = game.a * game.a;
            int cs[r];
            randin(cs, r);
            int cou = 0;

            for (int i = 0; i < game.a; i++)
            {
            for (int j = 0; j < game.a; j++)
            {
                game.tu[i][j] = cs[cou]+currentTurn*game.a;
                cou++;
                if (game.tu[i][j] == currentTurn * game.a)
                {
                    game.tu[i][j] = 0;
                    game.ind[0] = i;
                    game.ind[1] = j;
                }
            }
            }
            }
            game.kar += 4;
            break;
        }
           
        case 4:
        {
            if (onlineMode && network.isConnected())
            {
                if (game.kar < 15)
                    return;
                game.kar -= 15;
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_STRENGTHEN_ENEMY");
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_STRENGTHEN_ENEMY");
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_STRENGTHEN_ENEMY");
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_WEAKEN_KAR");
            }
            break;
        }
        case 5:{
            if (game.kar < 8)
                return;
            game.kar -= 8;
            addTime(60);
            skc[0] += 15;
            ranadd();
            Sleep(50);
            ranadd();
            Sleep(50);
            game.enemy -= 20;
            if (onlineMode && network.isConnected())
            {
                network.sendString("SKILL_WEAKEN_KAR");
                network.sendString("SKILL_WEAKEN_KAR");
            }
            else
                game.enemy -= 15;
            break;
        }

    }

    ranadd();
    dsk(7);
}

void skill_weaken()
{
    if (game.kar < 2)
        return;
    game.kar -= 2;

    // 通知服务器要削弱对手的 kar
    if (onlineMode && network.isConnected())
    {
        network.sendString("SKILL_WEAKEN_KAR");
    }

    ranadd();
    dsk(8); 
}

void skill_losetime()
{
    if (game.kar < 3)
        return;
    game.kar -= 3;

    // 通知服务器要增加对手的 enemy
    if (onlineMode && network.isConnected())
    {
        network.sendString("SKILL_STRENGTHEN_ENEMY");
    }

    ranadd();
    dsk(9); 
}

void openskill()
{
    int r = SNUM-2;
    int cs[r];
    randin(cs, r);
    for (int i = 0; i <= SNUM; i++)
        activate[i] = 0;
    skc[0] = 0;

    initializeSkillManager();
    for (int i = 0; i < 2; i++)
    {
        isk(cs[i] + 1);
    }
    if (onlineMode)
    {
        skill_weights[8] += 15;
        skill_weights[9] += 15;
    }
}

void handle()
{
    if (skc[0])
    {
        game.kar += (skc[0] - 1) / 5 + 1;
        skc[0] -= (skc[0] - 1) / 5 + 1;
    }
}

void (*skill_functions[])(void) = {
    NULL,
    skill_ExtraHealth,
    skill_Exchange,
    skill_upon,
    skill_machine,
    skill_kill,
    skill_add,
    skill_pro,
    skill_weaken, // 新增
    skill_losetime      // 新增
    };

void isk(int i){
    addSkillAuto(skill_names[i], 20, skill_functions[i]);
    activate[i] = 1;
}

void dsk(int i)
{
    removeskill(skill_names[i]);
    activate[i] = 0;
}

#endif // SKILL_IN_H