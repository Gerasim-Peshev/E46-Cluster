#include <QtTest>
#include <QSettings>
#include <QTemporaryDir>
#include "core/MenuController.h"
#include "core/Settings.h"
#include "core/Strings.h"
#include "core/ThemeRegistry.h"
#include "support/TestThemes.h"

using Input::Button;
using Input::Press;

class TstMenu : public QObject {
    Q_OBJECT
    QTemporaryDir m_dir;
    std::unique_ptr<QSettings> m_store;
    std::unique_ptr<Settings> m_settings;
    std::unique_ptr<Strings> m_strings;
    std::unique_ptr<ThemeRegistry> m_registry;
    std::unique_ptr<MenuController> m_menu;

    QStringList ids() const
    {
        QStringList out;
        for (const QVariant& v : m_menu->items())
            out << v.toMap().value("id").toString();
        return out;
    }
    QString label(int i) const { return m_menu->items().at(i).toMap().value("label").toString(); }
    void tap(Button b) { m_menu->handle(b, Press::Short); }
    void hold(Button b) { m_menu->handle(b, Press::Long); }
    int indexOf(const QString& id) const { return ids().indexOf(id); }

private slots:
    void init()
    {
        writeTestThemes(m_dir.path() + "/themes");
        QFile::remove(m_dir.filePath("s.ini"));
        m_store = std::make_unique<QSettings>(m_dir.filePath("s.ini"), QSettings::IniFormat);
        m_settings = std::make_unique<Settings>(m_store.get());
        m_strings = std::make_unique<Strings>();
        bindLanguage(m_settings.get(), m_strings.get());
        m_registry = std::make_unique<ThemeRegistry>(m_dir.path() + "/themes");
        m_menu = std::make_unique<MenuController>(m_settings.get(), m_strings.get(), m_registry.get());
    }
    void cleanup()
    {
        m_menu.reset();
        m_registry.reset();
        m_strings.reset();
        m_settings.reset();
        m_store.reset();
    }

    void openAndItems()
    {
        QVERIFY(!m_menu->isOpen());
        tap(Button::RT);
        QVERIFY(m_menu->isOpen());
        QCOMPARE(m_menu->level(), QStringLiteral("root"));
        QCOMPARE(ids(), QStringList({ "themes", "carplayOnly", "settings" }));
        QCOMPARE(label(0), QStringLiteral("Themes"));
        QCOMPARE(m_menu->focusIndex(), 0);
    }
    void wrap()
    {
        tap(Button::RT);
        tap(Button::Voice);
        tap(Button::Voice);
        QCOMPARE(m_menu->focusIndex(), 2);
        tap(Button::Voice);
        QCOMPARE(m_menu->focusIndex(), 0);
    }
    void enterThemesFocusesActive()
    {
        m_settings->setThemeId("map-center");
        tap(Button::RT);
        hold(Button::Voice);
        QCOMPARE(m_menu->level(), QStringLiteral("themes"));
        QCOMPARE(ids().size(), 4);
        QCOMPARE(m_menu->focusIndex(), indexOf("map-center"));
        QCOMPARE(m_menu->items().at(indexOf("map-center")).toMap().value("value").toString(), QStringLiteral("active"));
    }
    void selectTheme()
    {
        QSignalSpy spy(m_menu.get(), &MenuController::themeSelected);
        tap(Button::RT);
        hold(Button::Voice); // into themes, focus on car-data
        while (ids().at(m_menu->focusIndex()) != QLatin1String("rpm-center"))
            tap(Button::Voice);
        hold(Button::Voice);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.at(0).at(0).toString(), QStringLiteral("rpm-center"));
        QVERIFY(!m_menu->isOpen());
    }
    void backFromSettings()
    {
        tap(Button::RT);
        tap(Button::Voice);
        tap(Button::Voice);
        hold(Button::Voice); // settings
        QCOMPARE(m_menu->level(), QStringLiteral("settings"));
        tap(Button::RT);
        QCOMPARE(m_menu->level(), QStringLiteral("root"));
        QCOMPARE(m_menu->focusIndex(), 2);
        tap(Button::RT);
        QVERIFY(!m_menu->isOpen());
    }
    void rtLongInMenuClosesWithoutCarPlay()
    {
        QSignalSpy spy(m_menu.get(), &MenuController::carPlayOnlyToggled);
        tap(Button::RT);
        tap(Button::Voice);
        tap(Button::Voice);
        hold(Button::Voice);
        hold(Button::RT);
        QVERIFY(!m_menu->isOpen());
        QCOMPARE(spy.count(), 0);
    }
    void closedRtLongTogglesCarPlay()
    {
        QSignalSpy spy(m_menu.get(), &MenuController::carPlayOnlyToggled);
        hold(Button::RT);
        QCOMPARE(spy.count(), 1);
        QVERIFY(!m_menu->isOpen());
    }
    void closedVoiceDoesNothing()
    {
        QSignalSpy a(m_menu.get(), &MenuController::themeSelected);
        QSignalSpy b(m_menu.get(), &MenuController::carPlayOnlyToggled);
        QSignalSpy c(m_menu.get(), &MenuController::restartRequested);
        QSignalSpy open(m_menu.get(), &MenuController::openChanged);
        tap(Button::Voice);
        hold(Button::Voice);
        QVERIFY(!m_menu->isOpen());
        QCOMPARE(a.count() + b.count() + c.count() + open.count(), 0);
    }
    void carPlayOnlyItem()
    {
        QSignalSpy spy(m_menu.get(), &MenuController::carPlayOnlyToggled);
        tap(Button::RT);
        tap(Button::Voice);
        hold(Button::Voice);
        QCOMPARE(spy.count(), 1);
        QVERIFY(!m_menu->isOpen());
    }
    void settingsCycleLanguage()
    {
        tap(Button::RT);
        tap(Button::Voice);
        tap(Button::Voice);
        hold(Button::Voice); // settings, focus 0 = language
        QCOMPARE(ids(), QStringList({ "language", "speedUnit", "tempUnit", "restart" }));
        hold(Button::Voice);
        QCOMPARE(m_settings->language(), QStringLiteral("bg"));
        QCOMPARE(label(0), QStringLiteral("Език"));
        QCOMPARE(m_menu->level(), QStringLiteral("settings"));
        QCOMPARE(m_menu->focusIndex(), 0);
    }
    void settingsCycleSpeedUnit()
    {
        tap(Button::RT);
        tap(Button::Voice);
        tap(Button::Voice);
        hold(Button::Voice);
        tap(Button::Voice);
        hold(Button::Voice);
        QCOMPARE(m_settings->speedUnit(), Units::Speed::Mph);
        QCOMPARE(m_menu->items().at(1).toMap().value("value").toString(), QStringLiteral("mph"));
    }
    void restart()
    {
        QSignalSpy spy(m_menu.get(), &MenuController::restartRequested);
        tap(Button::RT);
        tap(Button::Voice);
        tap(Button::Voice);
        hold(Button::Voice);
        for (int i = 0; i < 3; ++i)
            tap(Button::Voice);
        hold(Button::Voice);
        QCOMPARE(spy.count(), 1);
    }
};

QTEST_GUILESS_MAIN(TstMenu)
#include "tst_menu.moc"
