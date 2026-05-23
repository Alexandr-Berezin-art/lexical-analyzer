#pragma once
#include <iostream>
#include <stdexcept> // Для исключений

template<typename T>
class Queue {
private:
    int start;
    int finish;
    int n;      // Размер массива (вместимость очереди будет n-1)
    T* mem;

    // Вспомогательная функция для кольцевого сдвига индекса
    int next(int val) const {
        return (val + 1) % n;
    }

public:

    Queue(int _n = 1) {
        if (_n < 1) throw -1;
        n = _n + 1;
        start = 0;
        finish = 0;
        mem = new T[n];
    }


    Queue(const Queue& other) : n(other.n), start(other.start), finish(other.finish) {
        mem = new T[n];
        for (int i = 0; i < n; ++i) {
            mem[i] = other.mem[i];
        }
    }


    ~Queue() {
        delete[] mem;
    }

    int size() {
        return n;
    }

    Queue& operator=(const Queue& other) {
        if (this == &other) return *this; 

        T* temp = new T[other.n];
        for (int i = 0; i < other.n; ++i) {
            temp[i] = other.mem[i];
        }

        delete[] mem;

        mem = temp;
        n = other.n;
        start = other.start;
        finish = other.finish;

        return *this; 
    }

    bool is_empty() const noexcept {
        return start == finish;
    }

    bool is_full() const noexcept {
        return next(finish) == start;
    }

    T pop() {
        if (is_empty()) throw -1;

        T res = mem[start];
        start = next(start); 
        return res; 
    }

    void push(const T& elem) {
        if (is_full()) throw - 1;

        mem[finish] = elem; 
        finish = next(finish);
    }

    const T& top() const {
        if (is_empty()) throw - 1;
        return mem[start];
    }
};
