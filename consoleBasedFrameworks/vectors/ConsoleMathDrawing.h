#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "../keyProcessingFinal/MyUtil.h"
#include "KVector2.h"
#include <cstdlib>

inline int WorldToConsoleX(double x)
{
    return static_cast<int>(x + g_width / 2.0);
}

inline int WorldToConsoleY(double y)
{
    return static_cast<int>(-y + g_height / 2.0);
}

inline void DrawWorldLine(const KVector2& start, const KVector2& end, char symbol)
{
    int x = WorldToConsoleX(start.x);
    int y = WorldToConsoleY(start.y);
    const int endX = WorldToConsoleX(end.x);
    const int endY = WorldToConsoleY(end.y);
    const int deltaX = std::abs(endX - x);
    const int stepX = x < endX ? 1 : -1;
    const int deltaY = -std::abs(endY - y);
    const int stepY = y < endY ? 1 : -1;
    int error = deltaX + deltaY;

    for (;;)
    {
        PutCh(x, y, symbol);
        if (x == endX && y == endY)
            break;

        const int doubledError = 2 * error;
        if (doubledError >= deltaY)
        {
            error += deltaY;
            x += stepX;
        }
        if (doubledError <= deltaX)
        {
            error += deltaX;
            y += stepY;
        }
    }
}
