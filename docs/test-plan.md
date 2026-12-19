# План тестирования

| Функция / модуль | Сценарий | Входные данные | Ожидаемый результат | Тип |
|---|---|---|---|---|
| `input::ParsePositiveDouble` | Корректное дробное число | `"12.5"` | `12.5` | Позитивный |
| `input::ParsePositiveDouble` | Минимальное положительное значение | `"0.01"` | `0.01` | Граничный |
| `input::ParsePositiveDouble` | Нулевое или отрицательное значение | `"0"` / `"-5.2"` | `std::invalid_argument` | Негативный |
| `input::ParsePositiveDouble` | Пустая строка или текст | `""` / `"abc"` | `std::invalid_argument` | Негативный |
| `input::ParseTariffCode` | Допустимый код тарифа (1..3) | `1`, `2`, `3` | `Economy` / `Comfort` / `Business` | Позитивный |
| `input::ParseTariffCode` | Код вне диапазона | `0` / `4` | `std::out_of_range` | Негативный |
| `calc::CalculateTripCost` | Стандартный расчёт (Comfort, 10 км) | `km=10.0, Comfort, discount=0` | `250.0` | Позитивный |
| `calc::CalculateTripCost` | Нулевой пробег | `km=0.0, Economy, discount=0` | `0.0` | Граничный |
| `calc::CalculateTripCost` | Максимальная скидка 100% | `km=10.0, Business, discount=100` | `0.0` | Граничный |
| `calc::CalculateTripCost` | Отрицательный пробег или скидка > 100% | `km=-1.0` или `discount=105` | `std::invalid_argument` | Негативный |
| `output::FormatSummary` | Форматирование итоговой сводки | `10.0, "Comfort", 250.0` | `"Тариф: Comfort | Дистанция: 10.0 км | Итого: 250.00 руб."` | Позитивный |
| `output::FormatSummary` | Нулевая сумма | `0.0, "Economy", 0.0` | `"Тариф: Economy | Дистанция: 0.0 км | Итого: 0.00 руб."` | Граничный |
