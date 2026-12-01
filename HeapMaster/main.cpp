#include "HeapMaster.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

struct PriorityCompare {
    bool operator()(const Task& a, const Task& b) const {
        return a.priority == b.priority
            ? a.arrivalTime > b.arrivalTime
            : a.priority < b.priority;
    }
};

struct DeadlineCompare {
    bool operator()(const Task& a, const Task& b) const {
        return a.deadline == b.deadline
            ? a.arrivalTime > b.arrivalTime
            : a.deadline > b.deadline;
    }
};

struct SRTFTask {
    int id;
    int remaining;
    int arrival;

    bool operator<(const SRTFTask& other) const {
        return remaining < other.remaining;
    }
};

struct SRTFCompare {
    bool operator()(const SRTFTask& a, const SRTFTask& b) const {
        return a.remaining > b.remaining;
    }
};

struct ScheduleStats {
    int completed;
    int missed;
    long long totalWait;
};

void challenge1() {
    std::cout << "\n1. First Blood - max heap\n";
    HeapMaster<int, 100> heap;
    const int values[] = {7, 2, 19, 4, 12, 1, 16, 8, 3, 11,
                          5, 20, 6, 14, 9, 18, 10, 13, 15, 17};
    for (int value : values) {
        heap.push(value);
    }
    heap.printArray();
}

void challenge2() {
    std::cout << "\n2. The Extractor - pop the ten largest values\n";
    HeapMaster<int, 100> heap;
    for (int value = 1; value <= 20; ++value) {
        heap.push(value);
    }
    for (int i = 0; i < 10; ++i) {
        std::cout << heap.top() << ' ';
        heap.pop();
    }
    std::cout << "\nremaining=" << heap.size() << '\n';
}

void challenge3() {
    std::cout << "\n3. Min and max heaps\n";
    HeapMaster<int, 100> maxHeap;
    HeapMaster<int, 100, std::greater<int>> minHeap;
    const int values[] = {19, 3, 42, 7, 26};
    for (int value : values) {
        maxHeap.push(value);
        minHeap.push(value);
    }
    std::cout << "max=" << maxHeap.top() << ", min=" << minHeap.top() << '\n';
}

void challenge4() {
    std::cout << "\n4. Heap sort - ascending and descending\n";
    int ascending[] = {7, 2, 9, 1, 5, 4};
    int descending[] = {7, 2, 9, 1, 5, 4};
    heapSort(ascending, 6);
    heapSort(descending, 6, std::greater<int>());
    std::cout << "ascending:  ";
    for (int value : ascending) {
        std::cout << value << ' ';
    }
    std::cout << "\ndescending: ";
    for (int value : descending) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

void challenge5() {
    std::cout << "\n5. Tree Vision - heap printed by level\n";
    HeapMaster<int, 100> heap;
    int values[] = {45, 68, 60, 72, 50, 85, 81, 77,
                    55, 62, 99, 48, 40, 30, 20};
    heap.buildHeap(values, 15);
    heap.printHeap();
}

void challenge6() {
    std::cout << "\n6. Priority scheduler - 100 tasks\n";
    HeapMaster<Task, 100, PriorityCompare> heap;
    std::mt19937 random(310);
    std::uniform_int_distribution<int> priority(1, 100);
    for (int i = 0; i < 100; ++i) {
        heap.push({i + 1, priority(random), i, 1, 1000});
    }
    int previousPriority = 101;
    for (int i = 0; i < 100; ++i) {
        Task task = heap.top();
        if (task.priority > previousPriority) {
            throw std::runtime_error("Priority order check failed");
        }
        previousPriority = task.priority;
        if (i < 5) {
            std::cout << "Task#" << task.id << " (priority "
                      << task.priority << ") ";
        }
        heap.pop();
    }
    std::cout << "\nall 100 tasks came out in priority order\n";
}

void challenge7() {
    std::cout << "\n7. Earliest deadline first\n";
    HeapMaster<Task, 100, DeadlineCompare> heap;
    heap.push({1, 20, 0, 3, 12});
    heap.push({2, 10, 0, 2, 5});
    heap.push({3, 30, 0, 4, 8});
    while (!heap.empty()) {
        std::cout << "Task#" << heap.top().id
                  << " deadline=" << heap.top().deadline << '\n';
        heap.pop();
    }
}

void challenge8() {
    std::cout << "\n8. SRTF - change the running task's remaining time\n";
    HeapMaster<SRTFTask, 100, SRTFCompare> heap;
    const SRTFTask tasks[] = {{1, 8, 0}, {2, 4, 1}, {3, 2, 2}};
    int nextTask = 0;
    int time = 0;
    while (nextTask < 3 || !heap.empty()) {
        while (nextTask < 3 && tasks[nextTask].arrival <= time) {
            heap.push(tasks[nextTask++]);
        }
        if (heap.empty()) {
            ++time;
            continue;
        }
        SRTFTask running = heap.top();
        std::cout << "time " << time << ": Task#" << running.id
                  << " remaining=" << running.remaining << '\n';
        if (running.remaining == 1) {
            heap.pop();
        } else {
            --running.remaining;
            if (!heap.decreaseKey(0, running)) {
                throw std::runtime_error("SRTF decreaseKey failed");
            }
        }
        ++time;
    }
}

void challenge9() {
    std::cout << "\n9. Build-heap timing - one million values\n";
    const int count = 1000000;
    static int values[count];
    for (int i = 0; i < count; ++i) {
        values[i] = i;
    }

    static HeapMaster<int, count> builtHeap;
    static HeapMaster<int, count> pushedHeap;

    const auto buildStart = std::chrono::steady_clock::now();
    builtHeap.buildHeap(values, count);
    const auto buildEnd = std::chrono::steady_clock::now();

    const auto pushStart = std::chrono::steady_clock::now();
    for (int i = 0; i < count; ++i) {
        pushedHeap.push(values[i]);
    }
    const auto pushEnd = std::chrono::steady_clock::now();

    const double buildMs =
        std::chrono::duration<double, std::milli>(buildEnd - buildStart).count();
    const double pushMs =
        std::chrono::duration<double, std::milli>(pushEnd - pushStart).count();
    std::cout << std::fixed << std::setprecision(2)
              << "buildHeap: " << buildMs << " ms\n"
              << "n pushes:  " << pushMs << " ms\n"
              << "speedup:   " << pushMs / buildMs << "x\n";
}

void makeTasks(Task tasks[], int count) {
    std::mt19937 random(310);
    std::uniform_int_distribution<int> burst(1, 10);
    std::uniform_int_distribution<int> priority(1, 100);
    for (int i = 0; i < count; ++i) {
        int arrival = i * 2;
        tasks[i] = {i + 1, priority(random), arrival, burst(random),
                    arrival + 5000};
    }
}

template<typename Compare>
ScheduleStats simulate(const Task tasks[], int count, Compare compare,
                       const char* name) {
    HeapMaster<Task, 1000, Compare> heap(compare);
    ScheduleStats stats = {0, 0, 0};
    int nextTask = 0;
    int time = 0;
    int lastTask = -1;
    int segmentStart = 0;
    int segmentsOnLine = 0;

    std::cout << name << " Gantt intervals ([start,end)):\n";
    while (nextTask < count || !heap.empty()) {
        while (nextTask < count && tasks[nextTask].arrivalTime <= time) {
            heap.push(tasks[nextTask++]);
        }

        int runningId = 0;
        if (!heap.empty()) {
            Task running = heap.top();
            heap.pop();
            runningId = running.id;
            --running.burstTime;
            if (running.burstTime > 0) {
                heap.push(running);
            } else {
                ++stats.completed;
                if (time + 1 > running.deadline) {
                    ++stats.missed;
                }
                const Task& original = tasks[running.id - 1];
                stats.totalWait += time + 1 - original.arrivalTime -
                                   original.burstTime;
            }
        }

        if (lastTask == -1) {
            lastTask = runningId;
            segmentStart = time;
        } else if (lastTask != runningId) {
            std::cout << '[' << segmentStart << ',' << time << ") ";
            if (lastTask == 0) {
                std::cout << "idle ";
            } else {
                std::cout << 'T' << lastTask << ' ';
            }
            if (++segmentsOnLine == 6) {
                std::cout << '\n';
                segmentsOnLine = 0;
            }
            segmentStart = time;
            lastTask = runningId;
        }
        ++time;
    }

    std::cout << '[' << segmentStart << ',' << time << ") ";
    if (lastTask == 0) {
        std::cout << "idle";
    } else {
        std::cout << 'T' << lastTask;
    }
    std::cout << "\n";
    return stats;
}

void challenge10() {
    std::cout << "\n10. EDF vs fixed-priority scheduling\n";
    const int count = 1000;
    Task tasks[count];
    makeTasks(tasks, count);

    ScheduleStats edf = simulate(tasks, count, DeadlineCompare(), "EDF");
    ScheduleStats fixed =
        simulate(tasks, count, PriorityCompare(), "Fixed priority");

    std::cout << "EDF: completed=" << edf.completed
              << ", missed deadlines=" << edf.missed
              << ", average wait="
              << static_cast<double>(edf.totalWait) / edf.completed << '\n';
    std::cout << "Fixed priority: completed=" << fixed.completed
              << ", missed deadlines=" << fixed.missed
              << ", average wait="
              << static_cast<double>(fixed.totalWait) / fixed.completed << '\n';
}

//running each of the challenges for the assignment
int main() {
    challenge1();
    challenge2();
    challenge3();
    challenge4();
    challenge5();
    challenge6();
    challenge7();
    challenge8();
    challenge9();
    challenge10();
    return 0;
}
