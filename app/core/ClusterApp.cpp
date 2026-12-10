#include "ClusterApp.h"
#include "AppController.h"
#include "MenuController.h"
#include "Settings.h"
#include "Strings.h"
#include "ThemeRegistry.h"
#include "Units.h"
#include "VehicleState.h"
#include <QCoreApplication>
#include <QDir>
#include <QQmlContext>
#include <QQmlEngine>

ClusterApp::ClusterApp(const QString& themesDir, QSettings* store)
    : m_settings(std::make_unique<Settings>(store))
    , m_strings(std::make_unique<Strings>())
    , m_units(std::make_unique<UnitsHelper>(m_settings.get()))
    , m_vehicle(std::make_unique<VehicleState>())
    , m_registry(std::make_unique<ThemeRegistry>(themesDir))
{
    bindLanguage(m_settings.get(), m_strings.get());
    m_menu = std::make_unique<MenuController>(m_settings.get(), m_strings.get(), m_registry.get());
    m_app = std::make_unique<AppController>(m_settings.get(), m_registry.get(), m_menu.get(), m_vehicle.get());
}

ClusterApp::~ClusterApp() = default;

void ClusterApp::exposeTo(QQmlEngine& engine)
{
    engine.addImportPath(QStringLiteral("qrc:/qt/qml"));
    QQmlContext* ctx = engine.rootContext();
    ctx->setContextProperty("vehicle", m_vehicle.get());
    ctx->setContextProperty("units", m_units.get());
    ctx->setContextProperty("strings", m_strings.get());
    ctx->setContextProperty("menu", m_menu.get());
    ctx->setContextProperty("app", m_app.get());
}

QString findThemesDir(const QStringList& args)
{
    const int i = args.indexOf(QStringLiteral("--themes"));
    if (i >= 0 && i + 1 < args.size())
        return args.at(i + 1);
    const QString env = qEnvironmentVariable("CLUSTER_THEMES_DIR");
    if (!env.isEmpty())
        return env;
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString beside = appDir + QStringLiteral("/themes");
    if (QDir(beside).exists())
        return beside;
    return QDir::cleanPath(appDir + QStringLiteral("/../Resources/themes")); // macOS bundle
}
