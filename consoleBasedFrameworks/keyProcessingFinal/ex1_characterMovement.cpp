#define NOMINMAX
#include "MyUtil.h"
#include "KInput.h"
#include <algorithm>
#include <chrono>

namespace
{
    int playerX = g_width / 2;
    int playerY = g_height / 2;

    bool IsKeyActive(int key)
    {
        const KInput::InputState state = Input.GetKeyState(key);
        return state == KInput::InputState::PRESSED ||
               state == KInput::InputState::STAY;
    }

    void Update(double elapsedTime)
    {
        static double moveCooldown = 0.0;
        moveCooldown -= elapsedTime;

        const int horizontal =
            static_cast<int>(IsKeyActive(VK_RIGHT) || IsKeyActive('D')) -
            static_cast<int>(IsKeyActive(VK_LEFT) || IsKeyActive('A'));
        const int vertical =
            static_cast<int>(IsKeyActive(VK_DOWN) || IsKeyActive('S')) -
            static_cast<int>(IsKeyActive(VK_UP) || IsKeyActive('W'));

        if (moveCooldown <= 0.0 && (horizontal != 0 || vertical != 0))
        {
            playerX = std::clamp(playerX + horizontal, 0, g_width - 1);
            playerY = std::clamp(playerY + vertical, 0, g_height - 1);
            moveCooldown = 0.1;
        }

        PutText(0, 0, "Move with WASD or arrow keys. Press ESC to exit.");
        PutCh(playerX, playerY, '@');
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
        const double elapsedTime =
            std::chrono::duration<double>(currentTime - previousTime).count();
        previousTime = currentTime;

        Input.Update(elapsedTime);
        if (Input.GetKeyDown(VK_ESCAPE))
            running = false;

        ClearBuffer();
        Update(elapsedTime);
        DrawBuffer();
        Sleep(10);
    }

    return 0;
}
