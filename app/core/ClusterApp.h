#pragma once
#include <QString>
#include <QStringList>
#include <memory>

class QQmlEngine;
class QSettings;
class AppController;
class MenuController;
class Settings;
class Strings;
class ThemeRegistry;
class UnitsHelper;
class VehicleState;

// Owns and wires every core object; the app and the tests build the same graph.
class ClusterApp {
public:
    ClusterApp(const QString& themesDir, QSettings* store);
    ~ClusterApp();

    // Sets the context properties QML uses: vehicle, units, strings, menu, app.
    void exposeTo(QQmlEngine& engine);

    Settings* settings() const { return m_settings.get(); }
    Strings* strings() const { return m_strings.get(); }
    UnitsHelper* units() const { return m_units.get(); }
    VehicleState* vehicle() const { return m_vehicle.get(); }
    ThemeRegistry* registry() const { return m_registry.get(); }
    MenuController* menu() const { return m_menu.get(); }
    AppController* app() const { return m_app.get(); }

private:
    std::unique_ptr<Settings> m_settings;
    std::unique_ptr<Strings> m_strings;
    std::unique_ptr<UnitsHelper> m_units;
    std::unique_ptr<VehicleState> m_vehicle;
    std::unique_ptr<ThemeRegistry> m_registry;
    std::unique_ptr<MenuController> m_menu;
    std::unique_ptr<AppController> m_app;
};

// Where the themes are: --themes <dir>, then $CLUSTER_THEMES_DIR, then next to the app.
QString findThemesDir(const QStringList& args);
