#include "gtest/gtest.h"
#include "forward_list.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace {
	void expect_values(const ForwardList<int>& list, const int* expected, size_t count) {
		ASSERT_EQ(count, list.size());
		size_t i = 0;
		for (ForwardList<int>::const_iterator it = list.begin(); it != list.end(); ++it) {
			ASSERT_LT(i, count);
			EXPECT_EQ(expected[i], *it);
			++i;
		}
		EXPECT_EQ(count, i);
	}
}

// Конструкторы
TEST(ForwardList, can_create_default_empty_list) {
	ForwardList<int> list;
	EXPECT_TRUE(list.empty());
	EXPECT_EQ(0, list.size());
	EXPECT_TRUE(list.begin() == list.end());
}

TEST(ForwardList, can_create_list_with_size_and_value) {
	ForwardList<int> list(4, 7);
	const int expected[] = { 7, 7, 7, 7 };
	expect_values(list, expected, 4);
}

TEST(ForwardList, can_create_empty_list_with_zero_size) {
	ForwardList<int> list(0, 5);
	EXPECT_TRUE(list.empty());
	EXPECT_EQ(0, list.size());
}

// Добавление
TEST(ForwardList, can_push_front) {
	ForwardList<int> list;
	list.push_front(2);
	list.push_front(1);
	const int expected[] = { 1, 2 };
	expect_values(list, expected, 2);
}

TEST(ForwardList, can_push_back) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	const int expected[] = { 1, 2, 3 };
	expect_values(list, expected, 3);
}

// Удаление
TEST(ForwardList, can_pop_front) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.pop_front();
	EXPECT_EQ(1, list.size());
	EXPECT_EQ(2, list.front());
	list.pop_front();
	EXPECT_TRUE(list.empty());
}

TEST(ForwardList, can_pop_back) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.pop_back();
	EXPECT_EQ(2, list.size());
	EXPECT_EQ(1, list.front());
	list.pop_back();
	EXPECT_EQ(1, list.size());
	list.pop_back();
	EXPECT_TRUE(list.empty());
}

// Итераторы
TEST(ForwardList, can_iterate_with_iterator) {
	ForwardList<int> list;
	list.push_back(10);
	list.push_back(20);
	list.push_back(30);
	ForwardList<int>::iterator it = list.begin();
	EXPECT_EQ(10, *it);
	++it;
	EXPECT_EQ(20, *it);
	it++;
	EXPECT_EQ(30, *it);
	++it;
	EXPECT_TRUE(it == list.end());
}

TEST(ForwardList, can_iterate_with_const_iterator) {
	ForwardList<int> list;
	list.push_back(10);
	list.push_back(20);
	list.push_back(30);
	const ForwardList<int>& constList = list;
	ForwardList<int>::const_iterator it = constList.begin();
	EXPECT_EQ(10, *it);
	++it;
	EXPECT_EQ(20, *it);
	it++;
	EXPECT_EQ(30, *it);
	++it;
	EXPECT_TRUE(it == constList.end());
}

TEST(ForwardList, can_convert_iterator_to_const_iterator) {
	ForwardList<int> list;
	list.push_back(4);
	list.push_back(5);
	ForwardList<int>::const_iterator cit = list.begin();
	EXPECT_EQ(4, *cit);
}

// Вставка и удаление по итератору
TEST(ForwardList, can_insert_after_begin) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(3);
	auto inserted = list.insert_after(list.begin(), 2);
	EXPECT_EQ(2, *inserted);
	const int expected[] = { 1, 2, 3 };
	expect_values(list, expected, 3);
}

TEST(ForwardList, can_insert_after_last) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	auto it = list.begin();
	++it;
	auto inserted = list.insert_after(it, 3);
	EXPECT_EQ(3, *inserted);
	const int expected[] = { 1, 2, 3 };
	expect_values(list, expected, 3);
}

TEST(ForwardList, can_insert_after_returned_iterator) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	auto it = list.insert_after(list.begin(), 20);
	it = list.insert_after(it, 30);
	EXPECT_EQ(30, *it);
	const int expected[] = { 1, 20, 30, 2 };
	expect_values(list, expected, 4);
}

TEST(ForwardList, can_erase_after_begin) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	auto it = list.begin();
	auto next = list.erase_after(it);
	EXPECT_EQ(1, *it);
	EXPECT_EQ(3, *next);
	const int expected[] = { 1, 3 };
	expect_values(list, expected, 2);
}

TEST(ForwardList, can_erase_after_chain) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.push_back(4);
	auto it = list.begin();
	it = list.erase_after(it);
	it = list.erase_after(it);
	EXPECT_TRUE(it == list.end());
	const int expected[] = { 1, 3 };
	expect_values(list, expected, 2);
}

// Исключения
TEST(ForwardList, throws_on_front_empty) {
	ForwardList<int> list;
	ASSERT_THROW(list.front(), std::out_of_range);
	const ForwardList<int>& clist = list;
	ASSERT_THROW(clist.front(), std::out_of_range);
}

TEST(ForwardList, throws_on_pop_front_empty) {
	ForwardList<int> list;
	ASSERT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ForwardList, throws_on_pop_back_empty) {
	ForwardList<int> list;
	ASSERT_THROW(list.pop_back(), std::out_of_range);
}

TEST(ForwardList, throws_on_insert_after_end) {
	ForwardList<int> list;
	list.push_back(1);
	ASSERT_THROW(list.insert_after(list.end(), 5), std::out_of_range);
}

TEST(ForwardList, throws_on_erase_after_end) {
	ForwardList<int> list;
	list.push_back(1);
	ASSERT_THROW(list.erase_after(list.end()), std::out_of_range);
}

TEST(ForwardList, throws_on_erase_after_last) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	auto it = list.begin();
	++it;
	ASSERT_THROW(list.erase_after(it), std::out_of_range);
}

// Копирование
TEST(ForwardList, can_create_copied_list) {
	ForwardList<int> list1;
	list1.push_back(1);
	list1.push_back(2);
	list1.push_back(3);
	ForwardList<int> list2(list1);
	const int expected[] = { 1, 2, 3 };
	expect_values(list2, expected, 3);
}

TEST(ForwardList, copied_list_has_own_memory) {
	ForwardList<int> list1;
	list1.push_back(1);
	list1.push_back(2);
	ForwardList<int> list2(list1);
	list1.push_back(3);
	list2.push_front(0);
	const int expected1[] = { 1, 2, 3 };
	const int expected2[] = { 0, 1, 2 };
	expect_values(list1, expected1, 3);
	expect_values(list2, expected2, 3);
}

// Перемещение
TEST(ForwardList, can_move_list) {
	ForwardList<int> list1;
	list1.push_back(1);
	list1.push_back(2);
	list1.push_back(3);
	ForwardList<int> list2(std::move(list1));
	EXPECT_TRUE(list1.empty());
	EXPECT_EQ(0, list1.size());
	const int expected[] = { 1, 2, 3 };
	expect_values(list2, expected, 3);
	list1.push_back(4);
	EXPECT_EQ(4, list1.front());
}

// Присваивание
TEST(ForwardList, can_assign_list_to_itself) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	ASSERT_NO_THROW(list = list);
	const int expected[] = { 1, 2 };
	expect_values(list, expected, 2);
}

TEST(ForwardList, can_assign_lists) {
	ForwardList<int> list1;
	list1.push_back(1);
	list1.push_back(2);
	list1.push_back(3);
	ForwardList<int> list2;
	list2.push_back(9);
	list2 = list1;
	const int expected[] = { 1, 2, 3 };
	expect_values(list2, expected, 3);
	list1.push_back(4);
	EXPECT_EQ(3, list2.size());
}

TEST(ForwardList, can_move_assign_list) {
	ForwardList<int> list1;
	list1.push_back(1);
	list1.push_back(2);
	list1.push_back(3);
	ForwardList<int> list2;
	list2.push_back(9);
	list2 = std::move(list1);
	EXPECT_TRUE(list1.empty());
	const int expected[] = { 1, 2, 3 };
	expect_values(list2, expected, 3);
}

TEST(ForwardList, can_swap_lists) {
	ForwardList<int> list1;
	list1.push_back(1);
	list1.push_back(2);
	ForwardList<int> list2;
	list2.push_back(3);
	list2.push_back(4);
	list2.push_back(5);
	list1.swap(list2);
	const int expected1[] = { 3, 4, 5 };
	const int expected2[] = { 1, 2 };
	expect_values(list1, expected1, 3);
	expect_values(list2, expected2, 2);
}

// Очистка
TEST(ForwardList, can_clear_list) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.clear();
	EXPECT_TRUE(list.empty());
	EXPECT_EQ(0, list.size());
	EXPECT_TRUE(list.begin() == list.end());
	list.push_back(5);
	EXPECT_EQ(5, list.front());
}

// Разворот
TEST(ForwardList, can_reverse_empty_list) {
	ForwardList<int> list;
	list.reverse();
	EXPECT_TRUE(list.empty());
}

TEST(ForwardList, can_reverse_list) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.push_back(4);
	list.reverse();
	const int expected[] = { 4, 3, 2, 1 };
	expect_values(list, expected, 4);
	list.reverse();
	const int expectedBack[] = { 1, 2, 3, 4 };
	expect_values(list, expectedBack, 4);
}
