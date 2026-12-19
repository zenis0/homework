#pragma once
#include "input.h"

namespace calc {

double GetRatePerKm(input::Tariff tariff);
double CalculateTripCost(double distanceKm, input::Tariff tariff, double discountPercent = 0.0);

} // namespace calc
