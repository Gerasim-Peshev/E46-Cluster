#include "Units.h"
#include "Settings.h"

namespace Units {
double speed(double kmh, Speed unit) { return unit == Speed::Mph ? kmh / 1.609344 : kmh; }
double temp(double celsius, Temp unit) { return unit == Temp::F ? celsius * 9.0 / 5.0 + 32.0 : celsius; }
QString speedLabel(Speed unit) { return unit == Speed::Mph ? QStringLiteral("mph") : QStringLiteral("km/h"); }
QString tempLabel(Temp unit) { return unit == Temp::F ? QStringLiteral("°F") : QStringLiteral("°C"); }
} // namespace Units

UnitsHelper::UnitsHelper(QObject* parent) : QObject(parent) {}

UnitsHelper::UnitsHelper(Settings* settings, QObject* parent) : QObject(parent), m_settings(settings)
{
    connect(settings, &Settings::speedUnitChanged, this, &UnitsHelper::unitsChanged);
    connect(settings, &Settings::tempUnitChanged, this, &UnitsHelper::unitsChanged);
}

double UnitsHelper::speed(double kmh) const { return Units::speed(kmh, speedUnit()); }
double UnitsHelper::temp(double celsius) const { return Units::temp(celsius, tempUnit()); }
QString UnitsHelper::speedLabel() const { return Units::speedLabel(speedUnit()); }
QString UnitsHelper::tempLabel() const { return Units::tempLabel(tempUnit()); }
Units::Speed UnitsHelper::speedUnit() const { return m_settings ? m_settings->speedUnit() : m_speed; }
Units::Temp UnitsHelper::tempUnit() const { return m_settings ? m_settings->tempUnit() : m_temp; }

void UnitsHelper::setSpeedUnit(Units::Speed unit)
{
    if (m_settings) {
        m_settings->setSpeedUnit(unit);
        return;
    }
    if (m_speed == unit)
        return;
    m_speed = unit;
    emit unitsChanged();
}

void UnitsHelper::setTempUnit(Units::Temp unit)
{
    if (m_settings) {
        m_settings->setTempUnit(unit);
        return;
    }
    if (m_temp == unit)
        return;
    m_temp = unit;
    emit unitsChanged();
}
