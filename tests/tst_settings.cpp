#include <QtTest>
#include <QSettings>
#include <QTemporaryDir>
#include "core/Settings.h"
#include "core/Units.h"

class TstSettings : public QObject {
    Q_OBJECT
    QTemporaryDir m_dir;
    QString ini() const { return m_dir.filePath("settings.ini"); }
private slots:
    void init() { QFile::remove(ini()); }
    void defaults()
    {
        QSettings store(ini(), QSettings::IniFormat);
        Settings s(&store);
        QCOMPARE(s.language(), QStringLiteral("en"));
        QCOMPARE(s.themeId(), QStringLiteral("car-data"));
        QCOMPARE(s.speedUnit(), Units::Speed::Kmh);
        QCOMPARE(s.tempUnit(), Units::Temp::C);
    }
    void persists()
    {
        {
            QSettings store(ini(), QSettings::IniFormat);
            Settings s(&store);
            s.setThemeId("map-center");
            s.setLanguage("bg");
            s.setSpeedUnit(Units::Speed::Mph);
            s.setTempUnit(Units::Temp::F);
        }
        QSettings store(ini(), QSettings::IniFormat);
        Settings s(&store);
        QCOMPARE(s.themeId(), QStringLiteral("map-center"));
        QCOMPARE(s.language(), QStringLiteral("bg"));
        QCOMPARE(s.speedUnit(), Units::Speed::Mph);
        QCOMPARE(s.tempUnit(), Units::Temp::F);
    }
    void rejectsUnknownLanguage()
    {
        QSettings store(ini(), QSettings::IniFormat);
        Settings s(&store);
        QSignalSpy spy(&s, &Settings::languageChanged);
        s.setLanguage("de");
        QCOMPARE(s.language(), QStringLiteral("en"));
        QCOMPARE(spy.count(), 0);
    }
    void cycle()
    {
        QSettings store(ini(), QSettings::IniFormat);
        Settings s(&store);
        s.cycleLanguage();
        QCOMPARE(s.language(), QStringLiteral("bg"));
        s.cycleLanguage();
        QCOMPARE(s.language(), QStringLiteral("en"));
        s.cycleSpeedUnit();
        QCOMPARE(s.speedUnit(), Units::Speed::Mph);
        s.cycleTempUnit();
        QCOMPARE(s.tempUnit(), Units::Temp::F);
    }
    void unitsHelperFollowsSettings()
    {
        QSettings store(ini(), QSettings::IniFormat);
        Settings s(&store);
        UnitsHelper u(&s);
        QSignalSpy spy(&u, &UnitsHelper::unitsChanged);
        QCOMPARE(u.speedLabel(), QStringLiteral("km/h"));
        s.cycleSpeedUnit();
        QCOMPARE(u.speedLabel(), QStringLiteral("mph"));
        QCOMPARE(spy.count(), 1);
    }
};

QTEST_GUILESS_MAIN(TstSettings)
#include "tst_settings.moc"
