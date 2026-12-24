#ifndef __ForwardList_H__
#define __ForwardList_H__

#include <stdexcept>
#include <utility>
#include <cstddef>

template <typename T>
class ForwardList {
private:
	struct Node {
		T value;
		Node* next;
		Node(const T& value, Node* next = nullptr) : value(value), next(next) {}
		Node(T&& value, Node* next = nullptr) : value(std::move(value)), next(next) {}
	};

	Node* first = nullptr;

public:
	// Итераторы
	class iterator {
	private:
		Node* cur = nullptr;
		friend class const_iterator;
	public:
		iterator(Node* cur = nullptr) : cur(cur) {}

		T& operator * () const {
			return cur->value;
		}

		T* operator -> () const {
			return &cur->value;
		}

		iterator& operator ++ () {
			cur = cur->next;
			return *this;
		}

		iterator operator ++ (int) {
			iterator tmp(*this);
			cur = cur->next;
			return tmp;
		}

		bool operator == (const iterator& other) const {
			return cur == other.cur;
		}

		bool operator != (const iterator& other) const {
			return cur != other.cur;
		}
	};

	class const_iterator {
	private:
		const Node* cur = nullptr;
	public:
		const_iterator(const Node* cur = nullptr) : cur(cur) {}
		const_iterator(const iterator& it) : cur(it.cur) {}

		const T& operator * () const {
			return cur->value;
		}

		const T* operator -> () const {
			return &cur->value;
		}

		const_iterator& operator ++ () {
			cur = cur->next;
			return *this;
		}

		const_iterator operator ++ (int) {
			const_iterator tmp(*this);
			cur = cur->next;
			return tmp;
		}

		bool operator == (const const_iterator& other) const {
			return cur == other.cur;
		}

		bool operator != (const const_iterator& other) const {
			return cur != other.cur;
		}
	};

	// Конструкторы
	ForwardList() = default;

	ForwardList(size_t size, const T& value = T()) : first(nullptr) {
		if (size == 0) return;
		first = new Node(value);
		Node* last = first;
		for (size_t i = 1; i < size; ++i) {
			Node* tmp = new Node(value);
			last->next = tmp;
			last = tmp;
		}
	}

	// Правило 5
	ForwardList(const ForwardList& other) : first(nullptr) {
		if (other.first == nullptr) return;
		first = new Node(other.first->value);
		Node* last = first;
		for (Node* cur = other.first->next; cur != nullptr; cur = cur->next) {
			Node* tmp = new Node(cur->value);
			last->next = tmp;
			last = tmp;
		}
	}

	ForwardList(ForwardList&& other) noexcept : first(other.first) {
		other.first = nullptr;
	}

	~ForwardList() {
		clear();
	}

	ForwardList& operator = (const ForwardList& other) {
		if (this == &other) return *this;
		ForwardList tmp(other);
		this->swap(tmp);
		return *this;
	}

	ForwardList& operator = (ForwardList&& other) noexcept {
		if (this == &other) return *this;
		clear();
		first = other.first;
		other.first = nullptr;
		return *this;
	}

	// Итераторы
	iterator begin() noexcept {
		return iterator(first);
	}

	iterator end() noexcept {
		return iterator(nullptr);
	}

	const_iterator begin() const noexcept {
		return const_iterator(first);
	}

	const_iterator end() const noexcept {
		return const_iterator(nullptr);
	}

	// Доступ к элементам
	T front() const {
		if (first == nullptr) throw std::out_of_range("ForwardList is empty");
		return first->value;
	}

	T& front() {
		if (first == nullptr) throw std::out_of_range("ForwardList is empty");
		return first->value;
	}

	// Добавление и удаление
	void push_front(const T& value) {
		first = new Node(value, first);
	}

	void push_front(T&& value) {
		first = new Node(std::move(value), first);
	}

	void pop_front() {
		if (first == nullptr) throw std::out_of_range("ForwardList is empty");
		Node* tmp = first;
		first = first->next;
		delete tmp;
	}

	void push_back(const T& value) {
		Node* tmp = new Node(value);
		if (first == nullptr) {
			first = tmp;
			return;
		}
		Node* cur = first;
		while (cur->next != nullptr) {
			cur = cur->next;
		}
		cur->next = tmp;
	}

	void push_back(T&& value) {
		Node* tmp = new Node(std::move(value));
		if (first == nullptr) {
			first = tmp;
			return;
		}
		Node* cur = first;
		while (cur->next != nullptr) {
			cur = cur->next;
		}
		cur->next = tmp;
	}

	void pop_back() {
		if (first == nullptr) throw std::out_of_range("ForwardList is empty");
		if (first->next == nullptr) {
			delete first;
			first = nullptr;
			return;
		}
		Node* cur = first;
		while (cur->next->next != nullptr) {
			cur = cur->next;
		}
		delete cur->next;
		cur->next = nullptr;
	}

	void insert(size_t pos, const T& value) {
		if (pos > size()) throw std::out_of_range("Index is out of range");
		if (pos == 0) {
			push_front(value);
			return;
		}
		Node* prev = first;
		for (size_t i = 0; i + 1 < pos; ++i) {
			prev = prev->next;
		}
		Node* tmp = new Node(value, prev->next);
		prev->next = tmp;
	}

	void erase(size_t pos) {
		if (pos >= size()) throw std::out_of_range("Index is out of range");
		if (pos == 0) {
			pop_front();
			return;
		}
		Node* prev = first;
		for (size_t i = 0; i + 1 < pos; ++i) {
			prev = prev->next;
		}
		Node* node = prev->next;
		prev->next = node->next;
		delete node;
	}

	// Запросы
	bool empty() const noexcept {
		return first == nullptr;
	}

	size_t size() const noexcept {
		size_t count = 0;
		for (Node* cur = first; cur != nullptr; cur = cur->next) {
			++count;
		}
		return count;
	}

	// Очистка и обмен
	void clear() noexcept {
		while (first != nullptr) {
			Node* next = first->next;
			delete first;
			first = next;
		}
	}

	void swap(ForwardList& other) noexcept {
		std::swap(first, other.first);
	}

	// Разворот списка
	void reverse() noexcept {
		Node* prev = nullptr;
		Node* cur = first;
		while (cur != nullptr) {
			Node* next = cur->next;
			cur->next = prev;
			prev = cur;
			cur = next;
		}
		first = prev;
	}
};

#endif
