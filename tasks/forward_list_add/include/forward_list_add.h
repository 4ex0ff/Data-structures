#ifndef __ForwardListAdd_H__
#define __ForwardListAdd_H__

#include "forward_list.h"
#include <cstddef>

// Добавляет положительное число к числу, заданному цифрами списка (от старших к младшим)
void add_number(ForwardList<int>& list, unsigned long long value) {
	list.reverse();
	int carry = 0;
	ForwardList<int>::iterator last = list.end();
	for (ForwardList<int>::iterator it = list.begin(); it != list.end(); ++it) {
		int sum = *it + static_cast<int>(value % 10) + carry;
		*it = sum % 10;
		carry = sum / 10;
		value /= 10;
		last = it;
	}
	while (value > 0 || carry > 0) {
		int sum = static_cast<int>(value % 10) + carry;
		if (last == list.end()) {
			list.push_front(sum % 10);
			last = list.begin();
		}
		else last = list.insert_after(last, sum % 10);
		carry = sum / 10;
		value /= 10;
	}
	list.reverse();
}

#endif
