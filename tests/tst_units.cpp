#include <QtTest>
#include "core/Units.h"
#include "core/VehicleState.h"

class TstUnits : public QObject {
    Q_OBJECT
private slots:
    void speedConversion()
    {
        QCOMPARE(qRound(Units::speed(100, Units::Speed::Mph) * 1000), 62137);
        QCOMPARE(Units::speed(100, Units::Speed::Kmh), 100.0);
    }
    void tempConversion()
    {
        QCOMPARE(Units::temp(90, Units::Temp::F), 194.0);
        QCOMPARE(Units::temp(90, Units::Temp::C), 90.0);
    }
    void labels()
    {
        QCOMPARE(Units::speedLabel(Units::Speed::Kmh), QStringLiteral("km/h"));
        QCOMPARE(Units::speedLabel(Units::Speed::Mph), QStringLiteral("mph"));
        QCOMPARE(Units::tempLabel(Units::Temp::C), QStringLiteral("°C"));
        QCOMPARE(Units::tempLabel(Units::Temp::F), QStringLiteral("°F"));
    }
    void setterNoSpamSignal()
    {
        VehicleState v;
        QSignalSpy spy(&v, &VehicleState::speedKmhChanged);
        v.setSpeedKmh(50);
        v.setSpeedKmh(50);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(v.speedKmh(), 50.0);
    }
    void anyLamp()
    {
        VehicleState v;
        QVERIFY(!v.anyLampActive());
        QSignalSpy spy(&v, &VehicleState::anyLampActiveChanged);
        v.setLampOil(true);
        QVERIFY(v.anyLampActive());
        QCOMPARE(spy.count(), 1);
        v.setTurnLeft(true);
        QCOMPARE(spy.count(), 1); // still active, no change
        v.setLampOil(false);
        v.setTurnLeft(false);
        QVERIFY(!v.anyLampActive());
        QCOMPARE(spy.count(), 2);
    }
    void unitsHelperFollowsItsUnits()
    {
        UnitsHelper u;
        QCOMPARE(u.speed(100), 100.0);
        QCOMPARE(u.speedLabel(), QStringLiteral("km/h"));
        u.setSpeedUnit(Units::Speed::Mph);
        QCOMPARE(qRound(u.speed(100)), 62);
        QCOMPARE(u.speedLabel(), QStringLiteral("mph"));
    }
};

QTEST_GUILESS_MAIN(TstUnits)
#include "tst_units.moc"
