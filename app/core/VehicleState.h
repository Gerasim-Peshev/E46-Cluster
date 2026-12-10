#pragma once
#include <QObject>
#include "GearEstimator.h"

// Declares a read/write property with a change-only setter.
#define CLUSTER_PROP(Type, name, Name)                                         \
    Q_PROPERTY(Type name READ name WRITE set##Name NOTIFY name##Changed)       \
public:                                                                        \
    Type name() const { return m_##name; }                                     \
    void set##Name(Type value)                                                 \
    {                                                                          \
        if (m_##name == value)                                                 \
            return;                                                            \
        m_##name = value;                                                      \
        emit name##Changed();                                                  \
        afterChange();                                                         \
    }                                                                          \
    Q_SIGNAL void name##Changed();                                             \
                                                                               \
private:                                                                       \
    Type m_##name {};

// Every live value the cluster shows. Filled by the simulator now, by the ESP32 later.
class VehicleState : public QObject {
    Q_OBJECT
    CLUSTER_PROP(double, speedKmh, SpeedKmh)
    CLUSTER_PROP(int, rpm, Rpm)
    CLUSTER_PROP(double, coolantC, CoolantC)
    CLUSTER_PROP(double, fuelPercent, FuelPercent)
    CLUSTER_PROP(double, outsideTempC, OutsideTempC)
    CLUSTER_PROP(double, consumptionL100, ConsumptionL100)
    CLUSTER_PROP(bool, headlightsOn, HeadlightsOn)
    CLUSTER_PROP(bool, lampOil, LampOil)
    CLUSTER_PROP(bool, lampCharge, LampCharge)
    CLUSTER_PROP(bool, lampBrake, LampBrake)
    CLUSTER_PROP(bool, lampCheckEngine, LampCheckEngine)
    CLUSTER_PROP(bool, turnLeft, TurnLeft)
    CLUSTER_PROP(bool, turnRight, TurnRight)
    CLUSTER_PROP(bool, highBeam, HighBeam)

    Q_PROPERTY(int gear READ gear NOTIFY gearChanged)
    Q_PROPERTY(bool anyLampActive READ anyLampActive NOTIFY anyLampActiveChanged)

public:
    explicit VehicleState(QObject* parent = nullptr);

    void setGearConfig(const GearConfig& cfg);
    const GearConfig& gearConfig() const { return m_gearConfig; }

    int gear() const { return m_gear; }
    bool anyLampActive() const { return m_anyLamp; }

signals:
    void gearChanged();
    void anyLampActiveChanged();

private:
    void afterChange();

    GearConfig m_gearConfig;
    int m_gear = 0;
    bool m_anyLamp = false;
};
