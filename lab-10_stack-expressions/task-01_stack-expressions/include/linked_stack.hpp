#ifndef LINKED_STACK_HPP
#define LINKED_STACK_HPP

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
// TODO: напишите решение

#include "stack.hpp"

// TODO: шаблон структуры SinglyLinkedNode<T> - узел стека (часть 1, пункт 1)

/// Стек на последовательности связанных узлов SinglyLinkedNode<T> (часть 1, пункты 1-3, вариант А).
/// Вершина стека - первый узел списка.
///
/// Шаблон класса целиком находится в заголовочном файле: ниже класса - определения его функций-членов.
template <typename T>
class LinkedStack : public Stack<T>
{
public:
    /// Пустой стек.
    LinkedStack() = default;

    /// Элементы списка по порядку, последний - на вершине: LinkedStack<int>{1, 2, 3}.top() - 3.
    LinkedStack(std::initializer_list<T> values);

    // Правило пяти: копия хранит элементы в том же порядке, что и оригинал;
    // после перемещения исходный стек пуст
    LinkedStack(const LinkedStack& other);
    LinkedStack(LinkedStack&& other) noexcept;
    LinkedStack& operator=(const LinkedStack& other);
    LinkedStack& operator=(LinkedStack&& other) noexcept;
    ~LinkedStack() override;

    void push(const T& value) override;
    /// Пустой стек - исключение std::out_of_range (и у обеих версий top).
    T pop() override;
    T& top() override;
    [[nodiscard]] const T& top() const override;
    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] bool empty() const override;

    /// Стеки равны, если равны размеры и элементы на соответствующих местах от вершины до дна.
    /// a != b компилятор C++20 переписывает в !(a == b): operator!= не объявляйте.
    /// Дружба не передаётся: друг LinkedStack - не друг узла, и закрытая связь узла ему может быть
    /// недоступна (компиляторы здесь расходятся). Обход узлов вынесите в закрытую функцию-член.
    friend bool operator==(const LinkedStack& lhs, const LinkedStack& rhs)
    {
        // TODO: напишите решение
        return false;
    }

private:
    // TODO: закрытые поля с инициализаторами - указатель на узел в вершине, размер
};

template <typename T>
LinkedStack<T>::LinkedStack(std::initializer_list<T> values)
    // TODO: напишите решение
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

#endif // LINKED_STACK_HPP
