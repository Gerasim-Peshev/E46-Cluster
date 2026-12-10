#include "VehicleState.h"

VehicleState::VehicleState(QObject* parent) : QObject(parent) {}

void VehicleState::setGearConfig(const GearConfig& cfg)
{
    m_gearConfig = cfg;
    afterChange();
}

void VehicleState::afterChange()
{
    const int gear = estimateGear(m_speedKmh, m_rpm, m_gearConfig);
    if (gear != m_gear) {
        m_gear = gear;
        emit gearChanged();
    }
    const bool any = m_lampOil || m_lampCharge || m_lampBrake || m_lampCheckEngine || m_turnLeft
        || m_turnRight || m_highBeam;
    if (any != m_anyLamp) {
        m_anyLamp = any;
        emit anyLampActiveChanged();
    }
}
