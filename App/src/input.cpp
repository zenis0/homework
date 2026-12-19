#include "input.h"
#include <stdexcept>
#include <cctype>

namespace input {

namespace {
std::string Trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}
} // namespace

double ParseNonNegativeDouble(const std::string& raw) {
    std::string trimmed = Trim(raw);
    if (trimmed.empty()) {
        throw std::invalid_argument("Empty numeric input");
    }
    size_t processed = 0;
    double value = 0.0;
    try {
        value = std::stod(trimmed, &processed);
    } catch (const std::exception&) {
        throw std::invalid_argument("Invalid number format");
    }
    if (processed != trimmed.size() || value < 0.0) {
        throw std::invalid_argument("Number must be non-negative");
    }
    return value;
}

double ParsePositiveDouble(const std::string& raw) {
    double value = ParseNonNegativeDouble(raw);
    if (value <= 0.0) {
        throw std::invalid_argument("Number must be greater than zero");
    }
    return value;
}

Tariff ParseTariffCode(int code) {
    switch (code) {
        case 1: return Tariff::Economy;
        case 2: return Tariff::Comfort;
        case 3: return Tariff::Business;
        default: throw std::out_of_range("Tariff code must be between 1 and 3");
    }
}

std::string TariffToString(Tariff tariff) {
    switch (tariff) {
        case Tariff::Economy: return "Economy";
        case Tariff::Comfort: return "Comfort";
        case Tariff::Business: return "Business";
        default: return "Unknown";
    }
}

} // namespace input
