#include <QtTest>
#include <QKeyEvent>
#include "core/LongPressDetector.h"
#include "sim/KeyboardInput.h"

using Input::Button;
using Input::Press;

class TstLongPress : public QObject {
    Q_OBJECT
private slots:
    void shortPress()
    {
        LongPressDetector d;
        d.press(0);
        QCOMPARE(d.release(200), std::optional<Press>(Press::Short));
    }
    void longFiresWhileHeld()
    {
        LongPressDetector d;
        d.press(0);
        QCOMPARE(d.poll(599), std::optional<Press>());
        QCOMPARE(d.poll(600), std::optional<Press>(Press::Long));
        QCOMPARE(d.poll(700), std::optional<Press>());
        QCOMPARE(d.release(900), std::optional<Press>());
    }
    void doubleShort()
    {
        LongPressDetector d;
        d.press(0);
        QCOMPARE(d.release(100), std::optional<Press>(Press::Short));
        d.press(300);
        QCOMPARE(d.release(400), std::optional<Press>(Press::Short));
    }
    void lateReleaseWithoutPollIsLong()
    {
        LongPressDetector d;
        d.press(0);
        QCOMPARE(d.release(650), std::optional<Press>(Press::Long));
    }
    void releaseWithoutPressIsIgnored()
    {
        LongPressDetector d;
        QCOMPARE(d.release(100), std::optional<Press>());
        QCOMPARE(d.poll(5000), std::optional<Press>());
    }
    void autoRepeatIsOneLongPress()
    {
        QObject target;
        KeyboardInput input;
        target.installEventFilter(&input);
        QSignalSpy spy(&input, &KeyboardInput::pressed);

        QKeyEvent down(QEvent::KeyPress, Qt::Key_R, Qt::NoModifier);
        QCoreApplication::sendEvent(&target, &down);
        for (int i = 0; i < 3; ++i) {
            QKeyEvent repUp(QEvent::KeyRelease, Qt::Key_R, Qt::NoModifier, QString(), true);
            QKeyEvent repDown(QEvent::KeyPress, Qt::Key_R, Qt::NoModifier, QString(), true);
            QCoreApplication::sendEvent(&target, &repUp);
            QCoreApplication::sendEvent(&target, &repDown);
        }
        QTest::qWait(700);
        QKeyEvent up(QEvent::KeyRelease, Qt::Key_R, Qt::NoModifier);
        QCoreApplication::sendEvent(&target, &up);

        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.at(0).at(0).value<Button>(), Button::RT);
        QCOMPARE(spy.at(0).at(1).value<Press>(), Press::Long);
    }
    void vKeyShort()
    {
        QObject target;
        KeyboardInput input;
        target.installEventFilter(&input);
        QSignalSpy spy(&input, &KeyboardInput::pressed);
        QKeyEvent down(QEvent::KeyPress, Qt::Key_V, Qt::NoModifier);
        QKeyEvent up(QEvent::KeyRelease, Qt::Key_V, Qt::NoModifier);
        QCoreApplication::sendEvent(&target, &down);
        QCoreApplication::sendEvent(&target, &up);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.at(0).at(0).value<Button>(), Button::Voice);
        QCOMPARE(spy.at(0).at(1).value<Press>(), Press::Short);
    }
};

QTEST_MAIN(TstLongPress)
#include "tst_longpress.moc"
