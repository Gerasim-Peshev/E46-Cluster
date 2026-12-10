#include <QtTest>
#include "core/GearEstimator.h"
#include "core/VehicleState.h"

class TstGear : public QObject {
    Q_OBJECT
private slots:
    void knownGears()
    {
        QCOMPARE(estimateGear(50, 2076), 3);
        QCOMPARE(estimateGear(100, 2502), 5);
        QCOMPARE(estimateGear(30, 1869), 2);
        QCOMPARE(estimateGear(30, 3000), 1); // ratio 4.00, within 8 % of 4.21
    }
    void undeterminedGivesDash()
    {
        QCOMPARE(estimateGear(0, 900), 0);    // standstill
        QCOMPARE(estimateGear(4.9, 1500), 0); // below min speed
        QCOMPARE(estimateGear(80, 800), 0);   // coasting / clutch in
        QCOMPARE(estimateGear(50, 2600), 0);  // between 2nd and 3rd
        QCOMPARE(estimateGear(50, 0), 0);     // engine off
        QCOMPARE(estimateGear(-10, 2000), 0); // nonsense input
        QCOMPARE(estimateGear(50, 650), 0);   // below min rpm
        QCOMPARE(estimateGear(26, 800), 0);   // rolling in neutral, town speed (looked like 4th)
        QCOMPARE(estimateGear(32, 800), 0);   // rolling in neutral, town speed (looked like 5th)
    }
    void vehicleStateRecomputesGear()
    {
        VehicleState v;
        QSignalSpy spy(&v, &VehicleState::gearChanged);
        v.setSpeedKmh(50);
        v.setRpm(2076);
        QCOMPARE(v.gear(), 3);
        QCOMPARE(spy.count(), 1);
        v.setRpm(2077); // same gear, no new signal
        QCOMPARE(spy.count(), 1);
    }
    void customConfig()
    {
        GearConfig cfg;
        cfg.finalDrive = 3.46;
        VehicleState v;
        v.setGearConfig(cfg);
        v.setSpeedKmh(50);
        v.setRpm(qRound(50 * 1000.0 / 60 / 1.952 * 3.46 * 1.66));
        QCOMPARE(v.gear(), 3);
    }
};

QTEST_GUILESS_MAIN(TstGear)
#include "tst_gear.moc"
