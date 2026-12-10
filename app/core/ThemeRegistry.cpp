#include "ThemeRegistry.h"
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <algorithm>

namespace {
std::optional<CarPlayZone> parseZone(const QString& s)
{
    if (s == QLatin1String("none")) return CarPlayZone::None;
    if (s == QLatin1String("full")) return CarPlayZone::Full;
    if (s == QLatin1String("center")) return CarPlayZone::Center;
    if (s == QLatin1String("right")) return CarPlayZone::Right;
    return std::nullopt;
}
} // namespace

QString zoneName(CarPlayZone zone)
{
    switch (zone) {
    case CarPlayZone::Full: return QStringLiteral("full");
    case CarPlayZone::Center: return QStringLiteral("center");
    case CarPlayZone::Right: return QStringLiteral("right");
    case CarPlayZone::None: break;
    }
    return QStringLiteral("none");
}

ThemeRegistry::ThemeRegistry(QString themesDir, QObject* parent) : QObject(parent), m_dir(std::move(themesDir))
{
    rescan();
}

void ThemeRegistry::rescan()
{
    m_themes.clear();
    QSet<QString> seen;
    const QDir root(m_dir);
    const auto folders = root.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QFileInfo& folder : folders) {
        const QString name = folder.fileName();
        QFile f(folder.filePath() + "/theme.json");
        if (!f.open(QIODevice::ReadOnly)) {
            qWarning("Theme '%s' skipped: no theme.json", qPrintable(name));
            continue;
        }
        QJsonParseError err {};
        const QJsonObject o = QJsonDocument::fromJson(f.readAll(), &err).object();
        if (err.error != QJsonParseError::NoError) {
            qWarning("Theme '%s' skipped: theme.json is not valid JSON (%s)", qPrintable(name), qPrintable(err.errorString()));
            continue;
        }
        ThemeInfo info;
        info.id = o.value("id").toString();
        info.name = o.value("name").toString(info.id);
        const auto zone = parseZone(o.value("carplayZone").toString());
        const QString entry = folder.filePath() + "/" + o.value("entry").toString();
        if (info.id.isEmpty()) {
            qWarning("Theme '%s' skipped: empty id", qPrintable(name));
            continue;
        }
        if (seen.contains(info.id)) {
            qWarning("Theme '%s' skipped: duplicate id '%s'", qPrintable(name), qPrintable(info.id));
            continue;
        }
        if (!zone) {
            qWarning("Theme '%s' skipped: carplayZone must be none, full, center or right", qPrintable(name));
            continue;
        }
        if (o.value("entry").toString().isEmpty() || !QFileInfo(entry).isFile()) {
            qWarning("Theme '%s' skipped: entry file missing", qPrintable(name));
            continue;
        }
        info.zone = *zone;
        info.entryUrl = QUrl::fromLocalFile(entry);
        seen.insert(info.id);
        m_themes.append(info);
    }
    std::sort(m_themes.begin(), m_themes.end(),
              [](const ThemeInfo& a, const ThemeInfo& b) { return a.name.localeAwareCompare(b.name) < 0; });
    emit themesChanged();
}

std::optional<ThemeInfo> ThemeRegistry::find(const QString& id) const
{
    for (const ThemeInfo& t : m_themes)
        if (t.id == id)
            return t;
    return std::nullopt;
}

ThemeInfo ThemeRegistry::resolve(const QString& savedId) const
{
    if (auto t = find(savedId)) return *t;
    if (auto t = find(QStringLiteral("car-data"))) return *t;
    if (!m_themes.isEmpty()) return m_themes.first();
    return fallback();
}

ThemeInfo ThemeRegistry::fallback()
{
    return { QStringLiteral("fallback"), QStringLiteral("Fallback"), CarPlayZone::None,
             QUrl(QStringLiteral("qrc:/qt/qml/Cluster/FallbackTheme.qml")) };
}
