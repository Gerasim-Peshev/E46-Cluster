#include "AppController.h"
#include "MenuController.h"
#include "Settings.h"
#include "VehicleState.h"
#include <QCoreApplication>
#include <QProcess>

AppController::AppController(Settings* settings, ThemeRegistry* registry, MenuController* menu, VehicleState* vehicle,
                             QObject* parent)
    : QObject(parent), m_settings(settings), m_registry(registry), m_vehicle(vehicle)
{
    // The saved id stays as it is even if that theme is missing, so it comes back when the folder does.
    m_theme = m_registry->resolve(m_settings->themeId());
    connect(menu, &MenuController::themeSelected, this, &AppController::selectTheme);
    connect(menu, &MenuController::carPlayOnlyToggled, this, &AppController::toggleCarPlayOnly);
    connect(menu, &MenuController::restartRequested, this, &AppController::restart);
    connect(m_vehicle, &VehicleState::headlightsOnChanged, this, &AppController::nightChanged);
}

bool AppController::night() const { return m_vehicle->headlightsOn(); }

void AppController::selectTheme(const QString& id)
{
    const auto theme = m_registry->find(id);
    if (!theme)
        return;
    m_settings->setThemeId(id);
    setCarPlayOnly(false);
    if (theme->id != m_theme.id) {
        m_theme = *theme;
        emit themeChanged();
    }
}

void AppController::toggleCarPlayOnly() { setCarPlayOnly(!m_carPlayOnly); }

void AppController::restart()
{
    // On the car the ESP32 power-cycles the Pi; on a computer we relaunch the app.
    QProcess::startDetached(QCoreApplication::applicationFilePath(), QCoreApplication::arguments().mid(1));
    QCoreApplication::quit();
}

void AppController::setCarPlayOnly(bool on)
{
    if (on == m_carPlayOnly)
        return;
    m_carPlayOnly = on;
    emit carPlayOnlyChanged();
}

void AppController::themeFailed()
{
    if (m_theme.id == ThemeRegistry::fallback().id)
        return; // nothing left to try
    qWarning("Theme '%s' failed to load, trying another one", qPrintable(m_theme.id));
    m_failed.insert(m_theme.id);
    ThemeInfo next = ThemeRegistry::fallback();
    const auto themes = m_registry->themes();
    for (const ThemeInfo& t : themes) {
        if (m_failed.contains(t.id))
            continue;
        if (t.id == QLatin1String("car-data")) {
            next = t;
            break;
        }
        if (next.id == ThemeRegistry::fallback().id)
            next = t;
    }
    m_theme = next;
    emit themeChanged();
}
