// Опыт 2 «Доступ снаружи» (часть 1, пункт 4).
//
// Этот файл НЕ входит в обычную сборку: его компилирует отдельная цель CMake
// <префикс задачи>-access-experiment (CMakeLists.txt задачи). Запуск из корня репозитория:
//
//     cmake --build --preset debug --target <префикс задачи>-access-experiment
//
// <префикс задачи> - как в именах программы и тестов задачи, например lab-10-task-01.
// Компилятор выведет все ошибки файла за один запуск. Перенесите в README.md таблицу:
// строка кода, вариант, компилируется или нет, сообщение компилятора.
//
// Попытки записаны в комментариях, поэтому заготовка компилируется без ошибок.
// Раскомментируйте строки и соберите цель - каждая строка даст свой результат.
//
// Функции из этого файла никто не вызывает: опыт идёт только на этапе компиляции,
// поэтому обращение через нулевой указатель здесь не выполняется.
//
// Имена заголовков - как в вашем include/.

#include "array_stack.hpp"
#include "linked_stack.hpp"              // вариант А
#include "nested_node_stack.hpp"         // вариант Б1
#include "nested_node_unique_stack.hpp"  // вариант Б2
#include "stack_adapter.hpp"             // вариант В

void variantA()
{
    // SinglyLinkedNode<int>* node = nullptr;  // а) назвать тип узла
    // SinglyLinkedNode<int> created{5};       // б) создать узел
    // node->next_ = node;                     // в) изменить связь
}

void variantB1()
{
    // nested_node::LinkedStack<int>::Node* node = nullptr;      // а)
    // nested_node::LinkedStack<int>::Node created{5, nullptr};  // б)
}

void variantB2()
{
    // nested_node_unique::LinkedStack<int>::Node* node = nullptr;  // а)
}

void variantC()
{
    // StackAdapter<int> stack;
    // stack.items_.push_front(0);  // положить элемент под дно стека
}

// Вариант А, обход дружбы: друг узла объявлен как friend class LinkedStack<T>.
// Объявите явную специализацию LinkedStack для своего типа и проверьте,
// может ли она создать узлы и изменить next_. Затем попробуйте то же для варианта Б.

// Intruder («нарушитель») - тип чужого кода, который хочет добраться до закрытых членов узла.
// Сам по себе он ничего не делает: нужен только как аргумент шаблона. Специализация
// LinkedStack<Intruder> по правилу friend class LinkedStack<T> становится другом узла
// SinglyLinkedNode<Intruder>, хотя её написал не автор стека.
// Тип свой, новый: LinkedStack<Intruder> больше нигде не используется, поэтому специализация
// не конфликтует с LinkedStack<int> программы и тестов
struct Intruder
{
    int x;
};

// template <>
// class LinkedStack<Intruder>
// {
//     // TODO: функция-член, которая создаёт два узла SinglyLinkedNode<Intruder> и связывает их через next_
// };
