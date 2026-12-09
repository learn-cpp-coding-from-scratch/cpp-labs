#include "expression_calculator.hpp"

#include <string>
#include <string_view>
#include <vector>
// TODO: напишите решение

ExpressionCalculator::ExpressionCalculator(StackKind kind) : stackKind_{kind} {}

int ExpressionCalculator::evaluateMinMax(std::string_view formula) const
{
    // TODO: напишите решение
    return 0;
}

std::vector<std::string> ExpressionCalculator::toPostfix(std::string_view expression) const
{
    // TODO: напишите решение
    return {};
}

long long ExpressionCalculator::evaluatePostfix(const std::vector<std::string>& postfix) const
{
    // TODO: напишите решение
    return 0;
}

long long ExpressionCalculator::evaluate(std::string_view expression) const
{
    // TODO: напишите решение
    return 0;
}
