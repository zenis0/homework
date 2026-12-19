#include "calculation.h"
#include <stdexcept>
#include <cmath>

namespace calc {

double GetRatePerKm(input::Tariff tariff) {
    switch (tariff) {
        case input::Tariff::Economy:  return 15.0;
        case input::Tariff::Comfort:  return 25.0;
        case input::Tariff::Business: return 40.0;
        default: throw std::invalid_argument("Unsupported tariff");
    }
}

double CalculateTripCost(double distanceKm, input::Tariff tariff, double discountPercent) {
    if (distanceKm < 0.0) {
        throw std::invalid_argument("Distance cannot be negative");
    }
    if (discountPercent < 0.0 || discountPercent > 100.0) {
        throw std::invalid_argument("Discount must be in range [0, 100]");
    }
    double raw = distanceKm * GetRatePerKm(tariff);
    double total = raw * (1.0 - discountPercent / 100.0);
    return std::round(total * 100.0) / 100.0;
}

} // namespace calc
