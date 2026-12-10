#include <QtTest>
#include <QSet>
#include "core/VehicleState.h"
#include "sim/SimulatorSource.h"

class TstSim : public QObject {
    Q_OBJECT
private slots:
    void demoRanges()
    {
        VehicleState v;
        SimulatorSource sim(&v);
        sim.setDemo(true);
        QSet<int> gears;
        for (int t = 0; t < 3 * 60 * 1000; t += 33) {
            sim.step(33);
            QVERIFY2(v.speedKmh() >= 0 && v.speedKmh() <= 200, qPrintable(QString::number(v.speedKmh())));
            QVERIFY2(v.rpm() >= 0 && v.rpm() <= 6500, qPrintable(QString::number(v.rpm())));
            gears.insert(v.gear());
        }
        for (int g = 1; g <= 5; ++g)
            QVERIFY2(gears.contains(g), qPrintable(QString("gear %1 never seen").arg(g)));
        QVERIFY(v.coolantC() >= 85); // warmed up after 3 minutes
    }
    void deterministic()
    {
        VehicleState a, b;
        SimulatorSource sa(&a), sb(&b);
        sa.setDemo(true);
        sb.setDemo(true);
        for (int i = 0; i < 2000; ++i) {
            sa.step(33);
            sb.step(33);
            QCOMPARE(a.speedKmh(), b.speedKmh());
            QCOMPARE(a.rpm(), b.rpm());
        }
    }
    void manualSet()
    {
        VehicleState v;
        SimulatorSource sim(&v);
        sim.setDemo(true);
        sim.set("speedKmh", 88);
        QCOMPARE(v.speedKmh(), 88.0);
        QVERIFY(!sim.demo()); // touching a control takes over from the demo
        sim.set("lampOil", true);
        QVERIFY(v.lampOil());
    }
    void demoOffStops()
    {
        VehicleState v;
        SimulatorSource sim(&v);
        v.setSpeedKmh(42);
        sim.step(33);
        sim.step(1000);
        QCOMPARE(v.speedKmh(), 42.0);
    }
};

QTEST_GUILESS_MAIN(TstSim)
#include "tst_sim.moc"
