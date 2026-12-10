#include "KeyboardInput.h"
#include <QKeyEvent>

using Input::Button;

KeyboardInput::KeyboardInput(QObject* parent) : QObject(parent)
{
    m_clock.start();
    m_pollTimer.setInterval(20);
    connect(&m_pollTimer, &QTimer::timeout, this, &KeyboardInput::pollAll);
}

bool KeyboardInput::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::KeyPress && event->type() != QEvent::KeyRelease)
        return QObject::eventFilter(watched, event);
    auto* key = static_cast<QKeyEvent*>(event);
    LongPressDetector* detector = nullptr;
    Button button = Button::RT;
    if (key->key() == Qt::Key_R) {
        detector = &m_rt;
    } else if (key->key() == Qt::Key_V) {
        detector = &m_voice;
        button = Button::Voice;
    } else {
        return QObject::eventFilter(watched, event);
    }
    if (key->isAutoRepeat())
        return true; // holding a key must stay one press

    const qint64 now = m_clock.elapsed();
    if (event->type() == QEvent::KeyPress) {
        detector->press(now);
        m_pollTimer.start();
    } else if (auto press = detector->release(now)) {
        emit pressed(button, *press);
    }
    if (!m_rt.isHeld() && !m_voice.isHeld())
        m_pollTimer.stop();
    return true;
}

void KeyboardInput::pollAll()
{
    const qint64 now = m_clock.elapsed();
    if (auto p = m_rt.poll(now))
        emit pressed(Button::RT, *p);
    if (auto p = m_voice.poll(now))
        emit pressed(Button::Voice, *p);
}
