#include "Strings.h"
#include "Settings.h"
#include <QFile>
#include <QJsonDocument>

namespace {
QJsonObject loadTable(const QString& path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        qWarning("Strings: cannot open %s", qPrintable(path));
        return {};
    }
    return QJsonDocument::fromJson(f.readAll()).object();
}
} // namespace

Strings::Strings(QObject* parent)
    : Strings(loadTable(QStringLiteral(":/i18n/en.json")), loadTable(QStringLiteral(":/i18n/bg.json")), parent)
{
}

Strings::Strings(QJsonObject en, QJsonObject bg, QObject* parent)
    : QObject(parent), m_en(std::move(en)), m_bg(std::move(bg))
{
}

void Strings::setLanguage(const QString& code)
{
    if (code == m_language || (code != QLatin1String("en") && code != QLatin1String("bg")))
        return;
    m_language = code;
    ++m_revision;
    emit languageChanged();
}

QString Strings::t(const QString& key) const
{
    if (m_language == QLatin1String("bg")) {
        const QString bg = m_bg.value(key).toString();
        if (!bg.isEmpty())
            return bg;
    }
    const QString en = m_en.value(key).toString();
    return en.isEmpty() ? key : en;
}

void bindLanguage(Settings* settings, Strings* strings)
{
    strings->setLanguage(settings->language());
    QObject::connect(settings, &Settings::languageChanged, strings,
                     [settings, strings] { strings->setLanguage(settings->language()); });
}
