#include "output.h"
#include <iostream>
#include <sstream>
#include <iomanip>

namespace output {

std::string FormatSummary(double distanceKm, const std::string& tariffName, double totalCost) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1)
        << "Тариф: " << tariffName
        << " | Дистанция: " << distanceKm << " км"
        << " | Итого: " << std::setprecision(2) << totalCost << " руб.";
    return oss.str();
}

void PrintSummary(const std::string& summary) {
    std::cout << summary << std::endl;
}

} // namespace output
