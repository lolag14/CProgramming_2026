#define _USE_MATH_DEFINES
#include "../vectors/ConsoleMathDrawing.h"
#include "KMatrix2.h"
#include <Windows.h>
#include <cmath>

namespace
{
    const KVector2 original[] = {
        KVector2(-14.0, -6.0),
        KVector2(0.0, 12.0),
        KVector2(14.0, -6.0)
    };

    void DrawTriangle(const KVector2 (&vertices)[3], char symbol)
    {
        for (int i = 0; i < 3; ++i)
            DrawWorldLine(vertices[i], vertices[(i + 1) % 3], symbol);
    }

    void DrawGameWorld()
    {
        KMatrix2 rotation;
        rotation.SetRotation(M_PI / 4.0);
        KVector2 rotated[3];
        for (int i = 0; i < 3; ++i)
            rotated[i] = rotation * original[i];

        DrawTriangle(original, '.');
        DrawTriangle(rotated, '#');
        PutCh(WorldToConsoleX(0.0), WorldToConsoleY(0.0), 'O');
        PutText(0, 0, "Rotate triangle 45 degrees around origin (ESC to exit)");
        PutText(0, 1, "Original = .    Rotated = #");
        PutTextf(0, 2, "Rotated vertex 1 = (%g, %g)", rotated[0].x, rotated[0].y);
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
