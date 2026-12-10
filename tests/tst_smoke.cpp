#include <QtTest>
#include "core/Version.h"

class TstSmoke : public QObject {
    Q_OBJECT
private slots:
    void qtIsRecentEnough() { QVERIFY(QT_VERSION >= QT_VERSION_CHECK(6, 4, 0)); }
    void coreLinks() { QCOMPARE(clusterVersion(), QStringLiteral("0.1.0")); }
};

QTEST_GUILESS_MAIN(TstSmoke)
#include "tst_smoke.moc"
