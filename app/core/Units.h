#pragma once
#include <QObject>
#include <QString>

namespace Units {
Q_NAMESPACE
enum class Speed { Kmh, Mph };
Q_ENUM_NS(Speed)
enum class Temp { C, F };
Q_ENUM_NS(Temp)

double speed(double kmh, Speed unit);
double temp(double celsius, Temp unit);
QString speedLabel(Speed unit);
QString tempLabel(Temp unit);
} // namespace Units

class Settings;

// Unit conversions for QML, following the user's chosen units.
class UnitsHelper : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString speedLabel READ speedLabel NOTIFY unitsChanged)
    Q_PROPERTY(QString tempLabel READ tempLabel NOTIFY unitsChanged)
public:
    explicit UnitsHelper(QObject* parent = nullptr);
    explicit UnitsHelper(Settings* settings, QObject* parent = nullptr);

    Q_INVOKABLE double speed(double kmh) const;
    Q_INVOKABLE double temp(double celsius) const;
    QString speedLabel() const;
    QString tempLabel() const;

    Units::Speed speedUnit() const;
    Units::Temp tempUnit() const;
    void setSpeedUnit(Units::Speed unit);
    void setTempUnit(Units::Temp unit);

signals:
    void unitsChanged();

private:
    Settings* m_settings = nullptr;
    Units::Speed m_speed = Units::Speed::Kmh;
    Units::Temp m_temp = Units::Temp::C;
};
