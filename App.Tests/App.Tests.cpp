#include "CppUnitTest.h"
#include "../App/src/input.h"
#include "../App/src/calculation.h"
#include "../App/src/output.h"
#include <stdexcept>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace AppTests
{
    TEST_CLASS(InputModuleTests)
    {
    public:
        TEST_METHOD_INITIALIZE(Init)
        {
            Logger::WriteMessage(L"Подготовка теста модуля input");
        }

        TEST_METHOD(ParsePositiveDouble_ValidInput_ReturnsValue)
        {
            double actual = input::ParsePositiveDouble("12.5");
            Assert::AreEqual(12.5, actual, 0.001);
        }

        TEST_METHOD(ParsePositiveDouble_BoundaryMin_ReturnsValue)
        {
            double actual = input::ParsePositiveDouble("0.01");
            Assert::AreEqual(0.01, actual, 0.0001);
        }

        TEST_METHOD(ParsePositiveDouble_ZeroOrNegative_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([] { input::ParsePositiveDouble("0"); });
            Assert::ExpectException<std::invalid_argument>([] { input::ParsePositiveDouble("-5.2"); });
        }

        TEST_METHOD(ParsePositiveDouble_EmptyOrGarbage_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([] { input::ParsePositiveDouble(""); });
            Assert::ExpectException<std::invalid_argument>([] { input::ParsePositiveDouble("abc"); });
        }

        TEST_METHOD(ParseTariffCode_ValidCodes_ReturnsEnum)
        {
            Assert::IsTrue(input::Tariff::Economy == input::ParseTariffCode(1));
            Assert::IsTrue(input::Tariff::Comfort == input::ParseTariffCode(2));
            Assert::IsTrue(input::Tariff::Business == input::ParseTariffCode(3));
        }

        TEST_METHOD(ParseTariffCode_OutOfRange_ThrowsException)
        {
            Assert::ExpectException<std::out_of_range>([] { input::ParseTariffCode(0); });
            Assert::ExpectException<std::out_of_range>([] { input::ParseTariffCode(4); });
        }
    };

    TEST_CLASS(CalculationModuleTests)
    {
    public:
        TEST_METHOD(CalculateTripCost_ComfortStandard_ReturnsExpected)
        {
            double cost = calc::CalculateTripCost(10.0, input::Tariff::Comfort, 0.0);
            Assert::AreEqual(250.0, cost, 0.01);
        }

        TEST_METHOD(CalculateTripCost_ZeroDistance_ReturnsZero)
        {
            double cost = calc::CalculateTripCost(0.0, input::Tariff::Economy, 0.0);
            Assert::AreEqual(0.0, cost, 0.01);
        }

        TEST_METHOD(CalculateTripCost_FullDiscount_ReturnsZero)
        {
            double cost = calc::CalculateTripCost(10.0, input::Tariff::Business, 100.0);
            Assert::AreEqual(0.0, cost, 0.01);
        }

        TEST_METHOD(CalculateTripCost_NegativeDistanceOrInvalidDiscount_ThrowsException)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                calc::CalculateTripCost(-1.0, input::Tariff::Economy, 0.0);
            });
            Assert::ExpectException<std::invalid_argument>([] {
                calc::CalculateTripCost(10.0, input::Tariff::Economy, 105.0);
            });
        }
    };

    TEST_CLASS(OutputModuleTests)
    {
    public:
        TEST_METHOD(FormatSummary_StandardValues_FormatsCorrectly)
        {
            std::string actual = output::FormatSummary(10.0, "Comfort", 250.0);
            std::string expected = "Тариф: Comfort | Дистанция: 10.0 км | Итого: 250.00 руб.";
            Assert::AreEqual(expected, actual);
        }

        TEST_METHOD(FormatSummary_ZeroValues_FormatsCorrectly)
        {
            std::string actual = output::FormatSummary(0.0, "Economy", 0.0);
            std::string expected = "Тариф: Economy | Дистанция: 0.0 км | Итого: 0.00 руб.";
            Assert::AreEqual(expected, actual);
        }
    };
}
