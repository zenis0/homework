#pragma once
#include <string>

namespace input {

enum class Tariff {
    Economy = 1,
    Comfort = 2,
    Business = 3
};

double ParsePositiveDouble(const std::string& raw);
double ParseNonNegativeDouble(const std::string& raw);
Tariff ParseTariffCode(int code);
std::string TariffToString(Tariff tariff);

} // namespace input
