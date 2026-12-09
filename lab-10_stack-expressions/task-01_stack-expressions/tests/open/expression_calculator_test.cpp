#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "expression_calculator.hpp"
#include "stack_factory.hpp"

namespace {

// Каждое вычисление проверяется на всех пяти реализациях стека: результат от реализации не зависит
const StackKind ALL_KINDS[] = {StackKind::ARRAY, StackKind::LINKED, StackKind::NESTED_NODE,
                               StackKind::NESTED_NODE_UNIQUE, StackKind::ADAPTER};

using Tokens = std::vector<std::string>;

} // namespace

TEST(ExpressionCalculatorTest, MinMaxFormula)
{
    for (const StackKind kind : ALL_KINDS) {
        const ExpressionCalculator calculator{kind};
        EXPECT_EQ(calculator.evaluateMinMax("8"), 8);
        EXPECT_EQ(calculator.evaluateMinMax("max(4, min(3, 5))"), 4);
        EXPECT_EQ(calculator.evaluateMinMax("min(min(3, 5), max(2, max(3, 4)))"), 3);
        EXPECT_EQ(calculator.evaluateMinMax("max(1,9)"), 9);
    }
}

TEST(ExpressionCalculatorTest, ToPostfix)
{
    for (const StackKind kind : ALL_KINDS) {
        const ExpressionCalculator calculator{kind};
        EXPECT_EQ(calculator.toPostfix("2 + 3 * 4"), (Tokens{"2", "3", "4", "*", "+"}));
        EXPECT_EQ(calculator.toPostfix("(2 + 3) * 4"), (Tokens{"2", "3", "+", "4", "*"}));
        EXPECT_EQ(calculator.toPostfix("10 - 4 - 3"), (Tokens{"10", "4", "-", "3", "-"})); // левоассоциативность
        EXPECT_EQ(calculator.toPostfix("1 << 2 + 1"), (Tokens{"1", "2", "1", "+", "<<"}));
        EXPECT_EQ(calculator.toPostfix("1<=2&&3!=4"), (Tokens{"1", "2", "<=", "3", "4", "!=", "&&"}));
        EXPECT_EQ(calculator.toPostfix("42"), (Tokens{"42"}));
    }
}

TEST(ExpressionCalculatorTest, EvaluatePostfix)
{
    const ExpressionCalculator calculator{StackKind::LINKED};
    EXPECT_EQ(calculator.evaluatePostfix({"2", "3", "+", "4", "*"}), 20);
    EXPECT_EQ(calculator.evaluatePostfix({"10", "4", "-", "3", "-"}), 3);
    EXPECT_EQ(calculator.evaluatePostfix({"7"}), 7);
}

TEST(ExpressionCalculatorTest, Evaluate)
{
    for (const StackKind kind : ALL_KINDS) {
        const ExpressionCalculator calculator{kind};
        EXPECT_EQ(calculator.evaluate("2 + 3 * 4"), 14);
        EXPECT_EQ(calculator.evaluate("(2 + 3) * 4"), 20);
        EXPECT_EQ(calculator.evaluate("10 - 4 - 3"), 3);
        EXPECT_EQ(calculator.evaluate("7 / 2"), 3);
        EXPECT_EQ(calculator.evaluate("7 % 3"), 1);
        EXPECT_EQ(calculator.evaluate("1 << 2 + 1"), 8);
        EXPECT_EQ(calculator.evaluate("1 + 2 == 3 && 4 > 5"), 0);
        EXPECT_EQ(calculator.evaluate("1 + 2 == 3 || 4 > 5"), 1);
        EXPECT_EQ(calculator.evaluate("6 & 3 | 8 ^ 1"), 11);
        EXPECT_EQ(calculator.evaluate("((((5))))"), 5);
        EXPECT_EQ(calculator.evaluate("3000000000 * 3"), 9000000000LL); // long long, а не int
    }
}

TEST(ExpressionCalculatorTest, ErrorsInExpression)
{
    const ExpressionCalculator calculator{StackKind::ARRAY};
    EXPECT_THROW(static_cast<void>(calculator.toPostfix("(1 + 2")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(calculator.toPostfix("1 + 2)")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(calculator.toPostfix("1 +")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(calculator.toPostfix("* 2")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(calculator.toPostfix("2 $ 3")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(calculator.evaluate("5 / (2 - 2)")), std::domain_error);
    EXPECT_THROW(static_cast<void>(calculator.evaluate("5 % 0")), std::domain_error);
}
