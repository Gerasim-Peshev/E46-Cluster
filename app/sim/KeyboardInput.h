#pragma once
#include <QElapsedTimer>
#include <QObject>
#include <QTimer>
#include "core/Buttons.h"
#include "core/LongPressDetector.h"

// Simulator stand-in for the steering wheel: R = R/T, V = Voice. Install as an event filter.
class KeyboardInput : public QObject {
    Q_OBJECT
public:
    explicit KeyboardInput(QObject* parent = nullptr);

signals:
    void pressed(Input::Button button, Input::Press press);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void pollAll();

    QElapsedTimer m_clock;
    QTimer m_pollTimer;
    LongPressDetector m_rt;
    LongPressDetector m_voice;
};
