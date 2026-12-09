#include <sstream>
#include <string>

#include <gtest/gtest.h>

#include "program.hpp"

namespace {

struct RunResult
{
    int code;
    std::string output;
};

RunResult runProgram(const std::string& input)
{
    std::istringstream in{input};
    std::ostringstream out;
    Program program;
    const int code = program.run(in, out);
    return {code, out.str()};
}

bool contains(const std::string& text, const std::string& part)
{
    return text.find(part) != std::string::npos;
}

} // namespace

TEST(ProgramTest, StackOperations)
{
    // 1 - стек, 1 - ArrayStack; push 5, push 7, top, size, pop, empty, pop all, назад; выход
    const RunResult result = runProgram("1\n1\n1\n5\n1\n7\n3\n4\n2\n5\n6\n0\n0\n");
    EXPECT_EQ(result.code, 0);
    EXPECT_TRUE(contains(result.output, "top: 7\n"));
    EXPECT_TRUE(contains(result.output, "size: 2\n"));
    EXPECT_TRUE(contains(result.output, "pop: 7\n"));
    EXPECT_TRUE(contains(result.output, "empty: false\n"));
    EXPECT_TRUE(contains(result.output, "pop all: 5\n"));
}

TEST(ProgramTest, SelectedImplementationIsRemembered)
{
    EXPECT_TRUE(contains(runProgram("0\n").output, "Stack: LinkedStack\n"));
    const RunResult result = runProgram("1\n5\n0\n0\n");
    EXPECT_TRUE(contains(result.output, "Stack: StackAdapter\n"));
}

TEST(ProgramTest, PopFromEmptyStackThenMenuAgain)
{
    const RunResult result = runProgram("1\n2\n2\n4\n0\n0\n");
    EXPECT_EQ(result.code, 0);
    EXPECT_TRUE(contains(result.output, "Error: "));
    EXPECT_TRUE(contains(result.output, "size: 0\n"));
}

TEST(ProgramTest, MinMaxFormula)
{
    const RunResult result = runProgram("2\nmax(4, min(3, 5))\n0\n");
    EXPECT_TRUE(contains(result.output, "Result: 4\n"));
}

TEST(ProgramTest, ExpressionFromConsole)
{
    const RunResult result = runProgram("3\n1\n(2 + 3) * 4\n1\n5 / (2 - 2)\n0\n0\n");
    EXPECT_EQ(result.code, 0);
    EXPECT_TRUE(contains(result.output, "Expression: (2 + 3) * 4\nPostfix: 2 3 + 4 *\nValue: 20\n"));
    EXPECT_TRUE(contains(result.output, "Expression: 5 / (2 - 2)\nPostfix: 5 2 2 - /\nError: "));
}

TEST(ProgramTest, ExpressionsFromFile)
{
    const std::string fileName = std::string{TASK_DATA_DIRECTORY} + "/expressions.txt";
    const RunResult result = runProgram("3\n2\n" + fileName + "\n0\n0\n");
    EXPECT_TRUE(contains(result.output, "Expression: 2 + 3 * 4\nPostfix: 2 3 4 * +\nValue: 14\n"));
    EXPECT_TRUE(contains(result.output, "Expression: (1 + 2\nError: "));
}

TEST(ProgramTest, FileNotFoundThenMenuAgain)
{
    const RunResult result = runProgram("3\n2\nno_such_file.txt\n0\n0\n");
    EXPECT_EQ(result.code, 0);
    EXPECT_TRUE(contains(result.output, "Error: cannot open no_such_file.txt\n"));
    EXPECT_TRUE(contains(result.output, "Expression source: "));
}

TEST(ProgramTest, UnknownChoice)
{
    EXPECT_TRUE(contains(runProgram("9\n0\n").output, "Unknown choice: 9\n"));
}

TEST(ProgramTest, InputErrorInsideItem)
{
    const RunResult result = runProgram("1\n2\n1\nabc\n");
    EXPECT_EQ(result.code, 1);
    EXPECT_TRUE(contains(result.output, "Error: input error\n"));
}

TEST(ProgramTest, EndOfInputInMenu)
{
    EXPECT_EQ(runProgram("").code, 0);
    EXPECT_EQ(runProgram("1\n2\n").code, 0);
}
