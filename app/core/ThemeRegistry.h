#pragma once
#include <QList>
#include <QObject>
#include <QString>
#include <QUrl>
#include <optional>

enum class CarPlayZone { None, Full, Center, Right };
QString zoneName(CarPlayZone zone); // "none" | "full" | "center" | "right"

struct ThemeInfo {
    QString id;
    QString name;
    CarPlayZone zone = CarPlayZone::None;
    QUrl entryUrl;
};

// Finds theme folders (theme.json + QML) on disk. Broken folders are skipped with a warning.
class ThemeRegistry : public QObject {
    Q_OBJECT
public:
    explicit ThemeRegistry(QString themesDir, QObject* parent = nullptr);

    void rescan();
    QString themesDir() const { return m_dir; }
    QList<ThemeInfo> themes() const { return m_themes; } // sorted by name
    std::optional<ThemeInfo> find(const QString& id) const;
    // Saved theme if present, else "car-data", else the first theme, else the built-in fallback.
    ThemeInfo resolve(const QString& savedId) const;

    static ThemeInfo fallback();

signals:
    void themesChanged();

private:
    QString m_dir;
    QList<ThemeInfo> m_themes;
};
