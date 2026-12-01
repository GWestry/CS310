#ifndef HEAPMASTER_HPP
#define HEAPMASTER_HPP

#include <algorithm>
#include <memory>
#include <sstream>
#include <string>

//functions for the HeapMaster class
template<typename T, int MAX_SIZE, typename Compare>
int HeapMaster<T, MAX_SIZE, Compare>::parent(int i) const {
    return (i - 1) / 2;
}

template<typename T, int MAX_SIZE, typename Compare>
int HeapMaster<T, MAX_SIZE, Compare>::left(int i) const {
    return 2 * i + 1;
}

template<typename T, int MAX_SIZE, typename Compare>
int HeapMaster<T, MAX_SIZE, Compare>::right(int i) const {
    return 2 * i + 2;
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::heapifyUp(int i) {
    while (i > 0) {
        const int p = parent(i);
        if (!comp(data[p], data[i])) {
            break;
        }
        std::swap(data[p], data[i]);
        i = p;
    }
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::heapifyDown(int i) {
    for (;;) {
        int best = i;
        const int l = left(i);
        const int r = right(i);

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

template<typename T, int MAX_SIZE, typename Compare>
HeapMaster<T, MAX_SIZE, Compare>::HeapMaster() : sz(0), comp() {}

template<typename T, int MAX_SIZE, typename Compare>
HeapMaster<T, MAX_SIZE, Compare>::HeapMaster(Compare compare)
    : sz(0), comp(compare) {}

template<typename T, int MAX_SIZE, typename Compare>
bool HeapMaster<T, MAX_SIZE, Compare>::empty() const {
    return sz == 0;
}

template<typename T, int MAX_SIZE, typename Compare>
int HeapMaster<T, MAX_SIZE, Compare>::size() const {
    return sz;
}

template<typename T, int MAX_SIZE, typename Compare>
const T& HeapMaster<T, MAX_SIZE, Compare>::top() const {
    if (sz == 0) {
        throw std::underflow_error("Heap empty");
    }
    return data[0];
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::push(const T& val) {
    if (sz >= MAX_SIZE) {
        throw std::overflow_error("Heap full");
    }
    data[sz] = val;
    heapifyUp(sz);
    ++sz;
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::pop() {
    if (sz == 0) {
        throw std::underflow_error("Heap empty");
    }
    if (sz == 1) {
        sz = 0;
        return;
    }
    data[0] = data[sz - 1];
    --sz;
    heapifyDown(0);
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::clear() {
    sz = 0;
}

template<typename T, int MAX_SIZE, typename Compare>
bool HeapMaster<T, MAX_SIZE, Compare>::decreaseKey(
    int index, const T& newVal) {
    if (index < 0 || index >= sz || !(newVal < data[index])) {
        return false;
    }

    data[index] = newVal;
    if (index > 0 && comp(data[parent(index)], data[index])) {
        heapifyUp(index);
    } else {
        heapifyDown(index);
    }
    return true;
}

template<typename T, int MAX_SIZE, typename Compare>
bool HeapMaster<T, MAX_SIZE, Compare>::increaseKey(
    int index, const T& newVal) {
    if (index < 0 || index >= sz || !(data[index] < newVal)) {
        return false;
    }

    data[index] = newVal;
    if (index > 0 && comp(data[parent(index)], data[index])) {
        heapifyUp(index);
    } else {
        heapifyDown(index);
    }
    return true;
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::printHeap() const {
    if (sz == 0) {
        std::cout << "(empty)\n";
        return;
    }

    std::unique_ptr<std::string[]> rendered(new std::string[sz]);
    std::size_t cellWidth = 0;
    for (int i = 0; i < sz; ++i) {
        std::ostringstream output;
        output << data[i];
        rendered[i] = output.str();
        cellWidth = std::max(cellWidth, rendered[i].size() + 2);
    }

    std::size_t leafSlots = 1;
    while (leafSlots < static_cast<std::size_t>(sz)) {
        leafSlots *= 2;
    }

    std::size_t levelStart = 0;
    std::size_t nodesOnLevel = 1;
    while (levelStart < static_cast<std::size_t>(sz)) {
        const std::size_t slotWidth = cellWidth * (leafSlots / nodesOnLevel);
        const std::size_t gap = slotWidth - cellWidth;
        std::cout << std::string(gap / 2, ' ');

        const std::size_t levelEnd =
            std::min(static_cast<std::size_t>(sz), levelStart + nodesOnLevel);
        for (std::size_t i = levelStart; i < levelEnd; ++i) {
            const std::string& value = rendered[i];
            const std::size_t padding = cellWidth - value.size();
            std::cout << std::string(padding / 2, ' ') << value
                      << std::string(padding - padding / 2, ' ');
            if (i + 1 < levelEnd) {
                std::cout << std::string(gap, ' ');
            }
        }
        std::cout << '\n';
        levelStart += nodesOnLevel;
        nodesOnLevel *= 2;
    }
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::printArray() const {
    for (int i = 0; i < sz; ++i) {
        std::cout << data[i] << (i + 1 == sz ? '\n' : ' ');
    }
    if (sz == 0) {
        std::cout << '\n';
    }
}

template<typename T, int MAX_SIZE, typename Compare>
void HeapMaster<T, MAX_SIZE, Compare>::buildHeap(T arr[], int n) {
    if (n < 0 || n > MAX_SIZE || (n > 0 && arr == nullptr)) {
        throw std::invalid_argument("Invalid array or heap size");
    }
    for (int i = 0; i < n; ++i) {
        data[i] = arr[i];
    }
    sz = n;
    for (int i = parent(n - 1); i >= 0; --i) {
        heapifyDown(i);
    }
}

template<typename T, typename Compare>
void heapSort(T arr[], int n, Compare comp) {
    if (n < 0 || (n > 0 && arr == nullptr)) {
        throw std::invalid_argument("Invalid array or size");
    }

    const auto siftDown = [comp](T values[], int heapSize, int index) {
        for (;;) {
            int best = index;
            const int l = 2 * index + 1;
            const int r = 2 * index + 2;
            if (l < heapSize && comp(values[best], values[l])) {
                best = l;
            }
            if (r < heapSize && comp(values[best], values[r])) {
                best = r;
            }
            if (best == index) {
                break;
            }
            std::swap(values[index], values[best]);
            index = best;
        }
    };

    for (int i = n / 2 - 1; i >= 0; --i) {
        siftDown(arr, n, i);
    }
    for (int end = n - 1; end > 0; --end) {
        std::swap(arr[0], arr[end]);
        siftDown(arr, end, 0);
    }
}

#endif  // HEAPMASTER_HPP
