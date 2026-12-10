#include "GearEstimator.h"
#include <cmath>

int estimateGear(double speedKmh, int rpm, const GearConfig& cfg)
{
    if (speedKmh < cfg.minSpeedKmh || rpm < cfg.minRpm || cfg.tyreCircumferenceM <= 0 || cfg.finalDrive <= 0)
        return 0;
    const double wheelRpm = speedKmh * 1000.0 / 60.0 / cfg.tyreCircumferenceM;
    const double ratio = rpm / (wheelRpm * cfg.finalDrive);

    int best = 0;
    double bestError = cfg.tolerance;
    for (int i = 0; i < cfg.ratios.size(); ++i) {
        const double error = std::abs(ratio - cfg.ratios[i]) / cfg.ratios[i];
        if (error <= bestError) {
            bestError = error;
            best = i + 1;
        }
    }
    return best;
}
