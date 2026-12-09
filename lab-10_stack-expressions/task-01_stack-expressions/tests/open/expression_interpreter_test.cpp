// Открытые тесты части 6* (по желанию). Собираются, только когда в задаче есть
// src/expression_interpreter.cpp (CMakeLists.txt задачи); до этого редактор может подсвечивать
// этот файл как ошибочный - заголовка expression_interpreter.hpp ещё нет. На сборку это не влияет.
#include <stdexcept>
#include <string>
#include <utility>

#include <gtest/gtest.h>

#include "expression_calculator.hpp"
#include "expression_interpreter.hpp"
#include "stack_factory.hpp"

namespace {

const StackKind ALL_KINDS[] = {StackKind::ARRAY, StackKind::LINKED, StackKind::NESTED_NODE,
                               StackKind::NESTED_NODE_UNIQUE, StackKind::ADAPTER};

} // namespace

TEST(ExpressionInterpreterTest, SameResultsAsCalculator)
{
    for (const StackKind kind : ALL_KINDS) {
        const ExpressionInterpreter interpreter{kind};
        const ExpressionCalculator calculator{kind};
        for (const std::string expression :
             {"2 + 3 * 4", "(2 + 3) * 4", "10 - 4 - 3", "1 << 2 + 1", "1 + 2 == 3 && 4 > 5", "6 & 3 | 8 ^ 1"}) {
            EXPECT_EQ(interpreter.evaluate(expression), calculator.evaluate(expression)) << expression;
        }
    }
}

TEST(ExpressionInterpreterTest, Postfix)
{
    const ExpressionInterpreter interpreter{StackKind::LINKED};
    const Expression expression = interpreter.toPostfix("(2 + 3) * 4");
    EXPECT_EQ(expression.source(), "(2 + 3) * 4");
    EXPECT_EQ(expression.postfix(), "2 3 + 4 *");
    EXPECT_EQ(interpreter.evaluatePostfix(expression), 20);
    EXPECT_EQ(interpreter.toPostfix("-(2 - 5)").postfix(), "2 5 - neg");
}

TEST(ExpressionInterpreterTest, UnaryOperations)
{
    for (const StackKind kind : ALL_KINDS) {
        const ExpressionInterpreter interpreter{kind};
        EXPECT_EQ(interpreter.evaluate("-2 * 3"), -6);
        EXPECT_EQ(interpreter.evaluate("!(1 < 2)"), 0);
        EXPECT_EQ(interpreter.evaluate("-(2 - 5)"), 3);
        EXPECT_EQ(interpreter.evaluate("~0"), -1);
        EXPECT_EQ(interpreter.evaluate("2 - -1"), 3);
    }
}

TEST(ExpressionInterpreterTest, MovedExpressionStaysValid)
{
    const ExpressionInterpreter interpreter{StackKind::ARRAY};
    Expression original = interpreter.toPostfix("(2 + 3) * 4");
    const Expression moved = std::move(original);
    EXPECT_EQ(moved.postfix(), "2 3 + 4 *");
    EXPECT_EQ(interpreter.evaluatePostfix(moved), 20);
}

TEST(ExpressionInterpreterTest, Errors)
{
    const ExpressionInterpreter interpreter{StackKind::ADAPTER};
    EXPECT_THROW(static_cast<void>(interpreter.toPostfix("(1 + 2")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(interpreter.toPostfix("1 + 2)")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(interpreter.toPostfix("1 +")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(interpreter.toPostfix("2 $ 3")), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(interpreter.evaluate("5 / (2 - 2)")), std::domain_error);
}
