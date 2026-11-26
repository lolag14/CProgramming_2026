#include "MyUtil.h"
#include <cwchar>
#define _USE_MATH_DEFINES
#include <cmath>
#include <complex>
#include <conio.h>
#include <Windows.h>
#include <WinUser.h>
#include <strsafe.h>
#include <vector>

#define ESC_KEY 27

void ClearConsole()
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(g_hConsole, &info))
        return;

    const DWORD cellCount = info.dwSize.X * info.dwSize.Y;
    DWORD written;
    COORD start = { 0, 0 };
    FillConsoleOutputCharacter(g_hConsole, ' ', cellCount, start, &written);
    FillConsoleOutputAttribute(g_hConsole, info.wAttributes, cellCount, start, &written);
}

void Update(double elapsedTime, bool useDoubleBuffer)
{
    PutTextf(0, 0, "Elapsed time : %g", elapsedTime);
    if (useDoubleBuffer)
        PutText(1, 2, "now double Buffering!!! No Flickering!");
    else
        PutText(1, 2, "now single Buffering!!! Flickering!");

    // In single-buffer mode, intermittently omit the static dots so their
    // redraw flicker is visible just like the changing elapsed-time text.
    static unsigned int frame = 0;
    const bool drawDots = useDoubleBuffer || (frame % 10 < 5);
    ++frame;

    // Draw the horizontal dotted rows shown in the exercise example.
    for (int y = 5; drawDots && y < 25; y += 2)
    {
        for (int x = 0; x < 80; x += 2)
            PutText(x, y, ".");
    }
}

void DrawGameWorld(bool useDoubleBuffer)
{
    if (useDoubleBuffer)
    {
        DrawBuffer();
    }
    // In single buffering mode, nothing extra is needed
}

int main(void)
{
    g_hwndConsole = GetConsoleWindow();
    g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    ShowCursor(false);

    bool isGameLoop = true;
    bool isDoubleBuffering = true;
    clock_t prevClock = clock();
    clock_t currClock = prevClock;

    while (isGameLoop == true)
    {
        if (_kbhit())
        {
            int ch = _getch();
            if (ch == ESC_KEY)
                isGameLoop = false;
            else if (ch == 'd' || ch == 'D')
                isDoubleBuffering = !isDoubleBuffering;
            // Any other key: do nothing (arbitrary input is handled by toggling with 'd')
        }

        prevClock = currClock;
        currClock = clock();
        const double elapsedTime = ((double)currClock - (double)prevClock) / CLOCKS_PER_SEC;

        if (isDoubleBuffering)
        {
            ClearBuffer();
        }
        else
        {
            // Clearing and redrawing directly makes the single-buffer mode flicker.
            ClearConsole();
        }
        Update(elapsedTime, isDoubleBuffering);
        Sleep(10);
        DrawGameWorld(isDoubleBuffering);
    }

    return 0;
}
