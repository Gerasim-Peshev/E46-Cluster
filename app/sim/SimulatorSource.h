#pragma once
#include <QObject>
#include <QTimer>
#include <QVariant>

class VehicleState;

// Feeds fake car data: manual values from the panel, or a repeating demo drive.
class SimulatorSource : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool demo READ demo WRITE setDemo NOTIFY demoChanged)
public:
    explicit SimulatorSource(VehicleState* vehicle, QObject* parent = nullptr);

    bool demo() const { return m_demo; }
    void setDemo(bool on);

    // Writes any VehicleState property by name; a manual change stops the demo.
    Q_INVOKABLE void set(const QString& property, const QVariant& value);

    // Advances the demo by dtMs. Deterministic: same steps, same values.
    void step(int dtMs);

signals:
    void demoChanged();

private:
    enum class Phase { Idle, Accelerate, Cruise, Brake };

    VehicleState* m_vehicle;
    QTimer m_timer;
    bool m_demo = false;
    Phase m_phase = Phase::Idle;
    double m_phaseMs = 0;
    double m_totalMs = 0;
    double m_speed = 0;
    int m_gear = 0;
};
