#ifndef STACK_HPP
#define STACK_HPP

#include <cstddef>

/// Стек - абстрактный тип данных: элементы добавляются и извлекаются с одного конца, вершины.
/// Общий интерфейс реализаций стека (часть 1, пункт 3). Наследники: ArrayStack, LinkedStack
/// (вариант А), nested_node::LinkedStack (Б1), nested_node_unique::LinkedStack (Б2), StackAdapter (В).
///
/// Деструктор виртуальный: стек удаляют через указатель на базовый класс (std::unique_ptr<Stack<T>>
/// из StackFactory::makeStack), и вызваться должен деструктор реализации. Почему без virtual
/// это ошибка - вопрос 4 и опыт 6.
template <typename T>
class Stack
{
public:
    virtual ~Stack() = default;

    /// Вставляет value в вершину стека.
    virtual void push(const T& value) = 0;

    /// Извлекает элемент из вершины и возвращает его. Пустой стек - исключение std::out_of_range.
    virtual T pop() = 0;

    /// Элемент в вершине без извлечения. Пустой стек - исключение std::out_of_range.
    /// Ссылка указывает на элемент внутри стека: после pop() этого элемента она висячая.
    virtual T& top() = 0;
    [[nodiscard]] virtual const T& top() const = 0;

    [[nodiscard]] virtual std::size_t size() const = 0;
    [[nodiscard]] virtual bool empty() const = 0;
};

#endif // STACK_HPP
