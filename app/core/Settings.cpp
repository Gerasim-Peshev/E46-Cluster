#include "Settings.h"
#include <QSettings>

namespace {
bool validLanguage(const QString& code) { return code == QLatin1String("en") || code == QLatin1String("bg"); }
}

Settings::Settings(QSettings* store, QObject* parent) : QObject(parent), m_store(store)
{
    m_themeId = m_store->value("themeId", QStringLiteral("car-data")).toString();
    const QString lang = m_store->value("language", QStringLiteral("en")).toString();
    m_language = validLanguage(lang) ? lang : QStringLiteral("en");
    m_speedUnit = m_store->value("speedUnit").toString() == QLatin1String("mph") ? Units::Speed::Mph : Units::Speed::Kmh;
    m_tempUnit = m_store->value("tempUnit").toString() == QLatin1String("F") ? Units::Temp::F : Units::Temp::C;
}

void Settings::setThemeId(const QString& id)
{
    if (id == m_themeId)
        return;
    m_themeId = id;
    m_store->setValue("themeId", id);
    m_store->sync();
    emit themeIdChanged();
}

void Settings::setLanguage(const QString& code)
{
    if (!validLanguage(code) || code == m_language)
        return;
    m_language = code;
    m_store->setValue("language", code);
    m_store->sync();
    emit languageChanged();
}

void Settings::setSpeedUnit(Units::Speed unit)
{
    if (unit == m_speedUnit)
        return;
    m_speedUnit = unit;
    m_store->setValue("speedUnit", unit == Units::Speed::Mph ? "mph" : "kmh");
    m_store->sync();
    emit speedUnitChanged();
}

void Settings::setTempUnit(Units::Temp unit)
{
    if (unit == m_tempUnit)
        return;
    m_tempUnit = unit;
    m_store->setValue("tempUnit", unit == Units::Temp::F ? "F" : "C");
    m_store->sync();
    emit tempUnitChanged();
}

void Settings::cycleLanguage() { setLanguage(m_language == QLatin1String("en") ? "bg" : "en"); }
void Settings::cycleSpeedUnit() { setSpeedUnit(m_speedUnit == Units::Speed::Kmh ? Units::Speed::Mph : Units::Speed::Kmh); }
void Settings::cycleTempUnit() { setTempUnit(m_tempUnit == Units::Temp::C ? Units::Temp::F : Units::Temp::C); }
