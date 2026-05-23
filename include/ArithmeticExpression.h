#pragma once
#include "Analys.h"
#include "Queue.h"
#include "InfixToPostfixConverter.h"
#include "CalcPostfix.h"

class ArithmeticExpression {
private:
    std::string expression_;
    std::string postfix_; // строковое представление постфикса (если нужно)
    Queue<std::string> postfixQueue;
    double result;

public:
    ArithmeticExpression(const std::string& expr) {
        expression_ = expr;
        postfix_.clear();
        if (!fullCheck()) throw - 1;
        result = evaluate();
    }
    void new_expression(const std::string& expr) {
        expression_ = expr;
        postfix_.clear();
        if (!fullCheck()) throw - 1;
        result = evaluate();
    }
    const std::string& getExpression() const { return expression_; }
    const std::string& getPostfixString() const { return postfix_; }
    void print_Expression_from_Tree() const 
    { 
        CalcPostfix calc;
        calc.print(postfixQueue);
        std::cout << std::endl;
    }

    const double& getResult() const { return result; }

    bool fullCheck() const {
        Analys a;
        return a.validate(expression_) == 0;
    }

    double evaluate() {
        if (expression_.empty()) {
            throw -1;
        }

        Analys a;
        const int err = a.validate(expression_);
        if (err != 0) {
            throw -1;
        }

        Queue<Token> infix = a.getTokens();
        InfixToPostfixConverter conv(infix);
        postfixQueue = conv.convert();
        postfix_ = conv.result();

        CalcPostfix calc;
        return calc.validate(postfixQueue);
    }

};
