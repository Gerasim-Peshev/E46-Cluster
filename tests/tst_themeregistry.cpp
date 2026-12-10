#include <QtTest>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "core/ThemeRegistry.h"

static void writeFile(const QString& path, const QByteArray& data)
{
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write(data);
}

static void makeTheme(const QString& root, const QString& folder, const QByteArray& json, bool withEntry = true)
{
    writeFile(root + "/" + folder + "/theme.json", json);
    if (withEntry)
        writeFile(root + "/" + folder + "/Theme.qml", "import QtQuick\nItem {}\n");
}

static QByteArray themeJson(const char* id, const char* name, const char* zone)
{
    return QByteArray("{\"id\":\"") + id + "\",\"name\":\"" + name + "\",\"carplayZone\":\"" + zone
        + "\",\"entry\":\"Theme.qml\"}";
}

class TstThemeRegistry : public QObject {
    Q_OBJECT
private slots:
    void scansValid()
    {
        QTemporaryDir dir;
        makeTheme(dir.path(), "b", themeJson("rpm-center", "RPM centre", "right"));
        makeTheme(dir.path(), "a", themeJson("car-data", "Car data", "none"));
        ThemeRegistry r(dir.path());
        const auto themes = r.themes();
        QCOMPARE(themes.size(), 2);
        QCOMPARE(themes[0].id, QStringLiteral("car-data")); // sorted by name
        QCOMPARE(themes[1].id, QStringLiteral("rpm-center"));
        QCOMPARE(themes[0].entryUrl, QUrl::fromLocalFile(dir.path() + "/a/Theme.qml"));
    }
    void skipsBroken()
    {
        QTemporaryDir dir;
        makeTheme(dir.path(), "good", themeJson("car-data", "Car data", "none"));
        makeTheme(dir.path(), "badjson", "{ not json");
        makeTheme(dir.path(), "noentry", themeJson("x1", "No entry", "none"), false);
        makeTheme(dir.path(), "badzone", themeJson("x2", "Bad zone", "left"));
        makeTheme(dir.path(), "zz-dupe", themeJson("car-data", "Duplicate", "full"));
        makeTheme(dir.path(), "noid", themeJson("", "No id", "none"));
        ThemeRegistry r(dir.path());
        QCOMPARE(r.themes().size(), 1);
        QCOMPARE(r.themes()[0].name, QStringLiteral("Car data"));
    }
    void resolveFallbacks()
    {
        QTemporaryDir dir;
        makeTheme(dir.path(), "m", themeJson("map-center", "Map centre", "center"));
        makeTheme(dir.path(), "c", themeJson("car-data", "Car data", "none"));
        ThemeRegistry r(dir.path());
        QCOMPARE(r.resolve("map-center").id, QStringLiteral("map-center"));
        QCOMPARE(r.resolve("deleted-theme").id, QStringLiteral("car-data"));

        QTemporaryDir dir2;
        makeTheme(dir2.path(), "m", themeJson("map-center", "Map centre", "center"));
        ThemeRegistry r2(dir2.path());
        QCOMPARE(r2.resolve("deleted-theme").id, QStringLiteral("map-center"));

        QTemporaryDir empty;
        ThemeRegistry r3(empty.path());
        const ThemeInfo fb = r3.resolve("anything");
        QCOMPARE(fb.id, QStringLiteral("fallback"));
        QCOMPARE(fb.entryUrl, QUrl("qrc:/qt/qml/Cluster/FallbackTheme.qml"));
        QCOMPARE(fb.zone, CarPlayZone::None);

        ThemeRegistry r4(empty.path() + "/does-not-exist");
        QCOMPARE(r4.resolve("x").id, QStringLiteral("fallback"));
    }
    void zoneParsing()
    {
        QTemporaryDir dir;
        makeTheme(dir.path(), "a", themeJson("a", "A", "right"));
        makeTheme(dir.path(), "b", themeJson("b", "B", "full"));
        makeTheme(dir.path(), "c", themeJson("c", "C", "center"));
        ThemeRegistry r(dir.path());
        QCOMPARE(r.find("a")->zone, CarPlayZone::Right);
        QCOMPARE(r.find("b")->zone, CarPlayZone::Full);
        QCOMPARE(r.find("c")->zone, CarPlayZone::Center);
        QVERIFY(!r.find("zzz").has_value());
        QCOMPARE(zoneName(CarPlayZone::Right), QStringLiteral("right"));
    }
};

QTEST_GUILESS_MAIN(TstThemeRegistry)
#include "tst_themeregistry.moc"
