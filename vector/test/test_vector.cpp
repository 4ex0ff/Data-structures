#include "gtest/gtest.h"
#include "vector.h"

// Конструкторы
TEST(Vector, can_create_default_empty_vector) {
	Vector<int> v;
	EXPECT_EQ(0, v.size());
}
TEST(Vector, can_create_vector_with_size_and_default_value) {
	Vector<int> v(5, 1);
	EXPECT_EQ(5, v.size());
}
TEST(Vector, can_create_vector_with_zero_size_and_value) {
	Vector<int> v(0, 1);
	EXPECT_EQ(0, v.size());
}
TEST(Vector, can_create_vector_from_array) {
	int arr[] = { 1, 2, 3, 4, 5 };
	Vector<int> v(5, arr);
	EXPECT_EQ(5, v.size());
	EXPECT_EQ(1, v[0]);
}
TEST(Vector, can_create_vector_from_empty_array) {
	Vector<int> v(0, nullptr);
	EXPECT_EQ(0, v.size());
}

// Семантика копирования
TEST(Vector, can_create_copied_vector) {
	Vector<int> v1(5, 1);
	Vector<int> v2(v1);
	EXPECT_EQ(5, v2.size());
}
TEST(Vector, can_copy_empty_vector) {
	Vector<int> v1;
	Vector<int> v2(v1);
	EXPECT_EQ(0, v2.size());
}
TEST(Vector, copied_vector_has_same_elements) {
	int arr[] = { 1, 2, 3 };
	Vector<int> v1(3, arr);
	Vector<int> v2(v1);
	EXPECT_EQ(3, v2.size());
	EXPECT_EQ(3, v2[2]);
}
TEST(Vector, copied_vector_has_its_own_memory) {
	Vector<int> v1(5, 1);
	Vector<int> v2(v1);
	EXPECT_NE(&v1[0], &v2[0]);
}

TEST(Vector, can_assign_vector_to_itself) {
	Vector<int> v(5, 1);
	ASSERT_NO_THROW(v = v);
	EXPECT_EQ(5, v.size());
}
TEST(Vector, can_assign_vectors_of_equal_size) {
	Vector<int> v1(5, 1);
	Vector<int> v2(5, 2);
	v1 = v2;
	EXPECT_EQ(5, v1.size());
	EXPECT_EQ(2, v1[0]);
}
TEST(Vector, can_assign_vectors_of_different_size) {
	Vector<int> v1(3, 1);
	Vector<int> v2(7, 2);
	v1 = v2;
	EXPECT_EQ(7, v1.size());
	EXPECT_EQ(2, v1[0]);
}
TEST(Vector, can_assign_empty_vector_to_non_empty) {
	Vector<int> v1(5, 1);
	Vector<int> v2;
	v1 = v2;
	EXPECT_EQ(0, v1.size());
}
TEST(Vector, can_assign_non_empty_vector_to_empty) {
	Vector<int> v1;
	Vector<int> v2(3, 7);
	v1 = v2;
	EXPECT_EQ(3, v1.size());
	EXPECT_EQ(7, v1[2]);
}

// Семантика перемещения
TEST(Vector, can_move_vector_using_move_constructor) {
	Vector<int> v1(5, 1);
	Vector<int> v2(std::move(v1));
	EXPECT_EQ(5, v2.size());
}
TEST(Vector, move_constructor_transfers_data_and_size) {
	Vector<int> v1(5, 1);
	Vector<int> v2(std::move(v1));
	EXPECT_EQ(5, v2.size());
	EXPECT_EQ(1, v2[0]);
}
TEST(Vector, move_constructor_keeps_memory_address) {
	Vector<int> v1(5, 1);
	int* address = &v1[0];
	Vector<int> v2(std::move(v1));
	EXPECT_EQ(address, &v2[0]);
}
TEST(Vector, move_constructor_makes_source_empty) {
	Vector<int> v1(5, 1);
	Vector<int> v2(std::move(v1));
	EXPECT_EQ(0, v1.size());
	EXPECT_EQ(0, v1.capacity());
}

TEST(Vector, can_move_vector_using_move_assignment) {
	Vector<int> v1(5, 1);
	Vector<int> v2;
	v2 = std::move(v1);
	EXPECT_EQ(5, v2.size());
	EXPECT_EQ(0, v1.size());
}
TEST(Vector, self_move_assignment_is_safe_and_keeps_data) {
	Vector<int> v(3, 1);
	v = std::move(v);
	EXPECT_EQ(3, v.size());
	EXPECT_EQ(1, v[0]);
}
TEST(Vector, move_assignment_transfers_data_and_frees_old_memory) {
	Vector<int> v1(3, 1);
	Vector<int> v2(4, 7);
	v1 = std::move(v2);
	EXPECT_EQ(4, v1.size());
	EXPECT_EQ(7, v1[0]);
	EXPECT_EQ(0, v2.size());
}
TEST(Vector, move_assignment_makes_source_empty) {
	Vector<int> v1(3, 1);
	Vector<int> v2(4, 7);
	v1 = std::move(v2);
	EXPECT_EQ(0, v2.size());
	EXPECT_EQ(0, v2.capacity());
}

// Доступ к элементам
TEST(Vector, can_read_and_write_element_by_index) {
	Vector<int> v(3, 0);
	v[0] = 7;
	EXPECT_EQ(7, v[0]);
}
TEST(Vector, at_throws_out_of_range_on_invalid_index) {
	Vector<int> v(3, 1);
	ASSERT_THROW(v.at(10), std::out_of_range);
}
TEST(Vector, front_returns_first_element) {
	Vector<int> v(3, 1);
	v[0] = 5;
	EXPECT_EQ(5, v.front());
}
TEST(Vector, back_returns_last_element) {
	Vector<int> v(3, 1);
	v[2] = 9;
	EXPECT_EQ(9, v.back());
}
TEST(Vector, front_throws_on_empty_vector) {
	Vector<int> v;
	ASSERT_THROW(v.front(), std::out_of_range);
}
TEST(Vector, back_throws_on_empty_vector) {
	Vector<int> v;
	ASSERT_THROW(v.back(), std::out_of_range);
}

// Размер
TEST(Vector, size_is_zero_for_empty_vector) {
	Vector<int> v;
	EXPECT_EQ(0, v.size());
}
TEST(Vector, size_is_non_zero_for_non_empty_vector) {
	Vector<int> v(3, 1);
	EXPECT_EQ(3, v.size());
}

// Добавление и удаление
TEST(Vector, push_back_increases_size) {
	Vector<int> v;
	v.push_back(1);
	v.push_back(2);
	EXPECT_EQ(2, v.size());
}
TEST(Vector, push_back_stores_elements) {
	Vector<int> v;
	v.push_back(1);
	EXPECT_EQ(1, v[0]);
}
TEST(Vector, pop_back_decreases_size) {
	Vector<int> v(3, 1);
	v.pop_back();
	EXPECT_EQ(2, v.size());
}
TEST(Vector, pop_back_throws_on_empty_vector) {
	Vector<int> v;
	ASSERT_THROW(v.pop_back(), std::out_of_range);
}

// Изменение размера
TEST(Vector, resize_increases_size) {
	Vector<int> v(3, 1);
	v.resize(5);
	EXPECT_EQ(5, v.size());
}
TEST(Vector, resize_decreases_size) {
	Vector<int> v(5, 1);
	v.resize(2);
	EXPECT_EQ(2, v.size());
}
TEST(Vector, resize_to_zero_clears_vector) {
	Vector<int> v(3, 1);
	v.resize(0);
	EXPECT_EQ(0, v.size());
}

// Резервирование
TEST(Vector, reserve_increases_capacity) {
	Vector<int> v(2, 1);
	v.reserve(10);
	EXPECT_GE(v.capacity(), 10);
}

// Вставка и стирание
TEST(Vector, insert_adds_element_at_position) {
	Vector<int> v(3, 1);
	v.insert(1, 9);
	EXPECT_EQ(4, v.size());
	EXPECT_EQ(9, v[1]);
}
TEST(Vector, insert_throws_on_out_of_range_position) {
	Vector<int> v(3, 1);
	ASSERT_THROW(v.insert(10, 9), std::out_of_range);
}
TEST(Vector, erase_removes_element_at_position) {
	Vector<int> v(3, 1);
	v.erase(1);
	EXPECT_EQ(2, v.size());
}
TEST(Vector, erase_throws_on_out_of_range_position) {
	Vector<int> v(3, 1);
	ASSERT_THROW(v.erase(10), std::out_of_range);
}

// Обмен
TEST(Vector, swap_exchanges_contents) {
	Vector<int> v1(2, 1);
	Vector<int> v2(4, 7);
	v1.swap(v2);
	EXPECT_EQ(4, v1.size());
	EXPECT_EQ(2, v2.size());
}
