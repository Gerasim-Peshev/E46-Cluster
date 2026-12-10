#include "SimulatorSource.h"
#include "core/VehicleState.h"
#include <algorithm>

namespace {
constexpr double kAccelKmhPerS = 3.0;
constexpr double kBrakeKmhPerS = 6.0;
constexpr double kCruiseKmh = 120.0;
constexpr double kCruiseMs = 20000;
constexpr double kIdleMs = 3000;
constexpr int kUpshiftRpm = 3500;
constexpr int kDownshiftRpm = 1500;
constexpr int kIdleRpm = 800;
constexpr int kMaxRpm = 6500;
} // namespace

SimulatorSource::SimulatorSource(VehicleState* vehicle, QObject* parent) : QObject(parent), m_vehicle(vehicle)
{
    // Plausible starting values so the gauges aren't all at zero.
    m_vehicle->setFuelPercent(64);
    m_vehicle->setCoolantC(20);
    m_vehicle->setOutsideTempC(12);
    m_timer.setInterval(33);
    connect(&m_timer, &QTimer::timeout, this, [this] { step(33); });
}

void SimulatorSource::setDemo(bool on)
{
    if (on == m_demo)
        return;
    m_demo = on;
    if (on) {
        m_phase = Phase::Idle;
        m_phaseMs = m_totalMs = 0;
        m_speed = 0;
        m_gear = 0;
        if (m_vehicle->fuelPercent() <= 0)
            m_vehicle->setFuelPercent(64);
        m_timer.start();
    } else {
        m_timer.stop();
    }
    emit demoChanged();
}

void SimulatorSource::set(const QString& property, const QVariant& value)
{
    setDemo(false);
    m_vehicle->setProperty(property.toUtf8().constData(), value);
}

void SimulatorSource::step(int dtMs)
{
    if (!m_demo)
        return;
    const GearConfig& cfg = m_vehicle->gearConfig();
    const double dt = dtMs / 1000.0;
    m_phaseMs += dtMs;
    m_totalMs += dtMs;

    auto rpmFor = [&](double speed, int gear) {
        if (gear <= 0)
            return double(kIdleRpm);
        const double wheelRpm = speed * 1000.0 / 60.0 / cfg.tyreCircumferenceM;
        return wheelRpm * cfg.finalDrive * cfg.ratios.at(gear - 1);
    };

    double consumption = 0.8;
    switch (m_phase) {
    case Phase::Idle:
        m_speed = 0;
        m_gear = 0;
        if (m_phaseMs >= kIdleMs) {
            m_phase = Phase::Accelerate;
            m_phaseMs = 0;
            m_gear = 1;
        }
        break;
    case Phase::Accelerate:
        m_speed = std::min(kCruiseKmh, m_speed + kAccelKmhPerS * dt);
        if (m_gear < cfg.ratios.size() && rpmFor(m_speed, m_gear) >= kUpshiftRpm)
            ++m_gear;
        consumption = 14.0;
        if (m_speed >= kCruiseKmh) {
            m_phase = Phase::Cruise;
            m_phaseMs = 0;
        }
        break;
    case Phase::Cruise:
        consumption = 7.2;
        if (m_phaseMs >= kCruiseMs) {
            m_phase = Phase::Brake;
            m_phaseMs = 0;
        }
        break;
    case Phase::Brake:
        m_speed = std::max(0.0, m_speed - kBrakeKmhPerS * dt);
        while (m_gear > 1 && rpmFor(m_speed, m_gear) < kDownshiftRpm)
            --m_gear;
        if (m_speed < 10)
            m_gear = 0; // clutch in
        consumption = 0;
        if (m_speed <= 0) {
            m_phase = Phase::Idle;
            m_phaseMs = 0;
        }
        break;
    }

    const double rpm = std::clamp(std::max(rpmFor(m_speed, m_gear), double(kIdleRpm)), 0.0, double(kMaxRpm));
    m_vehicle->setSpeedKmh(m_speed);
    m_vehicle->setRpm(int(rpm));
    m_vehicle->setConsumptionL100(consumption);
    m_vehicle->setCoolantC(std::min(90.0, 20.0 + 70.0 * m_totalMs / 120000.0));
}
