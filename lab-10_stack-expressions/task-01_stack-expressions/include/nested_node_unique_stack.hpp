#ifndef NESTED_NODE_UNIQUE_STACK_HPP
#define NESTED_NODE_UNIQUE_STACK_HPP

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <stdexcept>
// TODO: напишите решение

#include "stack.hpp"

namespace nested_node_unique {

/// Стек на списке с закрытой вложенной структурой узла и умными указателями
/// (часть 1, пункт 4, вариант Б2): каждым узлом владеет предыдущий узел, первым - стек; delete в коде нет.
/// Открытый интерфейс - как у ::LinkedStack<T> (вариант А).
template <typename T>
class LinkedStack : public Stack<T>
{
public:
    LinkedStack() = default;
    LinkedStack(std::initializer_list<T> values);

    LinkedStack(const LinkedStack& other);
    LinkedStack(LinkedStack&& other) noexcept;
    LinkedStack& operator=(const LinkedStack& other);
    LinkedStack& operator=(LinkedStack&& other) noexcept;
    ~LinkedStack() override;

    void push(const T& value) override;
    T pop() override;
    T& top() override;
    [[nodiscard]] const T& top() const override;
    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] bool empty() const override;

    friend bool operator==(const LinkedStack& lhs, const LinkedStack& rhs)
    {
        // TODO: напишите решение
        return false;
    }

private:
    // TODO: закрытая структура Node и поля с инициализаторами (вариант Б2)
};

template <typename T>
LinkedStack<T>::LinkedStack(std::initializer_list<T> values)
{
    // TODO: напишите решение
}

template <typename T>
LinkedStack<T>::LinkedStack(const LinkedStack& other)
    // TODO: напишите решение
{
    // TODO: напишите решение
}

template <typename T>
LinkedStack<T>::LinkedStack(LinkedStack&& other) noexcept
    // TODO: напишите решение
{
}

template <typename T>
LinkedStack<T>& LinkedStack<T>::operator=(const LinkedStack& other)
{
    // TODO: напишите решение
    return *this;
}

template <typename T>
LinkedStack<T>& LinkedStack<T>::operator=(LinkedStack&& other) noexcept
{
    // TODO: напишите решение
    return *this;
}

template <typename T>
LinkedStack<T>::~LinkedStack()
{
    // TODO: напишите решение
}

template <typename T>
void LinkedStack<T>::push(const T& value)
{
    // TODO: напишите решение
}

template <typename T>
T LinkedStack<T>::pop()
{
    // TODO: напишите решение
    return T{};
}

template <typename T>
T& LinkedStack<T>::top()
{
    // TODO: напишите решение
    throw std::logic_error{"top: not implemented"};
}

template <typename T>
const T& LinkedStack<T>::top() const
{
    // TODO: напишите решение
    throw std::logic_error{"top: not implemented"};
}

template <typename T>
std::size_t LinkedStack<T>::size() const
{
    // TODO: напишите решение
    return 0;
}

template <typename T>
bool LinkedStack<T>::empty() const
{
    // TODO: напишите решение
    return true;
}

// TODO: определения своих закрытых функций-членов, если они нужны

} // namespace nested_node_unique

#endif // NESTED_NODE_UNIQUE_STACK_HPP
