#include "MyUtil.h"
#include <strsafe.h>

const int g_width = 80;
const int g_height = 25;
HWND g_hwndConsole = 0;
HANDLE g_hConsole = 0;

// Double buffering support
bool g_doubleBuffering = true; // Default to double buffering
char g_buffer1[g_height][g_width + 1];
char g_buffer2[g_height][g_width + 1];
char (*g_buffer)[g_width + 1] = g_buffer1;
char (*g_backBuffer)[g_width + 1] = g_buffer2;

void ToggleDoubleBuffering() {
    g_doubleBuffering = !g_doubleBuffering;
}

void SwapBuffers() {
    char (*tmp)[g_width + 1] = g_buffer;
    g_buffer = g_backBuffer;
    g_backBuffer = tmp;
}

void GotoXY(int x, int y)
{
    _COORD pos{ (short)x,(short)y };
    SetConsoleCursorPosition(g_hConsole, pos);
}

void ShowCursor(bool visible)
{
    CONSOLE_CURSOR_INFO cursorInfo{ 1,visible };
    SetConsoleCursorInfo(g_hConsole, &cursorInfo);
}

void PutCh(int x, int y, char ch)
{
    if (x >= 0 && x < g_width && y >= 0 && y < g_height)
        g_buffer[y][x] = ch;
}

void PutText(int x, int y, const char* text)
{
    const size_t len = strlen(text);
    if (x + len >= g_width) return;
    const char oldCh = g_buffer[y][x + len];
    sprintf_s(&g_buffer[y][x], __min(len+1,g_width - x), "%s", text);
    g_buffer[y][x + len] = oldCh;
}

void PutTextf(int x, int y, const char* format_, ...)
{
    char    buffer[1024];
    va_list argList;

    va_start(argList, format_);
    StringCchVPrintfA(buffer, 1024, format_, argList);
    va_end(argList);
    PutText(x, y, buffer);
}//PutTextf()

void ClearBuffer()
{
    memset(g_buffer, ' ', sizeof(g_buffer1));
    for (int row = 0; row < g_height; ++row) {
        g_buffer[row][g_width] = 0;
    }
    if (g_doubleBuffering) {
        memset(g_backBuffer, ' ', sizeof(g_buffer1));
        for (int row = 0; row < g_height; ++row) {
            g_backBuffer[row][g_width] = 0;
        }
    }
}

void DrawBuffer()
{
    if (g_doubleBuffering) {
        for (int row = 0; row < g_height; ++row) {
            GotoXY(0, row);
            printf("%s", g_buffer[row]);
        }
        // Swap front and back buffer for next frame
        SwapBuffers();
        // Clear the new back buffer for next frame
        memset(g_buffer, ' ', sizeof(g_buffer1));
        for (int row = 0; row < g_height; ++row) {
            g_buffer[row][g_width] = 0;
        }
    } else {
        // Single buffering: draw directly to console
        for (int row = 0; row < g_height; ++row) {
            GotoXY(0, row);
            printf("%s", g_buffer[row]);
        }
        // Clear buffer for next frame
        memset(g_buffer, ' ', sizeof(g_buffer1));
        for (int row = 0; row < g_height; ++row) {
            g_buffer[row][g_width] = 0;
        }
    }
}
