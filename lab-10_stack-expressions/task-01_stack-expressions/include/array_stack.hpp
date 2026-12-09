#ifndef ARRAY_STACK_HPP
#define ARRAY_STACK_HPP

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
// TODO: напишите решение

#include "stack.hpp"

/// Стек на динамическом массиве (часть 1, пункты 2 и 3). Вершина - последний занятый элемент
/// массива; при нехватке места push перевыделяет массив с удвоенной вместимостью.
///
/// Шаблон класса целиком находится в заголовочном файле: ниже класса - определения его функций-членов.
template <typename T>
class ArrayStack : public Stack<T>
{
public:
    /// Пустой стек.
    ArrayStack() = default;

    /// Элементы списка по порядку, последний - на вершине: ArrayStack<int>{1, 2, 3}.top() - 3.
    ArrayStack(std::initializer_list<T> values);

    // Правило пяти: копия хранит элементы в том же порядке, что и оригинал;
    // после перемещения исходный стек пуст
    ArrayStack(const ArrayStack& other);
    ArrayStack(ArrayStack&& other) noexcept;
    ArrayStack& operator=(const ArrayStack& other);
    ArrayStack& operator=(ArrayStack&& other) noexcept;
    ~ArrayStack() override;

    void push(const T& value) override;
    /// Пустой стек - исключение std::out_of_range (и у обеих версий top).
    T pop() override;
    T& top() override;
    [[nodiscard]] const T& top() const override;
    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] bool empty() const override;

    /// Стеки равны, если равны размеры и элементы на соответствующих местах от вершины до дна.
    /// a != b компилятор C++20 переписывает в !(a == b): operator!= не объявляйте.
    friend bool operator==(const ArrayStack& lhs, const ArrayStack& rhs)
    {
        // TODO: напишите решение
        return false;
    }

private:
    // TODO: закрытые поля с инициализаторами - указатель на массив, размер, вместимость
};

template <typename T>
ArrayStack<T>::ArrayStack(std::initializer_list<T> values)
    // TODO: напишите решение
{
    // TODO: напишите решение
}

template <typename T>
ArrayStack<T>::ArrayStack(const ArrayStack& other)
    // TODO: напишите решение
{
    // TODO: напишите решение
}

template <typename T>
ArrayStack<T>::ArrayStack(ArrayStack&& other) noexcept
    // TODO: напишите решение
{
}

template <typename T>
ArrayStack<T>& ArrayStack<T>::operator=(const ArrayStack& other)
{
    // TODO: напишите решение
    return *this;
}

template <typename T>
ArrayStack<T>& ArrayStack<T>::operator=(ArrayStack&& other) noexcept
{
    // TODO: напишите решение
    return *this;
}

template <typename T>
ArrayStack<T>::~ArrayStack()
{
    // TODO: напишите решение
}

template <typename T>
void ArrayStack<T>::push(const T& value)
{
    // TODO: напишите решение
}

template <typename T>
T ArrayStack<T>::pop()
{
    // TODO: напишите решение
    return T{};
}

template <typename T>
T& ArrayStack<T>::top()
{
    // TODO: напишите решение
    throw std::logic_error{"top: not implemented"};
}

template <typename T>
const T& ArrayStack<T>::top() const
{
    // TODO: напишите решение
    throw std::logic_error{"top: not implemented"};
}

template <typename T>
std::size_t ArrayStack<T>::size() const
{
    // TODO: напишите решение
    return 0;
}

template <typename T>
bool ArrayStack<T>::empty() const
{
    // TODO: напишите решение
    return true;
}

#endif // ARRAY_STACK_HPP
