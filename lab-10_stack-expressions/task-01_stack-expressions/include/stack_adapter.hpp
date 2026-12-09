#ifndef STACK_ADAPTER_HPP
#define STACK_ADAPTER_HPP

#include <cstddef>
#include <deque>
#include <initializer_list>
#include <stdexcept>
// TODO: напишите решение

#include "stack.hpp"

/// Адаптер (часть 1, пункт 4, вариант В): хранит контейнер-основу в закрытом поле items_ и открывает
/// только операции стека: push - push_back, top - back, pop - back и pop_back. Узлов нет:
/// копирование, перемещение и уничтожение выполняет контейнер (правило нуля).
/// Container - контейнер с функциями back, push_back и pop_back, как у std::stack.
template <typename T, typename Container = std::deque<T>>
class StackAdapter : public Stack<T>
{
public:
    StackAdapter() = default;
    StackAdapter(std::initializer_list<T> values);

    void push(const T& value) override;
    T pop() override;
    T& top() override;
    [[nodiscard]] const T& top() const override;
    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] bool empty() const override;

    friend bool operator==(const StackAdapter& lhs, const StackAdapter& rhs)
    {
        // TODO: напишите решение
        return false;
    }

private:
    // TODO: закрытое поле items_ - контейнер-основа
};

template <typename T, typename Container>
StackAdapter<T, Container>::StackAdapter(std::initializer_list<T> values)
    // TODO: напишите решение
{
}

template <typename T, typename Container>
void StackAdapter<T, Container>::push(const T& value)
{
    // TODO: напишите решение
}

template <typename T, typename Container>
T StackAdapter<T, Container>::pop()
{
    // TODO: напишите решение
    return T{};
}

template <typename T, typename Container>
T& StackAdapter<T, Container>::top()
{
    // TODO: напишите решение
    throw std::logic_error{"top: not implemented"};
}

template <typename T, typename Container>
const T& StackAdapter<T, Container>::top() const
{
    // TODO: напишите решение
    throw std::logic_error{"top: not implemented"};
}

template <typename T, typename Container>
std::size_t StackAdapter<T, Container>::size() const
{
    // TODO: напишите решение
    return 0;
}

template <typename T, typename Container>
bool StackAdapter<T, Container>::empty() const
{
    // TODO: напишите решение
    return true;
}

#endif // STACK_ADAPTER_HPP
