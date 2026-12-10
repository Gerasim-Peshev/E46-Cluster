#include <QtTest>
#include <QSettings>
#include <QTemporaryDir>
#include "core/AppController.h"
#include "core/ClusterApp.h"
#include "core/MenuController.h"
#include "core/Settings.h"
#include "core/Strings.h"
#include "core/VehicleState.h"
#include "support/TestThemes.h"

class TstApp : public QObject {
    Q_OBJECT
    QTemporaryDir m_dir;
    std::unique_ptr<QSettings> m_store;

    std::unique_ptr<ClusterApp> make(const QString& savedTheme)
    {
        writeTestThemes(m_dir.path() + "/themes");
        QFile::remove(m_dir.filePath("s.ini"));
        m_store = std::make_unique<QSettings>(m_dir.filePath("s.ini"), QSettings::IniFormat);
        m_store->setValue("themeId", savedTheme);
        return std::make_unique<ClusterApp>(m_dir.path() + "/themes", m_store.get());
    }

private slots:
    void startsWithSaved()
    {
        auto c = make("rpm-center");
        QCOMPARE(c->app()->themeId(), QStringLiteral("rpm-center"));
        QCOMPARE(c->app()->carPlayZone(), QStringLiteral("right"));
        QVERIFY(c->app()->themeUrl().toLocalFile().endsWith("rpm-center/Theme.qml"));
    }
    void missingSavedKeepsSetting()
    {
        auto c = make("gone");
        QCOMPARE(c->app()->themeId(), QStringLiteral("car-data"));
        QCOMPARE(c->settings()->themeId(), QStringLiteral("gone"));
    }
    void selectingThemeLeavesCarPlayOnly()
    {
        auto c = make("car-data");
        c->app()->toggleCarPlayOnly();
        QVERIFY(c->app()->carPlayOnly());
        c->app()->selectTheme("map-center");
        QVERIFY(!c->app()->carPlayOnly());
        QCOMPARE(c->app()->themeId(), QStringLiteral("map-center"));
        QCOMPARE(c->app()->carPlayZone(), QStringLiteral("center"));
        QCOMPARE(c->settings()->themeId(), QStringLiteral("map-center"));
    }
    void unknownThemeIgnored()
    {
        auto c = make("car-data");
        c->app()->selectTheme("nope");
        QCOMPARE(c->app()->themeId(), QStringLiteral("car-data"));
        QCOMPARE(c->settings()->themeId(), QStringLiteral("car-data"));
    }
    void menuSignalsReachApp()
    {
        auto c = make("car-data");
        c->menu()->handle(Input::Button::RT, Input::Press::Long);
        QVERIFY(c->app()->carPlayOnly());
        c->menu()->handle(Input::Button::RT, Input::Press::Long);
        QVERIFY(!c->app()->carPlayOnly());
    }
    void nightFollowsHeadlights()
    {
        auto c = make("car-data");
        QSignalSpy spy(c->app(), &AppController::nightChanged);
        QVERIFY(!c->app()->night());
        c->vehicle()->setHeadlightsOn(true);
        QVERIFY(c->app()->night());
        QCOMPARE(spy.count(), 1);
    }
    void languageBound()
    {
        auto c = make("car-data");
        c->settings()->setLanguage("bg");
        QCOMPARE(c->strings()->language(), QStringLiteral("bg"));
    }
};

QTEST_GUILESS_MAIN(TstApp)
#include "tst_app.moc"
