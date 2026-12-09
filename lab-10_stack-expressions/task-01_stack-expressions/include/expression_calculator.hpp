#ifndef EXPRESSION_CALCULATOR_HPP
#define EXPRESSION_CALCULATOR_HPP

#include <string>
#include <string_view>
#include <vector>

#include "stack_factory.hpp"

/// Вычисление формул и выражений на стеках заданной реализации (части 2 и 3).
/// Стеки функции-члены создают через StackFactory::makeStack по реализации stackKind_.
class ExpressionCalculator
{
public:
    explicit ExpressionCalculator(StackKind kind);

    /// Значение формулы с min и max (часть 2), вычисленное на стеке, без рекурсии.
    /// Формула без ошибок, между лексемами могут стоять пробелы:
    /// evaluateMinMax("8") - 8, evaluateMinMax("max(4, min(3, 5))") - 4.
    [[nodiscard]] int evaluateMinMax(std::string_view formula) const;

    /// Обратная польская (постфиксная) запись выражения без скобок, последовательность лексем (часть 3):
    /// toPostfix("(2 + 3) * 4") - {"2", "3", "+", "4", "*"}.
    /// Несогласованные скобки, неизвестный символ, пропущенный операнд - исключение std::invalid_argument.
    [[nodiscard]] std::vector<std::string> toPostfix(std::string_view expression) const;

    /// Значение выражения в постфиксной записи, вычисленное на стеке:
    /// evaluatePostfix({"2", "3", "+", "4", "*"}) - 20.
    /// Деление или остаток от деления на 0 - исключение std::domain_error.
    [[nodiscard]] long long evaluatePostfix(const std::vector<std::string>& postfix) const;

    /// evaluatePostfix(toPostfix(expression)): evaluate("10 - 4 - 3") - 3.
    [[nodiscard]] long long evaluate(std::string_view expression) const;

private:
    StackKind stackKind_;
};

#endif // EXPRESSION_CALCULATOR_HPP
