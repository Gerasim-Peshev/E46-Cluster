#include <QtTest>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>
#include <QTemporaryDir>
#include "core/Settings.h"
#include "core/Strings.h"

static QJsonObject loadTable(const QString& path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    return QJsonDocument::fromJson(f.readAll()).object();
}

class TstStrings : public QObject {
    Q_OBJECT
private slots:
    void english()
    {
        Strings s;
        QCOMPARE(s.language(), QStringLiteral("en"));
        QCOMPARE(s.t("menu.themes"), QStringLiteral("Themes"));
    }
    void bulgarian()
    {
        Strings s;
        s.setLanguage("bg");
        QCOMPARE(s.t("menu.themes"), QStringLiteral("Теми"));
    }
    void missingBulgarianFallsBackToEnglish()
    {
        QJsonObject en { { "menu.settings", "Settings" } };
        QJsonObject bg { { "menu.themes", "Теми" } };
        Strings s(en, bg);
        s.setLanguage("bg");
        QCOMPARE(s.t("menu.settings"), QStringLiteral("Settings"));
    }
    void unknownKeyReturnsKey()
    {
        Strings s;
        QCOMPARE(s.t("no.such.key"), QStringLiteral("no.such.key"));
    }
    void languageSignal()
    {
        Strings s;
        QSignalSpy spy(&s, &Strings::languageChanged);
        s.setLanguage("bg");
        s.setLanguage("bg");
        QCOMPARE(spy.count(), 1);
    }
    void tablesComplete()
    {
        const QJsonObject en = loadTable(":/i18n/en.json");
        const QJsonObject bg = loadTable(":/i18n/bg.json");
        QVERIFY(!en.isEmpty());
        for (auto it = en.begin(); it != en.end(); ++it)
            QVERIFY2(bg.contains(it.key()) && !bg.value(it.key()).toString().isEmpty(), qPrintable(it.key()));
    }
    void bindLanguageFollowsSettings()
    {
        QTemporaryDir dir;
        QSettings store(dir.filePath("s.ini"), QSettings::IniFormat);
        Settings settings(&store);
        settings.setLanguage("bg");
        Strings s;
        bindLanguage(&settings, &s);
        QCOMPARE(s.language(), QStringLiteral("bg"));
        settings.cycleLanguage();
        QCOMPARE(s.language(), QStringLiteral("en"));
    }
};

QTEST_GUILESS_MAIN(TstStrings)
#include "tst_strings.moc"
