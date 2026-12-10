#include "LongPressDetector.h"

using Input::Press;

void LongPressDetector::press(qint64 nowMs)
{
    if (m_held)
        return;
    m_held = true;
    m_longFired = false;
    m_pressedAt = nowMs;
}

std::optional<Press> LongPressDetector::poll(qint64 nowMs)
{
    if (!m_held || m_longFired || nowMs - m_pressedAt < m_threshold)
        return std::nullopt;
    m_longFired = true;
    return Press::Long;
}

std::optional<Press> LongPressDetector::release(qint64 nowMs)
{
    if (!m_held)
        return std::nullopt;
    m_held = false;
    if (m_longFired)
        return std::nullopt;
    if (nowMs - m_pressedAt >= m_threshold)
        return Press::Long; // poll was not called in time; still report the long press once
    return Press::Short;
}
