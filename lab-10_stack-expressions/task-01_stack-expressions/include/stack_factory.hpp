#ifndef STACK_FACTORY_HPP
#define STACK_FACTORY_HPP

#include <memory>
#include <stdexcept>

#include "array_stack.hpp"
#include "linked_stack.hpp"
#include "nested_node_stack.hpp"
#include "nested_node_unique_stack.hpp"
#include "stack.hpp"
#include "stack_adapter.hpp"

/// Реализации стека (часть 1, пункт 5): ARRAY - ArrayStack, LINKED - LinkedStack (вариант А),
/// NESTED_NODE - nested_node::LinkedStack (Б1), NESTED_NODE_UNIQUE - nested_node_unique::LinkedStack (Б2),
/// ADAPTER - StackAdapter (В).
enum class StackKind { ARRAY, LINKED, NESTED_NODE, NESTED_NODE_UNIQUE, ADAPTER };

/// Создаёт пустой стек выбранной реализации: StackFactory::makeStack<int>(StackKind::ARRAY).
/// Указатель владеет стеком, работа со стеком - через интерфейс Stack<T>.
/// Функция-член - шаблон, поэтому класс целиком в заголовочном файле.
class StackFactory
{
public:
    template <typename T>
    static std::unique_ptr<Stack<T>> makeStack(StackKind kind);
};

template <typename T>
std::unique_ptr<Stack<T>> StackFactory::makeStack(StackKind kind)
{
    switch (kind) {
    case StackKind::ARRAY:
        return std::make_unique<ArrayStack<T>>();
    case StackKind::LINKED:
        return std::make_unique<LinkedStack<T>>();
    case StackKind::NESTED_NODE:
        return std::make_unique<nested_node::LinkedStack<T>>();
    case StackKind::NESTED_NODE_UNIQUE:
        return std::make_unique<nested_node_unique::LinkedStack<T>>();
    case StackKind::ADAPTER:
        return std::make_unique<StackAdapter<T>>();
    }
    throw std::invalid_argument{"makeStack: unknown stack kind"};
}

#endif // STACK_FACTORY_HPP
