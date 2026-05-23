#pragma once
#include "Bracket_Liquid.h"
#include "StateMachine.h"
#include "Queue.h"


class Analys {
	Bracket_Liquid chek;
	StateMachine machine;

public:
	int validate(std::string str) {
		int res = chek.validate(str);
		if (res) {
			std::cout << "error index" << res << std::endl;
			return res;
		}
		int res1 = machine.validate(str);
		if (res1) {
			std::cout << "error index" << res1 << std::endl;
			return res1;
		}
		return 0;
	}

	Queue<Token> getTokens() {
		Stack<Token> stack_res = machine.getLexems();
		int n = stack_res.size();

		Stack<Token> stack_res_reverse(n);
		while (!stack_res.is_empty()) stack_res_reverse.push(stack_res.pop());

		Queue<Token> result(n);
		while (!stack_res_reverse.is_empty()) result.push(stack_res_reverse.pop());
		return result;
	}

};