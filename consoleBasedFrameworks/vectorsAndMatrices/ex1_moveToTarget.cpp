#include "../vectors/ConsoleMathDrawing.h"
#include <Windows.h>
#include <algorithm>
#include <chrono>

namespace
{
    KVector2 player(-25.0, -5.0);
    const KVector2 target(20.0, 6.0);
    const double movementSpeed = 8.0;

    void Update(double elapsedTime)
    {
        const KVector2 difference = target - player;
        const double distance = difference.Length();
        if (distance > 0.0)
        {
            const double step = movementSpeed * elapsedTime;
            player = step >= distance
                ? target
                : player + difference * (step / distance);
        }
    }

    void DrawGameWorld()
    {
        const int targetX = WorldToConsoleX(target.x);
        const int targetY = WorldToConsoleY(target.y);
        const int playerX = WorldToConsoleX(player.x);
        const int playerY = WorldToConsoleY(player.y);
        const bool hit = playerX == targetX && playerY == targetY;

        PutCh(targetX, targetY, '@');
        PutCh(playerX, playerY, hit ? 'X' : 'o');
        PutText(0, 0, "Vector movement toward target (ESC to exit)");
        PutTextf(0, 1, "Position = (%g, %g)", player.x, player.y);
        PutText(0, 2, hit ? "Target reached!" : "Moving toward @");
        DrawBuffer();
    }
}

int main()
{
    g_hwndConsole = GetConsoleWindow();
    g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    ShowCursor(false);

    auto previousTime = std::chrono::steady_clock::now();
    bool running = true;
    while (running)
    {
        const auto currentTime = std::chrono::steady_clock::now();
        const double elapsedTime = std::min(
            std::chrono::duration<double>(currentTime - previousTime).count(),
            0.1);
        previousTime = currentTime;

        Update(elapsedTime);
        ClearBuffer();
        DrawGameWorld();
        Sleep(10);
        running = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) == 0;
    }

    return 0;
}
