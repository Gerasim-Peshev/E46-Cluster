#pragma once
#include <QVector>

// Gearbox data used to work out the current gear of a manual box from rpm and speed.
// Defaults: E46 328Ci manual, to be verified against the car in stage 2.
struct GearConfig {
    QVector<double> ratios { 4.21, 2.49, 1.66, 1.24, 1.00 };
    double finalDrive = 2.93;
    double tyreCircumferenceM = 1.952;
    double tolerance = 0.08;
    double minSpeedKmh = 5;
    int minRpm = 1100; // near idle the gear can't be told from rolling in neutral
};

// Returns the gear (1..N) or 0 when it can't be determined (shown as "–").
int estimateGear(double speedKmh, int rpm, const GearConfig& cfg = {});
