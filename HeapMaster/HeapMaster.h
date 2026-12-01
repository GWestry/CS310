#ifndef HEAPMASTER_H
#define HEAPMASTER_H

#include <iostream>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>

struct Task {
    int id;
    int priority;
    int arrivalTime;
    int burstTime;
    int deadline;

    void print() const {
        std::cout << "Task#" << id
                  << " pri=" << priority
                  << " arrive=" << arrivalTime
                  << " burst=" << burstTime
                  << " deadline=" << deadline;
    }
};

inline std::ostream& operator<<(std::ostream& out, const Task& task) {
    out << "Task#" << task.id;
    return out;
}

template<typename T, int MAX_SIZE = 100000, typename Compare = std::less<T>>
class HeapMaster {
private:
    T data[MAX_SIZE];
    int sz;
    Compare comp;

    int parent(int i) const { return (i - 1) / 2; }
    int left(int i) const { return 2 * i + 1; }
    int right(int i) const { return 2 * i + 2; }

    void heapifyUp(int i) {
        while (i > 0) {
            int p = parent(i);
            if (!comp(data[p], data[i])) {
                break;
            }
            std::swap(data[p], data[i]);
            i = p;
        }
    }

    void heapifyDown(int i) {
        for (;;) {
            int best = i;
            int l = left(i);
            int r = right(i);

            if (l < sz && comp(data[best], data[l])) {
                best = l;
            }
            if (r < sz && comp(data[best], data[r])) {
                best = r;
            }
            if (best == i) {
                break;
            }
            std::swap(data[i], data[best]);
            i = best;
        }
    }

public:
    HeapMaster() : sz(0), comp() {}
    explicit HeapMaster(Compare compare) : sz(0), comp(compare) {}

    bool empty() const { return sz == 0; }
    int size() const { return sz; }
    const T& top() const {
        if (sz == 0) {
            throw std::underflow_error("Heap empty");
        }
        return data[0];
    }

    void push(const T& val) {
        if (sz >= MAX_SIZE) {
            throw std::overflow_error("Heap full");
        }
        data[sz] = val;
        heapifyUp(sz++);
    }

    void pop() {
        if (sz == 0) {
            throw std::underflow_error("Heap empty");
        }
        --sz;
        data[0] = data[sz];
        if (sz > 0) {
            heapifyDown(0);
        }
    }

    void clear() { sz = 0; }

    bool decreaseKey(int index, const T& newVal) {
        if (index < 0 || index >= sz) {
            return false;
        }
        if (comp(newVal, data[index])) {
            data[index] = newVal;
            heapifyUp(index);
            return true;
        }
        return false;
    }

    bool increaseKey(int index, const T& newVal) {
        if (index < 0 || index >= sz) {
            return false;
        }
        if (comp(data[index], newVal)) {
            data[index] = newVal;
            heapifyDown(index);
            return true;
        }
        return false;
    }

    void printHeap() const {
        if (sz == 0) {
            std::cout << "(empty)\n";
            return;
        }

        int levelSize = 1;
        int nextLevel = 0;
        for (int i = 0; i < sz; ++i) {
            if (i == nextLevel) {
                if (i != 0) {
                    std::cout << '\n';
                }
                nextLevel += levelSize;
                levelSize *= 2;
            }
            std::cout << data[i] << ' ';
        }
        std::cout << '\n';
    }

    void printArray() const {
        for (int i = 0; i < sz; ++i) {
            std::cout << data[i] << (i + 1 == sz ? '\n' : ' ');
        }
    }

    void buildHeap(T arr[], int n) {
        if (n < 0 || n > MAX_SIZE) {
            throw std::invalid_argument("Invalid array size");
        }
        sz = n;
        for (int i = 0; i < n; ++i) {
            data[i] = arr[i];
        }
        for (int i = parent(n - 1); i >= 0; --i) {
            heapifyDown(i);
        }
    }
};

#include "HeapMaster.hpp"
#endif
