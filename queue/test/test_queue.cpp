#include "gtest/gtest.h"
#include "queue.h"

// Конструкторы
TEST(Queue, can_create_default_empty_queue) {
	Queue<int> q;
	EXPECT_EQ(0, q.size());
}

// Копирование
TEST(Queue, can_create_copied_queue) {
	Queue<int> q1;
	q1.push(1);
	q1.push(2);
	Queue<int> q2(q1);
	EXPECT_EQ(2, q2.size());
	EXPECT_EQ(1, q2.first());
	EXPECT_EQ(2, q2.last());
}
TEST(Queue, copied_queue_has_own_memory) {
	Queue<int> q1;
	q1.push(1);
	Queue<int> q2(q1);
	q1.push(2);
	q2.push(3);
	EXPECT_EQ(2, q1.last());
	EXPECT_EQ(3, q2.last());
}

// Присваивание
TEST(Queue, can_assign_queue_to_itself) {
	Queue<int> q;
	q.push(1);
	ASSERT_NO_THROW(q = q);
	EXPECT_EQ(1, q.size());
}
TEST(Queue, can_assign_queues) {
	Queue<int> q1;
	q1.push(7);
	Queue<int> q2;
	q2 = q1;
	EXPECT_EQ(1, q2.size());
	EXPECT_EQ(7, q2.first());
}

// Перемещение
TEST(Queue, can_move_queue_using_move_constructor) {
	Queue<int> q1;
	q1.push(5);
	Queue<int> q2(std::move(q1));
	EXPECT_EQ(1, q2.size());
	EXPECT_EQ(5, q2.first());
	EXPECT_EQ(0, q1.size());
}
TEST(Queue, can_move_queue_using_move_assignment) {
	Queue<int> q1;
	q1.push(5);
	Queue<int> q2;
	q2 = std::move(q1);
	EXPECT_EQ(1, q2.size());
	EXPECT_EQ(0, q1.size());
}

// FIFO порядок
TEST(Queue, fifo_order) {
	Queue<int> q;
	q.push(1);
	q.push(2);
	q.push(3);
	EXPECT_EQ(1, q.first());
	q.pop();
	EXPECT_EQ(2, q.first());
	q.pop();
	EXPECT_EQ(3, q.first());
}

// Расширение буфера с сохранением порядка
TEST(Queue, push_expands_buffer_preserves_order) {
	Queue<int> q;
	q.push(1);
	q.push(2);
	q.push(3);
	q.pop();
	q.push(4);
	q.push(5);
	EXPECT_EQ(2, q.first());
	EXPECT_EQ(5, q.last());
	EXPECT_EQ(4, q.size());
}

// Push
TEST(Queue, push_increases_size) {
	Queue<int> q;
	q.push(1);
	EXPECT_EQ(1, q.size());
}
TEST(Queue, push_stores_elements_in_fifo_order) {
	Queue<int> q;
	q.push(10);
	q.push(20);
	EXPECT_EQ(10, q.first());
	EXPECT_EQ(20, q.last());
}

// First/Last
TEST(Queue, first_returns_first_element) {
	Queue<int> q;
	q.push(1);
	q.push(2);
	q.push(3);
	EXPECT_EQ(1, q.first());
}
TEST(Queue, last_returns_last_element) {
	Queue<int> q;
	q.push(1);
	q.push(2);
	q.push(3);
	EXPECT_EQ(3, q.last());
}
TEST(Queue, first_throws_on_empty_queue) {
	Queue<int> q;
	ASSERT_THROW(q.first(), std::out_of_range);
}
TEST(Queue, last_throws_on_empty_queue) {
	Queue<int> q;
	ASSERT_THROW(q.last(), std::out_of_range);
}

// Pop
TEST(Queue, pop_decreases_size) {
	Queue<int> q;
	q.push(1);
	q.push(2);
	q.pop();
	EXPECT_EQ(1, q.size());
	EXPECT_EQ(2, q.first());
}
TEST(Queue, pop_throws_on_empty_queue) {
	Queue<int> q;
	ASSERT_THROW(q.pop(), std::out_of_range);
}

// Clear
TEST(Queue, clear_empties_queue) {
	Queue<int> q;
	q.push(1);
	q.push(2);
	q.clear();
	EXPECT_EQ(0, q.size());
	EXPECT_TRUE(q.empty());
}

// Swap
TEST(Queue, swap_exchanges_contents) {
	Queue<int> q1;
	q1.push(1);
	Queue<int> q2;
	q2.push(2);
	q1.swap(q2);
	EXPECT_EQ(2, q1.first());
	EXPECT_EQ(1, q2.first());
}
