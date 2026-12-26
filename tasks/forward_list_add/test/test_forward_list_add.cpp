#include "gtest/gtest.h"
#include "forward_list_add.h"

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

TEST(ForwardListAdd, can_add_same_length_numbers) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	add_number(list, 456);
	const int expected[] = { 5, 7, 9 };
	expect_values(list, expected, 3);
}

TEST(ForwardListAdd, can_add_number_with_less_digits) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(0);
	list.push_back(0);
	add_number(list, 9);
	const int expected[] = { 1, 0, 9 };
	expect_values(list, expected, 3);
}

TEST(ForwardListAdd, can_add_number_with_more_digits) {
	ForwardList<int> list;
	list.push_back(9);
	add_number(list, 100);
	const int expected[] = { 1, 0, 9 };
	expect_values(list, expected, 3);
}

TEST(ForwardListAdd, can_add_and_get_new_digit) {
	ForwardList<int> list;
	list.push_back(9);
	list.push_back(9);
	list.push_back(9);
	add_number(list, 1);
	const int expected[] = { 1, 0, 0, 0 };
	expect_values(list, expected, 4);
}

TEST(ForwardListAdd, can_add_with_carry_through_all_digits) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(9);
	list.push_back(9);
	list.push_back(9);
	add_number(list, 1);
	const int expected[] = { 2, 0, 0, 0 };
	expect_values(list, expected, 4);
}

TEST(ForwardListAdd, can_add_to_empty_list) {
	ForwardList<int> list;
	add_number(list, 123);
	const int expected[] = { 1, 2, 3 };
	expect_values(list, expected, 3);
}

TEST(ForwardListAdd, can_add_zero_to_number) {
	ForwardList<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	add_number(list, 0);
	const int expected[] = { 1, 2, 3 };
	expect_values(list, expected, 3);
}

TEST(ForwardListAdd, can_add_to_zero) {
	ForwardList<int> list;
	list.push_back(0);
	add_number(list, 5);
	const int expected[] = { 5 };
	expect_values(list, expected, 1);
}
