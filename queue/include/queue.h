#ifndef __Queue_H__
#define __Queue_H__

#include <stdexcept>
#include <utility>
#include <cstddef>

template <typename T>
class Queue {
private:
	T* data = nullptr;
	size_t head = 0;
	size_t tail = 0;
	size_t sz = 0;
	size_t cap = 0;
	static inline size_t FACTOR = 2;

	void reserve(size_t newCap) {
		if (newCap <= cap) {
			return;
		}
		T* newData = new T[newCap];
		for (size_t i = 0; i < sz; ++i) {
			newData[i] = data[(head + i) % cap];
		}
		delete[] data;
		data = newData;
		head = 0;
		tail = sz;
		cap = newCap;
	}

public:
	// Конструкторы
	Queue() = default;

	// Правило 5
	Queue(const Queue& q) : data(new T[q.cap]), head(0), tail(q.sz), sz(q.sz), cap(q.cap) {
		for (size_t i = 0; i < sz; i++) {
			data[i] = q.data[(q.head + i) % q.cap];
		}
	}

	Queue(Queue&& q) noexcept : data(q.data), head(q.head), tail(q.tail), sz(q.sz), cap(q.cap) {
		q.data = nullptr;
		q.head = 0;
		q.tail = 0;
		q.sz = 0;
		q.cap = 0;
	}

	~Queue() {
		delete[] data;
	}

	Queue& operator = (const Queue& q) {
		if (&q == this) {
			return *this;
		}
		Queue tmp(q);
		this->swap(tmp);
		return *this;
	}

	Queue& operator = (Queue&& q) noexcept {
		if (&q == this) {
			return *this;
		}
		delete[] data;
		data = q.data;
		head = q.head;
		tail = q.tail;
		sz = q.sz;
		cap = q.cap;
		q.data = nullptr;
		q.head = 0;
		q.tail = 0;
		q.sz = 0;
		q.cap = 0;
		return *this;
	}

	// Добавление
	void push(const T& value) {
		if (sz == cap) {
			reserve(cap == 0 ? 1 : cap * FACTOR);
		}
		data[tail] = value;
		tail = (tail + 1) % cap;
		sz++;
	}

	void push(T&& value) {
		if (sz == cap) {
			reserve(cap == 0 ? 1 : cap * FACTOR);
		}
		data[tail] = std::move(value);
		tail = (tail + 1) % cap;
		sz++;
	}

	// Удаление
	void pop() {
		if (sz == 0) {
			throw std::out_of_range("Queue is empty");
		}
		head = (head + 1) % cap;
		sz--;
	}

	// Доступ к элементам
	T first() const {
		if (sz == 0) {
			throw std::out_of_range("Queue is empty");
		}
		return data[head];
	}

	T& first() {
		if (sz == 0) {
			throw std::out_of_range("Queue is empty");
		}
		return data[head];
	}

	T last() const {
		if (sz == 0) {
			throw std::out_of_range("Queue is empty");
		}
		return data[(tail == 0 ? cap - 1 : tail - 1)];
	}

	T& last() {
		if (sz == 0) {
			throw std::out_of_range("Queue is empty");
		}
		return data[(tail == 0 ? cap - 1 : tail - 1)];
	}

	// Запросы
	bool empty() const noexcept {
		return sz == 0;
	}

	void clear() {
		head = 0;
		tail = 0;
		sz = 0;
	}

	size_t size() const noexcept {
		return sz;
	}

	size_t capacity() const noexcept {
		return cap;
	}

	// Обмен
	void swap(Queue& other) noexcept {
		std::swap(this->data, other.data);
		std::swap(this->head, other.head);
		std::swap(this->tail, other.tail);
		std::swap(this->sz, other.sz);
		std::swap(this->cap, other.cap);
	}
};

#endif
