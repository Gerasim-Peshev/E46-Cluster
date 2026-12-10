#pragma once
#include <QObject>
#include <QSet>
#include <QString>
#include <QUrl>
#include "ThemeRegistry.h"

class Settings;
class MenuController;
class VehicleState;

// Which theme is on screen, and whether "CarPlay only" is showing on top of it.
class AppController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QUrl themeUrl READ themeUrl NOTIFY themeChanged)
    Q_PROPERTY(QString themeId READ themeId NOTIFY themeChanged)
    Q_PROPERTY(QString carPlayZone READ carPlayZone NOTIFY themeChanged)
    Q_PROPERTY(bool carPlayOnly READ carPlayOnly NOTIFY carPlayOnlyChanged)
    Q_PROPERTY(bool night READ night NOTIFY nightChanged)
public:
    AppController(Settings* settings, ThemeRegistry* registry, MenuController* menu, VehicleState* vehicle,
                  QObject* parent = nullptr);

    QUrl themeUrl() const { return m_theme.entryUrl; }
    QString themeId() const { return m_theme.id; }
    QString carPlayZone() const { return zoneName(m_theme.zone); }
    bool carPlayOnly() const { return m_carPlayOnly; }
    bool night() const;

public slots:
    void selectTheme(const QString& id);
    void toggleCarPlayOnly();
    void restart();
    // Called by QML when the current theme fails to load: switch to another theme for this run.
    void themeFailed();

signals:
    void themeChanged();
    void carPlayOnlyChanged();
    void nightChanged();

private:
    void setCarPlayOnly(bool on);

    Settings* m_settings;
    ThemeRegistry* m_registry;
    VehicleState* m_vehicle;
    ThemeInfo m_theme;
    bool m_carPlayOnly = false;
    QSet<QString> m_failed;
};
