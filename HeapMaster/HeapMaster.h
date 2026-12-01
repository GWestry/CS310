#ifndef HEAPMASTER_H
#define HEAPMASTER_H

#include <cstddef>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <utility>

//Task struct and HeapMaster class template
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

    bool operator<(const Task& other) const {
        return priority < other.priority;
    }
};

inline std::ostream& operator<<(std::ostream& out, const Task& task) {
    out << "Task#" << task.id;
    return out;
}

template<typename T, int MAX_SIZE = 100000, typename Compare = std::less<T>>
class HeapMaster {
    static_assert(MAX_SIZE > 0, "MAX_SIZE must be positive");

private:
    T data[MAX_SIZE];
    int sz;
    Compare comp;

    int parent(int i) const;
    int left(int i) const;
    int right(int i) const;
    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    HeapMaster();
    explicit HeapMaster(Compare compare);

    bool empty() const;
    int size() const;
    const T& top() const;

    void push(const T& val);
    void pop();
    void clear();

    bool decreaseKey(int index, const T& newVal);
    bool increaseKey(int index, const T& newVal);

    void printHeap() const;
    void printArray() const;
    void buildHeap(T arr[], int n);
};

template<typename T, typename Compare = std::less<T>>
void heapSort(T arr[], int n, Compare comp = Compare());

#include "HeapMaster.hpp"
#endif  // HEAPMASTER_H
