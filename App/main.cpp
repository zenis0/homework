#include <iostream>
#include <string>
#include "src/input.h"
#include "src/calculation.h"
#include "src/output.h"

int main() {
    setlocale(LC_ALL, "Russian");
    try {
        std::string distStr;
        int tariffCode = 0;
        std::string discountStr;

        std::cout << "Введите дистанцию (км): ";
        std::getline(std::cin, distStr);
        double km = input::ParseNonNegativeDouble(distStr);

        std::cout << "Выберите тариф (1 - Economy, 2 - Comfort, 3 - Business): ";
        std::cin >> tariffCode;
        std::cin.ignore(10000, '\n');
        input::Tariff tariff = input::ParseTariffCode(tariffCode);

        std::cout << "Введите скидку (0..100%): ";
        std::getline(std::cin, discountStr);
        double discount = discountStr.empty() ? 0.0 : input::ParseNonNegativeDouble(discountStr);

        double total = calc::CalculateTripCost(km, tariff, discount);
        std::string report = output::FormatSummary(km, input::TariffToString(tariff), total);
        output::PrintSummary(report);
    } catch (const std::exception& ex) {
        std::cerr << "Ошибка ввода: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}
