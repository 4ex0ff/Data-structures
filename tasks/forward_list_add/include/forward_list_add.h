#ifndef __ForwardListAdd_H__
#define __ForwardListAdd_H__

#include "forward_list.h"
#include <cstddef>

// Добавляет положительное число к числу, заданному цифрами списка (от старших к младшим)
void add_number(ForwardList<int>& list, unsigned long long value) {
	list.reverse();
	int carry = 0;
	for (ForwardList<int>::iterator it = list.begin(); it != list.end(); ++it) {
		int sum = *it + static_cast<int>(value % 10) + carry;
		*it = sum % 10;
		carry = sum / 10;
		value /= 10;
	}
	while (value > 0 || carry > 0) {
		int sum = static_cast<int>(value % 10) + carry;
		list.push_back(sum % 10);
		carry = sum / 10;
		value /= 10;
	}
	list.reverse();
}

#endif
