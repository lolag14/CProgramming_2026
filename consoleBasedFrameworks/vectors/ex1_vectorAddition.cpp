#include "ConsoleMathDrawing.h"
#include <Windows.h>
#include <ctime>

namespace
{
    const KVector2 firstVector(10.0, 5.0);
    const KVector2 secondVector(-10.0, 5.0);
    const KVector2 sum = firstVector + secondVector;

    void DrawGameWorld()
    {
        const KVector2 origin;
        DrawWorldLine(origin, firstVector, '.');
        DrawWorldLine(origin, secondVector, '*');
        DrawWorldLine(origin, sum, '+');
        PutCh(WorldToConsoleX(0.0), WorldToConsoleY(0.0), 'O');

        PutText(0, 0, "Vector addition (ESC to exit)");
        PutTextf(0, 1, "v1 = (%g, %g)", firstVector.x, firstVector.y);
        PutTextf(0, 2, "v2 = (%g, %g)", secondVector.x, secondVector.y);
        PutTextf(0, 3, "v1 + v2 = (%g, %g)", sum.x, sum.y);
        DrawBuffer();
    }
}

int main()
{
    g_hwndConsole = GetConsoleWindow();
    g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    ShowCursor(false);

    bool running = true;
    while (running)
    {
        ClearBuffer();
        DrawGameWorld();
        Sleep(10);
        running = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) == 0;
    }

    return 0;
}
