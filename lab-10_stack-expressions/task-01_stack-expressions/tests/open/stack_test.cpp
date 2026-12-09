#include <memory>
#include <stdexcept>
#include <utility>

#include <gtest/gtest.h>

#include "array_stack.hpp"
#include "linked_stack.hpp"
#include "nested_node_stack.hpp"
#include "nested_node_unique_stack.hpp"
#include "stack.hpp"
#include "stack_adapter.hpp"
#include "stack_factory.hpp"

// Проверки одинаковы для всех пяти реализаций: каждая - шаблон функции, параметр - тип стека.
// Тесты ниже вызывают их для ArrayStack, LinkedStack (А), nested_node (Б1), nested_node_unique (Б2)
// и StackAdapter (В)

namespace {

template <typename IntStack>
void checkEmptyStack()
{
    IntStack stack;
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.size(), 0U);
    EXPECT_THROW(stack.pop(), std::out_of_range);
    EXPECT_THROW(stack.top(), std::out_of_range);
    const IntStack& constStack = stack;
    EXPECT_THROW(static_cast<void>(constStack.top()), std::out_of_range);
}

template <typename IntStack>
void checkPushPopTop()
{
    IntStack stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.size(), 3U);
    EXPECT_EQ(stack.top(), 3);
    EXPECT_EQ(stack.pop(), 3);
    EXPECT_EQ(stack.pop(), 2);
    EXPECT_EQ(stack.size(), 1U);
    EXPECT_EQ(stack.pop(), 1);
    EXPECT_TRUE(stack.empty());
}

template <typename IntStack>
void checkInitializerList()
{
    IntStack stack{1, 2, 3};
    EXPECT_EQ(stack.size(), 3U);
    EXPECT_EQ(stack.pop(), 3); // последний элемент списка - на вершине
    EXPECT_EQ(stack.pop(), 2);
    EXPECT_EQ(stack.pop(), 1);
}

template <typename IntStack>
void checkTopReturnsReference()
{
    IntStack stack{1, 2};
    stack.top() = 20;
    const IntStack& constStack = stack;
    EXPECT_EQ(constStack.top(), 20);
    EXPECT_EQ(stack.pop(), 20);
    EXPECT_EQ(stack.top(), 1);
}

template <typename IntStack>
void checkEquality()
{
    EXPECT_TRUE(IntStack({1, 2, 3}) == IntStack({1, 2, 3}));
    EXPECT_TRUE(IntStack() == IntStack());
    EXPECT_FALSE(IntStack({1, 2, 3}) == IntStack({1, 2}));
    EXPECT_FALSE(IntStack({1, 2, 3}) == IntStack({1, 2, 4}));
    EXPECT_TRUE(IntStack({1, 2}) != IntStack({2, 1})); // != переписывается в !(==)
}

template <typename IntStack>
void checkCopy()
{
    IntStack original{1, 2, 3};
    IntStack copy{original};
    EXPECT_TRUE(copy == original);
    copy.push(4);
    EXPECT_EQ(original.size(), 3U); // копия независима от оригинала
    EXPECT_EQ(copy.pop(), 4);
    EXPECT_EQ(copy.pop(), 3); // порядок элементов в копии - как в оригинале
    EXPECT_EQ(copy.pop(), 2);

    IntStack assigned{7};
    assigned = original;
    EXPECT_TRUE(assigned == original);
    assigned.pop();
    EXPECT_EQ(original.top(), 3);

    IntStack& alias = assigned; // самоприсваивание через ссылку: компилятор не предупреждает
    assigned = alias;
    EXPECT_EQ(assigned.size(), 2U);
    EXPECT_EQ(assigned.top(), 2);
}

template <typename IntStack>
void checkMove()
{
    IntStack original{1, 2, 3};
    IntStack moved{std::move(original)};
    EXPECT_TRUE(moved == IntStack({1, 2, 3}));
    EXPECT_TRUE(original.empty()); // после перемещения исходный стек пуст

    IntStack assigned{7, 8};
    assigned = std::move(moved);
    EXPECT_TRUE(assigned == IntStack({1, 2, 3}));
    EXPECT_TRUE(moved.empty());
    moved.push(5); // перемещённым стеком можно пользоваться дальше
    EXPECT_EQ(moved.top(), 5);
}

template <typename IntStack>
void checkManyElements()
{
    const int count = 1000;
    IntStack stack;
    for (int i = 0; i < count; ++i) {
        stack.push(i);
    }
    EXPECT_EQ(stack.size(), static_cast<std::size_t>(count));
    for (int i = count - 1; i >= 0; --i) {
        ASSERT_EQ(stack.pop(), i);
    }
    EXPECT_TRUE(stack.empty());
}

template <typename IntStack>
void checkAll()
{
    checkEmptyStack<IntStack>();
    checkPushPopTop<IntStack>();
    checkInitializerList<IntStack>();
    checkTopReturnsReference<IntStack>();
    checkEquality<IntStack>();
    checkCopy<IntStack>();
    checkMove<IntStack>();
    checkManyElements<IntStack>();
}

} // namespace

TEST(ArrayStackTest, AllChecks)
{
    checkAll<ArrayStack<int>>();
}

TEST(LinkedStackTest, AllChecks)
{
    checkAll<LinkedStack<int>>();
}

TEST(NestedNodeStackTest, AllChecks)
{
    checkAll<nested_node::LinkedStack<int>>();
}

TEST(NestedNodeUniqueStackTest, AllChecks)
{
    checkAll<nested_node_unique::LinkedStack<int>>();
}

TEST(StackAdapterTest, AllChecks)
{
    checkAll<StackAdapter<int>>();
}

// Полиморфизм: стек создаёт фабрика, работа с ним - через указатель и ссылку на Stack<int>
TEST(StackFactoryTest, CreatesEmptyStackOfEveryKind)
{
    for (const StackKind kind : {StackKind::ARRAY, StackKind::LINKED, StackKind::NESTED_NODE,
                                 StackKind::NESTED_NODE_UNIQUE, StackKind::ADAPTER}) {
        const std::unique_ptr<Stack<int>> stack = StackFactory::makeStack<int>(kind);
        ASSERT_NE(stack, nullptr);
        Stack<int>& reference = *stack;
        EXPECT_TRUE(reference.empty());
        reference.push(1);
        reference.push(2);
        EXPECT_EQ(reference.size(), 2U);
        EXPECT_EQ(reference.top(), 2);
        EXPECT_EQ(reference.pop(), 2);
        EXPECT_THROW(
            {
                reference.pop();
                reference.pop();
            },
            std::out_of_range);
    }
}

TEST(StackFactoryTest, KindSelectsImplementation)
{
    EXPECT_NE(dynamic_cast<ArrayStack<int>*>(StackFactory::makeStack<int>(StackKind::ARRAY).get()), nullptr);
    EXPECT_NE(dynamic_cast<LinkedStack<int>*>(StackFactory::makeStack<int>(StackKind::LINKED).get()), nullptr);
    EXPECT_NE(dynamic_cast<nested_node::LinkedStack<int>*>(
                  StackFactory::makeStack<int>(StackKind::NESTED_NODE).get()),
              nullptr);
    EXPECT_NE(dynamic_cast<nested_node_unique::LinkedStack<int>*>(
                  StackFactory::makeStack<int>(StackKind::NESTED_NODE_UNIQUE).get()),
              nullptr);
    EXPECT_NE(dynamic_cast<StackAdapter<int>*>(StackFactory::makeStack<int>(StackKind::ADAPTER).get()), nullptr);
}
