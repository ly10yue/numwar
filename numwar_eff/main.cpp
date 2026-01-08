#include "game_init.h"

int main()
{
    HWND hwnd = GetConsoleWindow();
    if (hwnd != NULL)
        ShowWindow(hwnd, SW_HIDE);
    srand(time(NULL));
    mainlaunch();
}