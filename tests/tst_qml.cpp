#include <QtTest>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickItem>
#include <QSettings>
#include <QTemporaryDir>
#include <QtQml/qqmlextensionplugin.h>
#include "core/AppController.h"
#include "core/ClusterApp.h"
#include "core/MenuController.h"
#include "core/VehicleState.h"
#include "sim/SimulatorSource.h"
#include "support/TestThemes.h"

Q_IMPORT_QML_PLUGIN(ClusterPlugin)

class TstQml : public QObject {
    Q_OBJECT
    QTemporaryDir m_dir;
    std::unique_ptr<QSettings> m_store;
    std::unique_ptr<ClusterApp> m_cluster;
    std::unique_ptr<QQmlApplicationEngine> m_engine;
    QStringList m_warnings;

    QObject* load(const QString& themesDir, const QString& savedTheme)
    {
        m_warnings.clear();
        QFile::remove(m_dir.filePath("s.ini"));
        m_store = std::make_unique<QSettings>(m_dir.filePath("s.ini"), QSettings::IniFormat);
        m_store->setValue("themeId", savedTheme);
        m_cluster = std::make_unique<ClusterApp>(themesDir, m_store.get());
        m_engine = std::make_unique<QQmlApplicationEngine>();
        connect(m_engine.get(), &QQmlEngine::warnings, this, [this](const QList<QQmlError>& list) {
            for (const QQmlError& e : list)
                m_warnings << e.toString();
        });
        m_cluster->exposeTo(*m_engine);
        m_engine->load(QUrl(QStringLiteral("qrc:/qt/qml/Cluster/Main.qml")));
        return m_engine->rootObjects().isEmpty() ? nullptr : m_engine->rootObjects().first();
    }

private slots:
    void cleanup()
    {
        m_engine.reset();
        m_cluster.reset();
        m_store.reset();
    }
    void mainLoadsWithoutWarnings()
    {
        writeTestThemes(m_dir.path() + "/themes");
        QObject* root = load(m_dir.path() + "/themes", "car-data");
        QVERIFY(root);
        QVERIFY(root->findChild<QObject*>("theme-car-data"));
        QVERIFY2(m_warnings.isEmpty(), qPrintable(m_warnings.join('\n')));
    }
    void brokenThemeFallsBack()
    {
        QTemporaryDir broken;
        QDir().mkpath(broken.path() + "/bad");
        QFile j(broken.path() + "/bad/theme.json");
        QVERIFY(j.open(QIODevice::WriteOnly));
        j.write(R"({"id":"bad","name":"Bad","carplayZone":"none","entry":"Theme.qml"})");
        j.close();
        QFile q(broken.path() + "/bad/Theme.qml");
        QVERIFY(q.open(QIODevice::WriteOnly));
        q.write("import QtQuick\nItem { this is not qml\n");
        q.close();
        QObject* root = load(broken.path(), "bad");
        QVERIFY(root);
        QTRY_VERIFY(root->findChild<QObject*>("fallbackTheme"));
    }
    void brokenThemeFallsBackToAnotherTheme()
    {
        writeTestThemes(m_dir.path() + "/mixed");
        QDir().mkpath(m_dir.path() + "/mixed/bad");
        QFile j(m_dir.path() + "/mixed/bad/theme.json");
        QVERIFY(j.open(QIODevice::WriteOnly));
        j.write(R"({"id":"bad","name":"Bad","carplayZone":"none","entry":"Theme.qml"})");
        j.close();
        QFile q(m_dir.path() + "/mixed/bad/Theme.qml");
        QVERIFY(q.open(QIODevice::WriteOnly));
        q.write("import QtQuick\nItem { this is not qml\n");
        q.close();
        QObject* root = load(m_dir.path() + "/mixed", "bad");
        QVERIFY(root);
        QTRY_VERIFY(root->findChild<QObject*>("theme-car-data"));
        QVERIFY(!root->findChild<QObject*>("fallbackTheme"));
        QCOMPARE(m_cluster->app()->themeId(), QStringLiteral("car-data"));
    }
    void carPlayOnlyLayer()
    {
        writeTestThemes(m_dir.path() + "/themes");
        QObject* root = load(m_dir.path() + "/themes", "car-data");
        QVERIFY(root);
        auto* strip = root->findChild<QQuickItem*>("warningStrip");
        auto* view = root->findChild<QQuickItem*>("carPlayOnlyView");
        QVERIFY(strip && view);
        QVERIFY(!strip->isVisible());
        m_cluster->app()->toggleCarPlayOnly();
        QVERIFY(strip->isVisible());
        QCOMPARE(view->height(), 656.0);
        QCOMPARE(view->width(), 1920.0);
    }
    void eachThemeLoads_data()
    {
        QTest::addColumn<QString>("id");
        QTest::addColumn<QString>("zone");
        QTest::newRow("car-data") << "car-data" << "none";
        QTest::newRow("carplay-only") << "carplay-only" << "full";
        QTest::newRow("map-center") << "map-center" << "center";
        QTest::newRow("rpm-center") << "rpm-center" << "right";
    }
    void eachThemeLoads()
    {
        QFETCH(QString, id);
        QFETCH(QString, zone);
        QObject* root = load(QStringLiteral(CLUSTER_SOURCE_THEMES), id);
        QVERIFY(root);
        QCOMPARE(m_cluster->app()->themeId(), id);
        QCOMPARE(m_cluster->app()->carPlayZone(), zone);
        QVERIFY(!root->findChild<QObject*>("fallbackTheme"));
        // Every theme shows the warning lamps and updates with live data without errors.
        m_cluster->vehicle()->setSpeedKmh(87);
        m_cluster->vehicle()->setRpm(3000);
        m_cluster->vehicle()->setLampOil(true);
        m_cluster->vehicle()->setHeadlightsOn(true);
        QVERIFY2(m_warnings.isEmpty(), qPrintable(m_warnings.join('\n')));
    }
    void zonesMatch_data() { eachThemeLoads_data(); }
    void zonesMatch()
    {
        QFETCH(QString, id);
        QFETCH(QString, zone);
        QObject* root = load(QStringLiteral(CLUSTER_SOURCE_THEMES), id);
        QVERIFY(root);
        const auto views = root->findChildren<QQuickItem*>("carPlayView");
        if (zone == "none") {
            QCOMPARE(views.size(), 0);
            return;
        }
        QCOMPARE(views.size(), 1);
        const QSizeF expected = zone == "full" ? QSizeF(1920, 656) : QSizeF(960, 720);
        QCOMPARE(QSizeF(views[0]->width(), views[0]->height()), expected);
    }
    void gaugeClamps()
    {
        QObject* root = load(QStringLiteral(CLUSTER_SOURCE_THEMES), "car-data");
        QVERIFY(root);
        m_cluster->vehicle()->setRpm(9000);
        QObject* gauge = root->findChild<QObject*>("rpmGauge");
        QVERIFY(gauge);
        QCOMPARE(gauge->property("needleValue").toDouble(), 7000.0);
        m_cluster->vehicle()->setRpm(-50);
        QCOMPARE(gauge->property("needleValue").toDouble(), 0.0);
    }
    void simulatorPanelLoads()
    {
        writeTestThemes(m_dir.path() + "/themes");
        QVERIFY(load(m_dir.path() + "/themes", "car-data"));
        SimulatorSource sim(m_cluster->vehicle());
        m_engine->rootContext()->setContextProperty("sim", &sim);
        m_engine->load(QUrl(QStringLiteral("qrc:/qt/qml/Cluster/SimulatorPanel.qml")));
        QCOMPARE(m_engine->rootObjects().size(), 2);
        QVERIFY2(m_warnings.isEmpty(), qPrintable(m_warnings.join('\n')));
    }
    void menuOverlayFollowsMenu()
    {
        writeTestThemes(m_dir.path() + "/themes");
        QObject* root = load(m_dir.path() + "/themes", "car-data");
        auto* overlay = root->findChild<QQuickItem*>("menuOverlay");
        QVERIFY(overlay);
        QVERIFY(!overlay->isVisible());
        m_cluster->menu()->handle(Input::Button::RT, Input::Press::Short);
        QVERIFY(overlay->isVisible());
        QVERIFY2(m_warnings.isEmpty(), qPrintable(m_warnings.join('\n')));
    }
};

QTEST_MAIN(TstQml)
#include "tst_qml.moc"
