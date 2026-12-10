#pragma once
#include <QtGlobal>
#include <optional>
#include "Buttons.h"

// Tells short from long presses. Time is passed in (ms) so it can be tested without a clock.
class LongPressDetector {
public:
    explicit LongPressDetector(qint64 thresholdMs = 600) : m_threshold(thresholdMs) {}

    void press(qint64 nowMs);
    std::optional<Input::Press> poll(qint64 nowMs);    // Long once, while still held
    std::optional<Input::Press> release(qint64 nowMs); // Short if released before the threshold
    bool isHeld() const { return m_held; }

private:
    qint64 m_threshold;
    qint64 m_pressedAt = 0;
    bool m_held = false;
    bool m_longFired = false;
};
