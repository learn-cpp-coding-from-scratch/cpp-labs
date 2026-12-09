#ifndef PROGRAM_HPP
#define PROGRAM_HPP

#include <istream>
#include <ostream>
#include <string>

#include "expression_calculator.hpp"
#include "stack.hpp"
#include "stack_factory.hpp"

/// Работа со стеками и вычисление выражений (часть 4): меню, ввод и вывод.
/// Класс написан полностью. Стеки и ExpressionCalculator он использует только через их открытые
/// интерфейсы, поэтому заработает, когда будут готовы части 1-3. Тексты меню и приглашений ниже
/// проверяют открытые тесты.
class Program
{
public:
    /// run(std::cin, std::cout).
    int main();

    /// Главное меню - до выхода или до конца ввода:
    ///   Stack: LinkedStack
    ///   Menu: 1 - stack, 2 - min/max formula, 3 - expression, 0 - exit
    ///   Choice:
    /// Первая строка - текущая реализация стека stackKind_.
    /// Во всех меню: число не из меню - строка "Unknown choice: <число>", затем снова то же меню;
    /// ввод не удался (не число или конец ввода) - работа заканчивается.
    /// Исключение при выполнении пункта - строка "Error: <сообщение исключения>", работа продолжается.
    /// Ошибка ввода внутри пункта - строка "Error: input error", работа заканчивается.
    /// Возвращает 0 (выход или конец ввода в меню), при ошибке ввода внутри пункта - 1.
    int run(std::istream& in, std::ostream& out);

private:
    /// Пункт 1. Подменю реализации:
    ///   Implementation: 1 - ArrayStack, 2 - LinkedStack, 3 - nested_node::LinkedStack,
    ///   4 - nested_node_unique::LinkedStack, 5 - StackAdapter, 0 - back
    ///   Choice:
    /// Выбор запоминается в stackKind_; создаётся пустой стек этой реализации, и runStackOperations
    /// работает с ним до возврата в главное меню, после чего стек уничтожается.
    /// 0 - в главное меню без изменений.
    void runStackMenu(std::istream& in, std::ostream& out);

    /// Подменю операций над стеком - через ссылку на базовый класс, реализация неизвестна:
    ///   Operations: 1 - push, 2 - pop, 3 - top, 4 - size, 5 - empty, 6 - pop all, 0 - back
    ///   Choice:
    /// push - приглашение "Enter value: " и число; вывод остальных операций:
    ///   pop: 7
    ///   top: 7
    ///   size: 2
    ///   empty: false
    ///   pop all: 7 5
    /// pop и top у пустого стека - строка "Error: <сообщение исключения>", затем снова подменю.
    /// Не число после "Enter value: " - исключение std::runtime_error("input error").
    void runStackOperations(Stack<int>& stack, std::istream& in, std::ostream& out);

    /// Пункт 2: приглашение "Enter formula: ", строка с формулой, вывод "Result: 4".
    void evaluateFormula(std::istream& in, std::ostream& out) const;

    /// Пункт 3. Подменю источника выражений:
    ///   Expression source: 1 - console, 2 - file, 0 - back
    ///   Choice:
    /// 1 - приглашение "Enter expression: " и строка с выражением;
    /// 2 - приглашение "Enter file name: " и имя файла; относительное имя ищется в папке data рядом
    ///     с программой (туда сборка копирует data/ задачи), каждая непустая строка файла - выражение.
    /// Каждое выражение выводит printExpression. Файл не открылся - "Error: cannot open <имя>",
    /// затем снова подменю. Строка не прочитана - исключение std::runtime_error("input error").
    void runExpressionMenu(std::istream& in, std::ostream& out) const;

    /// Выражение, его постфиксная запись (лексемы через пробел) и значение:
    ///   Expression: (2 + 3) * 4
    ///   Postfix: 2 3 + 4 *
    ///   Value: 20
    /// Ошибка в выражении - строка "Error: <сообщение исключения>" вместо строки, которую не удалось
    /// получить: при делении на 0 постфиксная запись выводится, значение - нет.
    static void printExpression(const ExpressionCalculator& calculator, const std::string& expression,
                                std::ostream& out);

    StackKind stackKind_ = StackKind::LINKED;
};

#endif // PROGRAM_HPP
