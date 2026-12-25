#include "gtest/gtest.h"
#include "stack.h"

// Конструкторы
TEST(Stack, can_create_default_empty_stack) {
	Stack<int> s;
	EXPECT_EQ(0, s.size());
	EXPECT_TRUE(s.empty());
}

// Копирование
TEST(Stack, can_create_copied_stack) {
	Stack<int> s1;
	s1.push(1);
	s1.push(2);
	Stack<int> s2(s1);
	EXPECT_EQ(2, s2.size());
	EXPECT_EQ(2, s2.top());
}
TEST(Stack, copied_stack_has_own_memory) {
	Stack<int> s1;
	s1.push(1);
	Stack<int> s2(s1);
	s1.push(2);
	s2.push(3);
	EXPECT_EQ(2, s1.top());
	EXPECT_EQ(3, s2.top());
}

// Присваивание
TEST(Stack, can_assign_stack_to_itself) {
	Stack<int> s;
	s.push(1);
	ASSERT_NO_THROW(s = s);
	EXPECT_EQ(1, s.size());
}
TEST(Stack, can_assign_stacks) {
	Stack<int> s1;
	s1.push(7);
	Stack<int> s2;
	s2 = s1;
	EXPECT_EQ(1, s2.size());
	EXPECT_EQ(7, s2.top());
}

// Перемещение
TEST(Stack, can_move_stack_using_move_constructor) {
	Stack<int> s1;
	s1.push(5);
	Stack<int> s2(std::move(s1));
	EXPECT_EQ(1, s2.size());
	EXPECT_EQ(5, s2.top());
	EXPECT_EQ(0, s1.size());
}
TEST(Stack, can_move_stack_using_move_assignment) {
	Stack<int> s1;
	s1.push(5);
	Stack<int> s2;
	s2 = std::move(s1);
	EXPECT_EQ(1, s2.size());
	EXPECT_EQ(0, s1.size());
}

// LIFO порядок
TEST(Stack, lifo_order) {
	Stack<int> s;
	s.push(1);
	s.push(2);
	s.push(3);
	s.pop();
	EXPECT_EQ(2, s.top());
	s.pop();
	EXPECT_EQ(1, s.top());
}

// Push
TEST(Stack, push_increases_size) {
	Stack<int> s;
	s.push(1);
	EXPECT_EQ(1, s.size());
}
TEST(Stack, push_stores_elements) {
	Stack<int> s;
	s.push(10);
	s.push(20);
	EXPECT_EQ(20, s.top());
}

// Top
TEST(Stack, top_returns_last_pushed_element) {
	Stack<int> s;
	s.push(1);
	s.push(2);
	s.push(3);
	EXPECT_EQ(3, s.top());
	EXPECT_EQ(3, s.size());
}
TEST(Stack, top_throws_on_empty_stack) {
	Stack<int> s;
	ASSERT_THROW(s.top(), std::out_of_range);
}

// Pop
TEST(Stack, pop_decreases_size) {
	Stack<int> s;
	s.push(1);
	s.push(2);
	s.pop();
	EXPECT_EQ(1, s.size());
	EXPECT_EQ(1, s.top());
}
TEST(Stack, pop_throws_on_empty_stack) {
	Stack<int> s;
	ASSERT_THROW(s.pop(), std::out_of_range);
}

// Clear
TEST(Stack, clear_empties_stack) {
	Stack<int> s;
	s.push(1);
	s.push(2);
	s.clear();
	EXPECT_EQ(0, s.size());
	EXPECT_TRUE(s.empty());
}

// Swap
TEST(Stack, swap_exchanges_contents) {
	Stack<int> s1;
	s1.push(1);
	Stack<int> s2;
	s2.push(2);
	s1.swap(s2);
	EXPECT_EQ(2, s1.top());
	EXPECT_EQ(1, s2.top());
}
