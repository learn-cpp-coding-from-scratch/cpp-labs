#include "program.hpp"

#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

#include <cpplabs/paths.hpp>

namespace {

/// Реализации стека в порядке пунктов подменю 1-5.
const StackKind STACK_KINDS[] = {StackKind::ARRAY, StackKind::LINKED, StackKind::NESTED_NODE,
                                 StackKind::NESTED_NODE_UNIQUE, StackKind::ADAPTER};

const char* stackKindName(StackKind kind)
{
    switch (kind) {
    case StackKind::ARRAY:
        return "ArrayStack";
    case StackKind::LINKED:
        return "LinkedStack";
    case StackKind::NESTED_NODE:
        return "nested_node::LinkedStack";
    case StackKind::NESTED_NODE_UNIQUE:
        return "nested_node_unique::LinkedStack";
    case StackKind::ADAPTER:
        return "StackAdapter";
    }
    return "unknown";
}

/// Строка после приглашения prompt; пустые строки пропускаются.
/// Строка не прочитана - исключение std::runtime_error("input error").
std::string readLine(std::istream& in, std::ostream& out, const std::string& prompt)
{
    out << prompt;
    std::string line;
    if (!std::getline(in >> std::ws, line)) {
        throw std::runtime_error{"input error"};
    }
    return line;
}

} // namespace

int Program::main()
{
    return run(std::cin, std::cout);
}

int Program::run(std::istream& in, std::ostream& out)
{
    enum MenuItem { EXIT, STACK, FORMULA, EXPRESSION };
    while (true) {
        out << "Stack: " << stackKindName(stackKind_) << '\n'
            << "Menu: 1 - stack, 2 - min/max formula, 3 - expression, 0 - exit\n"
            << "Choice: ";
        int choice = 0;
        if (!(in >> choice) || choice == EXIT) {
            return 0;
        }
        try {
            if (choice == STACK) {
                runStackMenu(in, out);
            } else if (choice == FORMULA) {
                evaluateFormula(in, out);
            } else if (choice == EXPRESSION) {
                runExpressionMenu(in, out);
            } else {
                out << "Unknown choice: " << choice << '\n';
            }
        } catch (const std::runtime_error& error) { // ошибка ввода: дальше читать нечего
            out << "Error: " << error.what() << '\n';
            return 1;
        } catch (const std::exception& error) {
            out << "Error: " << error.what() << '\n';
        }
    }
}

void Program::runStackMenu(std::istream& in, std::ostream& out)
{
    while (true) {
        out << "Implementation: 1 - ArrayStack, 2 - LinkedStack, 3 - nested_node::LinkedStack,\n"
            << "4 - nested_node_unique::LinkedStack, 5 - StackAdapter, 0 - back\n"
            << "Choice: ";
        int choice = 0;
        if (!(in >> choice) || choice == 0) {
            return;
        }
        const auto index = static_cast<std::size_t>(choice - 1);
        if (choice >= 1 && index < std::size(STACK_KINDS)) {
            stackKind_ = STACK_KINDS[index];
            // Стек живёт, пока открыто подменю операций; работа с ним - через ссылку на Stack<int>
            const auto stack = StackFactory::makeStack<int>(stackKind_);
            runStackOperations(*stack, in, out);
            return;
        }
        out << "Unknown choice: " << choice << '\n';
    }
}

void Program::runStackOperations(Stack<int>& stack, std::istream& in, std::ostream& out)
{
    enum Operation { BACK, PUSH, POP, TOP, SIZE, EMPTY, POP_ALL };
    while (true) {
        out << "Operations: 1 - push, 2 - pop, 3 - top, 4 - size, 5 - empty, 6 - pop all, 0 - back\n"
            << "Choice: ";
        int choice = 0;
        if (!(in >> choice) || choice == BACK) {
            return;
        }
        try {
            if (choice == PUSH) {
                out << "Enter value: ";
                int value = 0;
                if (!(in >> value)) {
                    throw std::runtime_error{"input error"};
                }
                stack.push(value);
            } else if (choice == POP) {
                const int value = stack.pop(); // сначала операция: если она бросит исключение, "pop: " не выводится
                out << "pop: " << value << '\n';
            } else if (choice == TOP) {
                const int value = stack.top();
                out << "top: " << value << '\n';
            } else if (choice == SIZE) {
                out << "size: " << stack.size() << '\n';
            } else if (choice == EMPTY) {
                out << std::boolalpha << "empty: " << stack.empty() << '\n';
            } else if (choice == POP_ALL) {
                out << "pop all:";
                while (!stack.empty()) {
                    out << ' ' << stack.pop();
                }
                out << '\n';
            } else {
                out << "Unknown choice: " << choice << '\n';
            }
        } catch (const std::logic_error& error) { // pop и top у пустого стека - std::out_of_range
            out << "Error: " << error.what() << '\n';
        }
    }
}

void Program::evaluateFormula(std::istream& in, std::ostream& out) const
{
    const std::string formula = readLine(in, out, "Enter formula: ");
    const ExpressionCalculator calculator{stackKind_};
    const int result = calculator.evaluateMinMax(formula);
    out << "Result: " << result << '\n';
}

void Program::runExpressionMenu(std::istream& in, std::ostream& out) const
{
    enum Source { BACK, CONSOLE, TEXT_FILE };
    const ExpressionCalculator calculator{stackKind_};
    while (true) {
        out << "Expression source: 1 - console, 2 - file, 0 - back\n"
            << "Choice: ";
        int choice = 0;
        if (!(in >> choice) || choice == BACK) {
            return;
        }
        if (choice == CONSOLE) {
            printExpression(calculator, readLine(in, out, "Enter expression: "), out);
        } else if (choice == TEXT_FILE) {
            const std::string name = readLine(in, out, "Enter file name: ");
            // Абсолютное имя оператор / оставляет как есть, относительное - ищется в папке data
            std::ifstream file{cpplabs::dataDirectory() / name};
            if (!file) {
                out << "Error: cannot open " << name << '\n';
                continue;
            }
            std::string line;
            while (std::getline(file, line)) {
                if (!line.empty() && line.back() == '\r') { // файл с концами строк Windows
                    line.pop_back();
                }
                if (line.find_first_not_of(" \t") != std::string::npos) {
                    printExpression(calculator, line, out);
                }
            }
        } else {
            out << "Unknown choice: " << choice << '\n';
        }
    }
}

void Program::printExpression(const ExpressionCalculator& calculator, const std::string& expression,
                              std::ostream& out)
{
    out << "Expression: " << expression << '\n';
    try {
        const std::vector<std::string> postfix = calculator.toPostfix(expression);
        out << "Postfix:";
        for (const std::string& token : postfix) {
            out << ' ' << token;
        }
        out << '\n';
        const long long value = calculator.evaluatePostfix(postfix);
        out << "Value: " << value << '\n';
    } catch (const std::exception& error) {
        out << "Error: " << error.what() << '\n';
    }
}
