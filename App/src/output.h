#pragma once
#include <string>

namespace output {

std::string FormatSummary(double distanceKm, const std::string& tariffName, double totalCost);
void PrintSummary(const std::string& summary);

} // namespace output
