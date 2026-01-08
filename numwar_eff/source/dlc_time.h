#ifndef DLC_TIME_H
#define DLC_TIME_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int TIME_LIMIT;

void set_time(int t)
{
    TIME_LIMIT = t;
}

// 简化的计时器结构体（不使用线程）
typedef struct
{
    time_t startTime;
    int timeLimit;
    int timeUpFlag;
} Timer;

Timer gameTimer;

int isTimeUp();
void startTimer();
void stopTimer();
void addTime(int seconds);
void initializeTimer();
void cleanupTimer();
int getTimeLeft();

int isTimeUp()
{
    if (gameTimer.timeUpFlag)
        return 1;

    time_t currentTime = time(NULL);
    int elapsedTime = (int)difftime(currentTime, gameTimer.startTime);

    if (elapsedTime >= gameTimer.timeLimit)
    {
        gameTimer.timeUpFlag = 1;
        return 1;
    }
    return 0;
}

// 启动计时器
void startTimer()
{
    gameTimer.startTime = time(NULL);
    gameTimer.timeUpFlag = 0;
}

void addTime(int seconds)
{
    if (!gameTimer.timeUpFlag)
    {
        gameTimer.timeLimit += seconds;
    }
}
// 初始化计时器
void initializeTimer()
{
    gameTimer.timeLimit = TIME_LIMIT;
    gameTimer.timeUpFlag = 0;
    gameTimer.startTime = 0;
}

int getTimeLeft()
{
    if (gameTimer.timeUpFlag)
    {
        return 0;
    }

    time_t currentTime = time(NULL);
    int elapsedTime = (int)difftime(currentTime, gameTimer.startTime);
    int timeLeft = gameTimer.timeLimit - elapsedTime;

    if (timeLeft < 0)
        timeLeft = 0;
    return timeLeft;
}

int getTimeLimit()
{
    return gameTimer.timeLimit;
}

#endif // DLC_TIME_H