#include "gtest/gtest.h"
#include "fast_stack.h"
#include <stdexcept>
#include <string>

// Конструктор
TEST(FastStack, can_create_default_empty_stack) {
	FastStack<int> s;
	EXPECT_EQ(0, s.size());
	EXPECT_TRUE(s.empty());
}

// Копирование
TEST(FastStack, can_create_copied_stack) {
	FastStack<int> s1;
	s1.push(1);
	s1.push(2);
	FastStack<int> s2(s1);
	EXPECT_EQ(2, s2.size());
	EXPECT_EQ(2, s2.top());
}

TEST(FastStack, copied_stack_has_own_memory) {
	FastStack<int> s1;
	s1.push(1);
	FastStack<int> s2(s1);
	s1.push(2);
	s2.push(3);
	EXPECT_EQ(2, s2.size());
	EXPECT_EQ(2, s1.top());
	EXPECT_EQ(3, s2.top());
}

// Перемещение
TEST(FastStack, can_move_stack) {
	FastStack<int> s1;
	s1.push(1);
	s1.push(2);
	s1.push(3);
	FastStack<int> s2(std::move(s1));
	EXPECT_EQ(0, s1.size());
	EXPECT_TRUE(s1.empty());

	EXPECT_EQ(3, s2.size());
	EXPECT_EQ(3, s2.top());

	s1.push(7);
	EXPECT_EQ(1, s1.size());
	EXPECT_EQ(7, s1.top());
}

// Присваивание
TEST(FastStack, can_assign_stack_to_itself) {
	FastStack<int> s;
	s.push(1);
	ASSERT_NO_THROW(s = s);
	EXPECT_EQ(1, s.size());
	EXPECT_EQ(1, s.top());
}

TEST(FastStack, can_assign_stacks) {
	FastStack<int> s1;
	s1.push(1);
	s1.push(2);
	s1.push(3);
	FastStack<int> s2;
	s2.push(7);
	s2 = s1;
	EXPECT_EQ(3, s2.size());
	EXPECT_EQ(3, s2.top());
}

TEST(FastStack, can_move_assign_stack) {
	FastStack<int> s1;
	s1.push(1);
	s1.push(2);
	s1.push(3);
	FastStack<int> s2;
	s2.push(7);
	s2 = std::move(s1);
	EXPECT_TRUE(s1.empty());
	EXPECT_EQ(3, s2.size());
	EXPECT_EQ(3, s2.top());
}

TEST(FastStack, can_swap_stacks) {
	FastStack<int> s1;
	FastStack<int> s2;
	s1.push(1);
	s2.push(2);
	s2.push(3);
	s1.swap(s2);
	EXPECT_EQ(2, s1.size());
	EXPECT_EQ(3, s1.top());
	EXPECT_EQ(1, s2.size());
	EXPECT_EQ(1, s2.top());
}

// Добавление и удаление
TEST(FastStack, can_push_elements) {
	FastStack<int> s;
	s.push(1);
	s.push(2);
	s.push(3);
	EXPECT_EQ(3, s.size());
	EXPECT_EQ(3, s.top());
}

TEST(FastStack, can_pop_elements) {
	FastStack<int> s;
	s.push(1);
	s.push(2);
	s.push(3);
	EXPECT_EQ(3, s.size());
	EXPECT_EQ(3, s.top());
	s.pop();
	EXPECT_EQ(2, s.top());
	s.pop();
	EXPECT_EQ(1, s.top());
	s.pop();
	EXPECT_TRUE(s.empty());
}

TEST(FastStack, can_survive_many_swaps) {
	FastStack<int> s;
	const int n = 1000;
	for (int i = 0; i < n; ++i) {
		s.push(i);
	}
	EXPECT_EQ(n, s.size());
	for (int i = n - 1; i >= 0; --i) {
		EXPECT_EQ(i, s.top());
		s.pop();
	}
	EXPECT_TRUE(s.empty());
}

TEST(FastStack, can_push_after_pops) {
	FastStack<int> s;
	for (int i = 0; i < 6; ++i) {
		s.push(i);
	}
	for (int i = 0; i < 3; ++i) {
		s.pop();
	}
	for (int i = 3; i < 10; ++i) {
		s.push(i);
	}
	EXPECT_EQ(10, s.size());
	for (int i = 9; i >= 0; --i) {
		EXPECT_EQ(i, s.top());
		s.pop();
	}
	EXPECT_TRUE(s.empty());
}

// Исключения
TEST(FastStack, throws_on_pop_empty) {
	FastStack<int> s;
	ASSERT_THROW(s.pop(), std::out_of_range);
}

TEST(FastStack, throws_on_top_empty) {
	FastStack<int> s;
	ASSERT_THROW(s.top(), std::out_of_range);
	const FastStack<int>& cs = s;
	ASSERT_THROW(cs.top(), std::out_of_range);
}

// Очистка
TEST(FastStack, can_clear_stack) {
	FastStack<int> s;
	s.push(1);
	s.push(2);
	s.clear();
	EXPECT_TRUE(s.empty());
	EXPECT_EQ(0, s.size());
}