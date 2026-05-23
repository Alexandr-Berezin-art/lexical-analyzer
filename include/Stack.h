#pragma once
#include <iostream>

template<typename T>
class Stack {
private:
    int curr;
    int n;
    T* mem;

public:
    Stack(int _n = 1) : n(_n), curr(-1) {
        if (n <= 0) throw - 1;
        mem = new T[n];
    }

    Stack(const Stack& other) : n(other.n), curr(other.curr) {
        mem = new T[n];
        for (int i = 0; i <= curr; i++) {
            mem[i] = other.mem[i];
        }
    }

    int size() {
        return n;
    }
    ~Stack() { delete[] mem; }

    // Оператор присваивания
    Stack& operator=(const Stack& other) {
        if (this == &other) return *this;

        T* new_mem = new T[other.n];


        for (int i = 0; i <= other.curr; i++) {
            new_mem[i] = other.mem[i];
        }

        delete[] mem;
        mem = new_mem;
        n = other.n;
        curr = other.curr;

        return *this;
    }

    // Методы проверки состояния (добавлен const)
    bool is_empty() const noexcept {
        return curr == -1;
    }

    bool is_full() const noexcept {
        return curr == n - 1;
    }

    T pop() {
        if (is_empty()) throw - 1;
        return mem[curr--];
    }

    void push(const T& elem) {
        if (is_full()) throw - 1;
        mem[++curr] = elem;
    }

    const T& at_top() const {
        if (is_empty()) throw - 1;
        return mem[curr];
    }

    const T& top() const {
        return mem[curr];
    }
};
