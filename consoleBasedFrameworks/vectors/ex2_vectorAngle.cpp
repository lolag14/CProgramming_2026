#define _USE_MATH_DEFINES
#include "ConsoleMathDrawing.h"
#include <Windows.h>
#include <algorithm>
#include <cmath>

namespace
{
    const KVector2 firstVector(10.0, 5.0);
    const KVector2 secondVector(-10.0, 5.0);

    void DrawGameWorld()
    {
        const KVector2 origin;
        DrawWorldLine(origin, firstVector, '.');
        DrawWorldLine(origin, secondVector, '*');
        PutCh(WorldToConsoleX(0.0), WorldToConsoleY(0.0), 'O');

        const double denominator = firstVector.Length() * secondVector.Length();
        PutText(0, 0, "Angle between vectors (ESC to exit)");
        PutTextf(0, 1, "v1 = (%g, %g)", firstVector.x, firstVector.y);
        PutTextf(0, 2, "v2 = (%g, %g)", secondVector.x, secondVector.y);

        if (denominator == 0.0)
        {
            PutText(0, 3, "Angle is undefined for a zero-length vector.");
        }
        else
        {
            const double cosine = std::clamp(
                firstVector.Dot(secondVector) / denominator, -1.0, 1.0);
            const double angleDegrees = std::acos(cosine) * 180.0 / M_PI;
            PutTextf(0, 3, "Angle = %.2f degrees", angleDegrees);
        }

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
