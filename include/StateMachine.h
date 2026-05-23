#pragma once
#include <iostream>
#include <string>
#include "Queue.h"
#include "Stack.h"

struct Token {
    std::string text;
    int index;
    bool is_op;
    bool is_bin;
};


class StateMachine {
private:
    Stack<Token> Lexems;

public:
    Stack<Token> getLexems() {
        return Lexems;
    }

    enum class State {
        ExpectSign = 0, // Ожидаем первый унарный знак или цифру
        InInt = 1, // Ожидаем цифру после унарного знака или оператора
        InOP = 2, // Сканируем число
        Error = 3
    };

    enum class CharClass {
        Digit = 0,
        Bin_Op = 1,
        Un_Op = 2,
        LBracket = 3,
        RBracket = 4,
        Other = 5,
    };

    using Action = void(*)(char, int, Stack<Token>&);


    // Основной публичный интерфейс
    int validate(const std::string& s) {
        len_string = s.size();
        Lexems = Stack<Token>(len_string + 1);
        State st = State::ExpectSign;
        State next_st;
        int i = 0;
        for (char ch : s) {
            i++;
            if (ch == ' ')
                continue;
            CharClass cc = classify(ch);
            if (cc == CharClass::Other) 
                return i;
            next_st = STATE[to_index(st)][to_index(cc)];

            if (next_st == State::Error)
                return i;

            Action f = TRANS[to_index(st)][to_index(cc)];
            if (!f) return i;
            f(ch, i, Lexems);
            st = next_st;
        }
        if(st == State::InInt || st == State::ExpectSign) return 0;
        return i;
    }

private:
    
    int len_string;
    static constexpr int to_index(State s) { return static_cast<int>(s); }
    static constexpr int to_index(CharClass c) { return static_cast<int>(c); }

    // Классификация символов
    static CharClass classify(char ch) {
        if (ch >= '0' && ch <= '9') return CharClass::Digit;
        if (ch == '*' || ch == '/' || ch == '^') return CharClass::Bin_Op;
        if (ch == '+' || ch == '-') return CharClass::Un_Op;
        if (ch == '(') return CharClass::LBracket;
        if(ch == ')') return CharClass::RBracket;
        return CharClass::Other;
    }

    // Таблица состояний [State][CharClass]
    static State STATE[3][5];


    static void start_make_int(char c, int index, Stack<Token>& lex)
    {
        Token number;
        number.text = c;
        number.index = index;
        number.is_bin = false;
        number.is_op = false;
        lex.push(number);
    }
    static void make_bin_op(char c, int index, Stack<Token>& lex)
    {
        Token op;
        op.text = c;
        op.index = index;
        op.is_op = true;
        op.is_bin = true;
        lex.push(op);
    }

    static void make_un_op(char c, int index, Stack<Token>& lex)
    {
        Token op;
        op.text = c;
        op.index = index;
        op.is_op = true;
        op.is_bin = false;
        lex.push(op);
    }

    static void continue_make_int(char c, int, Stack<Token>& lex)
    {
        Token number = lex.pop();
        number.text += c;
        lex.push(number);
    }

    static void make_bracket(char c, int index, Stack<Token>& lex)
    {
        Token bracket;
        bracket.text = c;
        bracket.index = index;
        bracket.is_op = true;
        bracket.is_bin = false;
        lex.push(bracket);
    }


    // Таблица переходов [State][CharClass]
    static Action TRANS[3][5];
};


StateMachine::State StateMachine::STATE[3][5] = {
    //[0-9] [/^*] [+-] [(] [)] [other]

    // State::ExpectSign
    {State::InInt, State::InOP, State::InOP, State::ExpectSign, State::Error},

    // State::InInt
    {State::InInt, State::InOP, State::InOP, State::InOP, State::InInt },

    // State::InOP
    {State::InInt, State::Error, State::Error, State::ExpectSign, State::Error}
};

StateMachine::Action StateMachine::TRANS[3][5] = {
    //[0-9] [/^*] [+-] [(] [)] [other]

    // State::ExpectSign
    { start_make_int, make_bin_op, make_un_op, make_bracket, nullptr },
    // State::InInt
    { continue_make_int, make_bin_op, make_bin_op, make_bracket, make_bracket },
    // State::InOp
    { start_make_int,  nullptr, nullptr, make_bracket, nullptr }   
};