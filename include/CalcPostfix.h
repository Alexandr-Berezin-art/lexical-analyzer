#pragma once
#include "InfixToPostfixConverter.h"


class CalcPostfix {
private:
	Queue<std::string> postfix;
	Stack<double> operands;

	double operation(double op1, double op2, std::string action) {
		if(action == "/") return op1 / op2;
		if (action == "*") return op1 * op2;
		if (action == "+") return op1 + op2;
		if (action == "-") return op1 - op2;
		if (action == "^") return std::pow(op1, op2);
	}

	bool is_op(std::string text) {
		if (text == "*" || text == "/" || text == "^" || text == "+" || text == "-") return true;
		return false;
	}

public:

	double validate(Queue<std::string> _postfix) {
		postfix = _postfix;
		operands = Stack<double>(postfix.size());

		std::string tmp;
		while (!postfix.is_empty()) {
			tmp = postfix.pop();
			if (!is_op(tmp)) {
				operands.push(std::stod(tmp));
				continue;
			}

			double op_right = operands.pop();
			double op_left = operands.pop();

			if (tmp == "/" && !op_right) {
				std::cout << "divizion by zero " << std::endl;
				throw - 1;
			}

			double res = operation(op_left, op_right, tmp);
			operands.push(res);
		}
		return operands.pop();
	}
};