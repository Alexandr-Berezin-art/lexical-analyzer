#pragma once
#include <iostream>
#include "stack.h"


class Bracket_Liquid {
private:
	Stack<int> stack;
	int index_bracket_error;
	int length;
public:
	int validate(const std::string& s) {
		index_bracket_error = 0;
		length = s.size();
		stack = Stack<int>(length / 2 + 1);
		for (int i = 0; i < length; i++, index_bracket_error++) {
			if (s[i] == '(') {
				if (stack.is_full()) {
					return index_bracket_error;
				}
				else {
					stack.push(i);
				}
			}

			if (s[i] == ')') {
				if (stack.is_empty()) {
					return index_bracket_error;
				}
				else {
					stack.pop();
				}
			}
		}
		if(stack.is_empty()) return 0;
		return index_bracket_error;
	}
};