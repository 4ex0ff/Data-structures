#ifndef __FastStack_H__
#define __FastStack_H__

#include <stdexcept>
#include <utility>
#include <cstddef>

template <typename T>
class FastStack {
private:
	T* active = nullptr;
	T* backup = nullptr;
	size_t activeSize = 0;
	size_t activeCap = 0;
	size_t backupSize = 0;
	size_t backupCap = 0;
	static constexpr size_t INITIAL_CAP = 4;
	static constexpr size_t MEMORY_FACTOR = 2;

	// Подготовка буферов перед записью элемента
	void ensure_capacity() {
		if (activeSize < activeCap) {
			return;
		}
		else if (activeSize == activeCap) {
			rotate();
		}
		if (activeCap == 0) {
			delete[] active;
			delete[] backup;
			activeCap = INITIAL_CAP;
			backupCap = MEMORY_FACTOR * activeCap;
			active = new T[activeCap];
			backup = new T[backupCap];
		}
	}

	// Свап буферов при заполнении активного стека
	void rotate() {
		std::swap(active, backup);
		std::swap(activeCap, backupCap);
		activeSize = backupSize;
		backupSize = 0;
		delete[] backup;
		backupCap = MEMORY_FACTOR * activeCap;
		backup = new T[backupCap];
	}

	// Копирование до двух элементов в резервный буфер
	void copy_step() {
		for (int i = 0; i < 2 && backupSize < activeSize; ++i) {
			backup[backupSize] = active[backupSize];
			backupSize++;
		}
	}

public:
	// Конструктор
	FastStack()
		: active(new T[INITIAL_CAP]), backup(new T[MEMORY_FACTOR * INITIAL_CAP]),
		activeSize(0), activeCap(INITIAL_CAP),
		backupSize(0), backupCap(MEMORY_FACTOR * INITIAL_CAP) {}

	// Правило 5
	FastStack(const FastStack& other)
		: active(new T[other.activeCap]), backup(new T[other.backupCap]),
		activeSize(other.activeSize), activeCap(other.activeCap),
		backupSize(other.backupSize), backupCap(other.backupCap) {
		for (size_t i = 0; i < activeSize; ++i) {
			active[i] = other.active[i];
		}
		for (size_t i = 0; i < backupSize; ++i) {
			backup[i] = other.backup[i];
		}
	}

	FastStack(FastStack&& other) noexcept
		: active(other.active), backup(other.backup),
		activeSize(other.activeSize), activeCap(other.activeCap),
		backupSize(other.backupSize), backupCap(other.backupCap) {
		other.active = nullptr;
		other.backup = nullptr;
		other.activeSize = 0;
		other.activeCap = 0;
		other.backupSize = 0;
		other.backupCap = 0;
	}

	~FastStack() {
		delete[] active;
		delete[] backup;
	}

	FastStack& operator = (const FastStack& other) {
		if (this == &other) {
			return *this;
		}
		FastStack tmp(other);
		this->swap(tmp);
		return *this;
	}

	FastStack& operator = (FastStack&& other) noexcept {
		if (this == &other) {
			return *this;
		}
		delete[] active;
		delete[] backup;
		active = other.active;
		backup = other.backup;
		activeSize = other.activeSize;
		activeCap = other.activeCap;
		backupSize = other.backupSize;
		backupCap = other.backupCap;
		other.active = nullptr;
		other.backup = nullptr;
		other.activeSize = 0;
		other.activeCap = 0;
		other.backupSize = 0;
		other.backupCap = 0;
		return *this;
	}

	// Добавление
	void push(const T& value) {
		ensure_capacity();
		active[activeSize++] = value;
		copy_step();
	}

	void push(T&& value) {
		ensure_capacity();
		active[activeSize++] = std::move(value);
		copy_step();
	}

	// Удаление
	void pop() {
		if (activeSize == 0) throw std::out_of_range("FastStack is empty");
		if (backupSize == activeSize) backupSize--;
		activeSize--;
	}

	// Доступ к вершине
	T top() const {
		if (activeSize == 0) throw std::out_of_range("FastStack is empty");
		return active[activeSize - 1];
	}

	T& top() {
		if (activeSize == 0) throw std::out_of_range("FastStack is empty");
		return active[activeSize - 1];
	}

	// Запросы
	bool empty() const noexcept {
		return activeSize == 0;
	}

	void clear() noexcept {
		activeSize = 0;
		backupSize = 0;
	}

	size_t size() const noexcept {
		return activeSize;
	}

	// Обмен
	void swap(FastStack& other) noexcept {
		std::swap(active, other.active);
		std::swap(backup, other.backup);
		std::swap(activeSize, other.activeSize);
		std::swap(activeCap, other.activeCap);
		std::swap(backupSize, other.backupSize);
		std::swap(backupCap, other.backupCap);
	}
};

#endif
