#ifndef NOMINMAX
#define NOMINMAX   // keep windows.h from defining min/max macros that clash with std::min/std::max
#endif
#include "KInput.h"
#include <algorithm>

int KInput::m_keys[256] = {};
KInput::InputState KInput::m_keysState[256] = {};
double KInput::m_horizontal = 0.0;
double KInput::m_vertical = 0.0;
double KInput::m_normalizationTime = 0.5;

void KInput::Update(double elapsedTime_)
{
    double elapsedTime = elapsedTime_ * 1.0 / m_normalizationTime;
    for (int i = 0; i < 256; ++i) {
        m_keys[i] = GetAsyncKeyState(i);
        if (m_keys[i] & 0x8000) {
            if (m_keysState[i] == IDLE)
                m_keysState[i] = PRESSED;
            else if (m_keysState[i] == PRESSED)
                m_keysState[i] = STAY;
            else
                m_keysState[i] = STAY;
        }
        else
        {
            if (m_keysState[i] == PRESSED)
                m_keysState[i] = RELEASED;
            else if (m_keysState[i] == STAY)
                m_keysState[i] = RELEASED;
            else
                m_keysState[i] = IDLE;
        }
    }

    if ((m_keys[VK_LEFT] & 0x8000)) {
        m_horizontal = std::min(m_horizontal, 0.0);
        m_horizontal -= elapsedTime;
        m_horizontal = std::max(m_horizontal, -1.0);
    }
    else if ((m_keys[VK_RIGHT] & 0x8000)) {
        m_horizontal = std::max(m_horizontal, 0.0);
        m_horizontal += elapsedTime;
        m_horizontal = std::min(m_horizontal, 1.0);
    }
    else
    {
        if (m_horizontal > 0.1)
            m_horizontal -= elapsedTime;
        else if (m_horizontal < -0.1)
            m_horizontal += elapsedTime;
        else
            m_horizontal = 0.0;
    }
    if ((m_keys[VK_UP] & 0x8000)) {
        m_vertical = std::max(m_vertical, 0.0);
        m_vertical += elapsedTime;
        m_vertical = std::min(m_vertical, 1.0);
    }
    else if ((m_keys[VK_DOWN] & 0x8000)) {
        m_vertical = std::min(m_vertical, 0.0);
        m_vertical -= elapsedTime;
        m_vertical = std::max(m_vertical, -1.0);
    }
    else
    {
        if (m_vertical > 0.1)
            m_vertical -= elapsedTime;
        else if (m_vertical < -0.1)
            m_vertical += elapsedTime;
        else
            m_vertical = 0.0;
    }
}
