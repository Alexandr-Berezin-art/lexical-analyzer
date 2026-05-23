#pragma once
#include <iostream>
#include "StateMachine.h"
#include "Stack.h"
#include "Queue.h"

class InfixToPostfixConverter {
private:
    Queue<Token> expression_infix;     // вход: токены инфикса
    Stack<Token> operatorStack;         // стек операторов
    Queue<std::string> postfix;        // выход: токены постфикса

    bool isLeftBracket(const Token& t) { return t.text == "("; }
    bool isRightbracket(const Token& t) { return t.text == ")"; }

    int priority(const Token& t) const {
        if (t.text == "-" && !t.is_bin) return 3;     // unary minus
        if (t.text == "^") return 3;
        if (t.text == "*" || t.text == "/") return 2;
        if (t.text == "+" || t.text == "-") return 1;
        return 0;
    }

    bool isRightAssociative(const Token& t) const {
        return (t.text == "^" || (t.text == "-" && !t.is_bin) );
    }

    void Operator(Token arg_op) {
        if (!arg_op.is_bin && arg_op.text == "-") {
            postfix.push("0");
        }

        if (!arg_op.is_bin && arg_op.text == "+") {
            return;
        }

        while (!operatorStack.is_empty()) {
            const Token& top = operatorStack.top();
            int topP = priority(top);
            int curP = priority(arg_op);

            if (
                (!isRightAssociative(arg_op) && topP >= curP) ||
                (isRightAssociative(arg_op) && topP > curP)
                )
            {
                postfix.push(operatorStack.pop().text);
            }
            else {
                break;
            }
        }
        operatorStack.push(arg_op);
    }


    // опустошение остатковв операторов в стэке.
    void flushOperatorStack() {
        while (!operatorStack.is_empty()) {
            postfix.push( operatorStack.pop().text );
        }
    }

public:
    InfixToPostfixConverter(const Queue<Token> infix)
    {
        expression_infix = infix;
        int length = expression_infix.size();
        postfix = Queue<std::string>(length);
        operatorStack = Stack<Token>(length);
        
    }

    Queue<std::string> convert() {
        while (!expression_infix.is_empty()) {
            Token t = expression_infix.pop();

            if (!t.is_op) {
                postfix.push(t.text);
                continue;
            }

            if (isLeftBracket(t)) {
                operatorStack.push(t);
            }

            else if (isRightbracket(t)) {
                while (!operatorStack.is_empty() && !isLeftBracket(operatorStack.top())) {
                    postfix.push(operatorStack.pop().text);
                }
                operatorStack.pop(); // выкинуть '('
            }
            else {
                Operator(t);
            }
        }

        flushOperatorStack();
        return postfix;
    }

    Queue<std::string> getPostfix() { return postfix; }

    std::string result() {
        Queue<std::string> _postfix = postfix;
        std::string temp;
        while (!_postfix.is_empty()) {
            temp += _postfix.pop() + " ";
        }
        return temp;
    }
};
