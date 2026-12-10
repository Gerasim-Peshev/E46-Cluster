#include "MenuController.h"
#include "Settings.h"
#include "Strings.h"
#include "ThemeRegistry.h"

using Input::Button;
using Input::Press;

namespace {
QVariantMap item(const QString& id, const QString& label, const QString& value = {})
{
    return { { "id", id }, { "label", label }, { "value", value } };
}
} // namespace

MenuController::MenuController(Settings* settings, Strings* strings, ThemeRegistry* registry, QObject* parent)
    : QObject(parent), m_settings(settings), m_strings(strings), m_registry(registry)
{
    connect(m_strings, &Strings::languageChanged, this, &MenuController::rebuild);
    connect(m_settings, &Settings::themeIdChanged, this, &MenuController::rebuild);
    connect(m_settings, &Settings::speedUnitChanged, this, &MenuController::rebuild);
    connect(m_settings, &Settings::tempUnitChanged, this, &MenuController::rebuild);
    connect(m_registry, &ThemeRegistry::themesChanged, this, &MenuController::rebuild);
    rebuild();
}

QString MenuController::title() const
{
    if (m_level == QLatin1String("themes")) return m_strings->t("menu.themes");
    if (m_level == QLatin1String("settings")) return m_strings->t("menu.settings");
    return m_strings->t("menu.title");
}

void MenuController::handle(Button button, Press press)
{
    if (!m_open) {
        if (button == Button::RT && press == Press::Short) {
            setLevel(QStringLiteral("root"), 0);
            setOpen(true);
        } else if (button == Button::RT && press == Press::Long) {
            emit carPlayOnlyToggled();
        }
        return;
    }
    if (button == Button::RT) {
        if (press == Press::Short)
            back();
        else
            setOpen(false);
    } else if (press == Press::Short) {
        if (!m_items.isEmpty())
            setFocus((m_focus + 1) % m_items.size());
    } else {
        activate();
    }
}

void MenuController::activate()
{
    const QString id = focusedId();
    if (m_level == QLatin1String("root")) {
        if (id == QLatin1String("themes")) {
            int focus = 0;
            const auto themes = m_registry->themes();
            for (int i = 0; i < themes.size(); ++i)
                if (themes[i].id == m_settings->themeId())
                    focus = i;
            setLevel(QStringLiteral("themes"), focus);
        } else if (id == QLatin1String("carplayOnly")) {
            setOpen(false);
            emit carPlayOnlyToggled();
        } else if (id == QLatin1String("settings")) {
            setLevel(QStringLiteral("settings"), 0);
        }
    } else if (m_level == QLatin1String("themes")) {
        if (id.isEmpty())
            return;
        setOpen(false);
        emit themeSelected(id);
    } else if (m_level == QLatin1String("settings")) {
        if (id == QLatin1String("language")) m_settings->cycleLanguage();
        else if (id == QLatin1String("speedUnit")) m_settings->cycleSpeedUnit();
        else if (id == QLatin1String("tempUnit")) m_settings->cycleTempUnit();
        else if (id == QLatin1String("restart")) emit restartRequested();
    }
}

void MenuController::back()
{
    if (m_level == QLatin1String("themes"))
        setLevel(QStringLiteral("root"), 0);
    else if (m_level == QLatin1String("settings"))
        setLevel(QStringLiteral("root"), 2);
    else
        setOpen(false);
}

void MenuController::rebuild()
{
    QVariantList items;
    if (m_level == QLatin1String("themes")) {
        for (const ThemeInfo& t : m_registry->themes())
            items << item(t.id, t.name, t.id == m_settings->themeId() ? QStringLiteral("active") : QString());
    } else if (m_level == QLatin1String("settings")) {
        items << item("language", m_strings->t("settings.language"), m_strings->t("lang." + m_settings->language()))
              << item("speedUnit", m_strings->t("settings.speedUnit"), Units::speedLabel(m_settings->speedUnit()))
              << item("tempUnit", m_strings->t("settings.tempUnit"), Units::tempLabel(m_settings->tempUnit()))
              << item("restart", m_strings->t("settings.restart"));
    } else {
        items << item("themes", m_strings->t("menu.themes")) << item("carplayOnly", m_strings->t("menu.carplayOnly"))
              << item("settings", m_strings->t("menu.settings"));
    }
    m_items = items;
    emit itemsChanged();
    if (m_focus >= m_items.size())
        setFocus(m_items.isEmpty() ? 0 : m_items.size() - 1);
}

QString MenuController::focusedId() const
{
    if (m_focus < 0 || m_focus >= m_items.size())
        return {};
    return m_items.at(m_focus).toMap().value("id").toString();
}

void MenuController::setOpen(bool open)
{
    if (open == m_open)
        return;
    m_open = open;
    emit openChanged();
}

void MenuController::setLevel(const QString& level, int focus)
{
    const bool changed = level != m_level;
    m_level = level;
    rebuild();
    setFocus(focus);
    if (changed)
        emit levelChanged();
}

void MenuController::setFocus(int index)
{
    if (index == m_focus)
        return;
    m_focus = index;
    emit focusIndexChanged();
}
