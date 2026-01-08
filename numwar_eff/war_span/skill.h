#ifndef SKILL_H
#define SKILL_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#include "../source/dlc_time.h"
#include "../warmusic.h"
#define MAX_SKILLS 10
#define SKILL_NAME_LENGTH 50
// Skill structure
typedef struct
{
    char name[SKILL_NAME_LENGTH];
    int cooldown;           // 冷却时间（秒）
    int remainingCD;        // 剩余冷却
    int isReady;            // 是否就绪
    int isActive;           // 槽位是否激活
    int skillID;            // 技能ID（等于索引）
    UINT vkCode;            // 对应按键
    void (*activate)(void); // 激活函数
} Skill;

typedef struct
{
    Skill skills[MAX_SKILLS]; 
    int activeCount;    
} SkillManager;

// 全局技能管理器
SkillManager skillManager = {0};

// 按键码 -> 索引
int vkCodeToIndex(UINT vkCode)
{
    if (vkCode >= '1' && vkCode <= '9')
        return vkCode - '1'; // '1'->0 ... '9'->8
    if (vkCode == '0')
        return 9; // '0'->9
    return -1;
}

// 索引 -> 按键字符
char indexToKeyChar(int index)
{
    if (index >= 0 && index <= 8)
        return '1' + index;
    if (index == 9)
        return '0';
    return 0;
}

// 查找最小空余索引
int findEmptyKeyIndex()
{
    for (int i = 0; i < MAX_SKILLS; i++)
    {
        if (!skillManager.skills[i].isActive)
            return i;
    }
    return -1;
}

// 获取最小空余按键
UINT getSmallestEmptyKey()
{
    int index = findEmptyKeyIndex();
    if (index != -1)
        return indexToKeyChar(index);
    return 0;
}

// 初始化技能管理器（单线程版）
void initializeSkillManager()
{
    skillManager.activeCount = 0;
    for (int i = 0; i < MAX_SKILLS; i++)
    {
        skillManager.skills[i].skillID = i;
        skillManager.skills[i].isReady = 1;
        skillManager.skills[i].remainingCD = 0;
        skillManager.skills[i].isActive = 0;
        skillManager.skills[i].vkCode = indexToKeyChar(i);
        skillManager.skills[i].name[0] = '\0';
        skillManager.skills[i].activate = NULL;
    }
}

int addSkillAuto(const char *name, int cooldown, void (*activateFunc)(void))
{
    int index = findEmptyKeyIndex();
    if (index == -1)
        return -1; // 槽位满

    UINT vkCode = indexToKeyChar(index);
    Skill *skill = &skillManager.skills[index];

    strncpy(skill->name, name, SKILL_NAME_LENGTH - 1);
    skill->name[SKILL_NAME_LENGTH - 1] = '\0';
    skill->cooldown = cooldown;
    skill->remainingCD = 0;
    skill->isReady = 1;
    skill->isActive = 1;
    skill->skillID = index;
    skill->vkCode = vkCode;
    skill->activate = activateFunc;

    skillManager.activeCount++;
    return index;
}

// 移除技能
void removeskill(const char *skillName)
{
    for (int i = 0; i < MAX_SKILLS; i++)
    {
        if (skillManager.skills[i].isActive &&
            strcmp(skillManager.skills[i].name, skillName) == 0)
        {
            skillManager.skills[i].name[0] = '\0';
            skillManager.skills[i].isActive = 0;
            skillManager.skills[i].activate = NULL;
            skillManager.skills[i].isReady = 1;
            skillManager.skills[i].remainingCD = 0;
            if (skillManager.activeCount > 0)
                skillManager.activeCount--;
            break;
        }
    }
}

// 获取就绪技能数量
int getReadySkillCount()
{
    int count = 0;
    for (int i = 0; i < MAX_SKILLS; i++)
    {
        if (skillManager.skills[i].isActive && skillManager.skills[i].isReady)
            count++;
    }
    return count;
}

// 获取激活技能数量
int getActiveSkillCount()
{
    return skillManager.activeCount;
}

// 判断按键是否按下
int isSkillKeyPressed(UINT vkCode)
{
    return (GetAsyncKeyState(vkCode) & 0x8000) != 0;
}

void checkSkillKeys(DWORD currentTime, int selectedNation)
{
    static DWORD lastSkillPress[MAX_SKILLS] = {0};

    for (int i = 0; i < MAX_SKILLS; i++)
    {
        Skill *skill = &skillManager.skills[i];

        if (skill->isActive &&
            skill->isReady &&
            skill->activate != NULL &&
            (GetAsyncKeyState(skill->vkCode) & 0x8000))
        {
            if (currentTime - lastSkillPress[i] > 500)
            {
                lastSkillPress[i] = currentTime;
                skill->isReady = 0;
                skill->remainingCD = skill->cooldown;
                skill->activate();
                playSkillSound(selectedNation, skill->skillID);
            }
        }
    }
}

void updateSkillCooldowns(DWORD currentTime, bool &needRedrawFlag)
{
    static DWORD lastCDUpdate = 0;

    if (currentTime - lastCDUpdate <= 1000)
        return;

    bool cdChanged = false;
    for (int i = 0; i < MAX_SKILLS; i++)
    {
        Skill *skill = &skillManager.skills[i];
        if (skill->isActive && !skill->isReady && skill->remainingCD > 0)
        {
            skill->remainingCD--;
            cdChanged = true;
            if (skill->remainingCD <= 0)
            {
                skill->isReady = 1;
                skill->remainingCD = 0;
            }
        }
    }

    if (cdChanged)
        needRedrawFlag = true;

    lastCDUpdate = currentTime;
}

#endif // SKILL_H


/*
// 检查某个按键是否有技能
int hasSkillOnKey(UINT vkCode)
{
    int index = vkCodeToIndex(vkCode);
    if (index != -1 && skillManager.skills[index].isActive)
        return 1;
    return 0;
}

// 获取某个按键上的技能指针
Skill *getSkillByKey(UINT vkCode)
{
    int index = vkCodeToIndex(vkCode);
    if (index != -1 && skillManager.skills[index].isActive)
        return &skillManager.skills[index];
    return NULL;
}
*/


