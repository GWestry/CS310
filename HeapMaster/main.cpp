#include "HeapMaster.h"

#include <iostream>
#include <random>

using namespace std;

struct PriorityGreater {
    bool operator()(const Task& first, const Task& second) const {
        if (first.priority != second.priority)
            return first.priority < second.priority;
        return first.arrivalTime > second.arrivalTime;
    }
};

struct EDFLess {
    bool operator()(const Task& first, const Task& second) const {
        if (first.deadline != second.deadline)
            return first.deadline > second.deadline;
        return first.arrivalTime > second.arrivalTime;
    }
};

void firstBlood() {
    cout << "\n1. First Blood\n";
    HeapMaster<int, 100> heap;
    int values[] = {45, 68, 60, 72, 50, 85, 81, 77, 55, 62, 99};

    for (int i = 0; i < 11; i++)
        heap.push(values[i]);

    heap.printArray();
}

void extractor() {
    cout << "\n2. The Extractor\n";
    HeapMaster<int, 100> heap;

    for (int i = 1; i <= 20; i++)
        heap.push(i * 7);
    for (int i = 0; i < 10; i++)
        heap.pop();

    cout << "remaining=" << heap.size() << ", root=" << heap.top() << '\n';
}

void minAndMax() {
    cout << "\n3. Min vs Max Kingdom\n";
    HeapMaster<int, 100, less<int>> maxHeap;
    HeapMaster<int, 100, greater<int>> minHeap;
    int values[] = {19, 3, 42, 7, 26};

    for (int i = 0; i < 5; i++) {
        maxHeap.push(values[i]);
        minHeap.push(values[i]);
    }

    cout << "max top=" << maxHeap.top()
         << ", min top=" << minHeap.top() << '\n';
}

void heapSortExample() {
    cout << "\n4. HeapSort Conquest\n";
    int values[] = {7, 2, 9, 1, 5, 4};
    HeapMaster<int, 20, greater<int>> heap;
    heap.buildHeap(values, 6);

    while (!heap.empty()) {
        cout << heap.top() << ' ';
        heap.pop();
    }
    cout << '\n';
}

void treeVision() {
    cout << "\n5. Tree Vision\n";
    HeapMaster<int, 100> heap;
    int values[] = {45, 68, 60, 72, 50, 85, 81, 77, 55, 62};

    heap.buildHeap(values, 10);
    heap.printHeap();
}

void priorityScheduler() {
    cout << "\n6. Task Scheduler - Priority\n";
    HeapMaster<Task, 100, PriorityGreater> scheduler;

    scheduler.push({1, 10, 0, 3, 20});
    scheduler.push({2, 30, 0, 2, 20});
    scheduler.push({3, 20, 0, 4, 20});

    while (!scheduler.empty()) {
        cout << "Task#" << scheduler.top().id << '\n';
        scheduler.pop();
    }
}

void edfScheduler() {
    cout << "\n7. Earliest Deadline First\n";
    HeapMaster<Task, 100, EDFLess> scheduler;

    scheduler.push({1, 20, 0, 3, 12});
    scheduler.push({2, 10, 0, 2, 5});
    scheduler.push({3, 30, 0, 4, 8});

    while (!scheduler.empty()) {
        cout << "Task#" << scheduler.top().id
             << " deadline=" << scheduler.top().deadline << '\n';
        scheduler.pop();
    }
}

void dynamicPriority() {
    cout << "\n8. Dynamic Priority Change\n";
    HeapMaster<Task, 100, PriorityGreater> scheduler;
    Task tasks[] = {
        {1, 10, 0, 2, 20},
        {2, 20, 0, 2, 20},
        {3, 30, 0, 2, 20}
    };

    scheduler.buildHeap(tasks, 3);
    Task changed = tasks[0];
    changed.priority = 100;
    scheduler.increaseKey(0, changed);

    cout << "new top Task#" << scheduler.top().id << '\n';
}

void buildHeapTest() {
    cout << "\n9. Build-Heap Optimization\n";
    const int SIZE = 10000;
    int values[SIZE];
    mt19937 randomGenerator(310);
    uniform_int_distribution<int> distribution(1, 1000000);

    for (int i = 0; i < SIZE; i++)
        values[i] = distribution(randomGenerator);

    HeapMaster<int, SIZE, less<int>> heap;
    heap.buildHeap(values, SIZE);
    cout << "built " << heap.size() << " elements\n";
}

struct Statistics {
    int completed;
    int misses;
};

void makeTasks(Task tasks[], int count) {
    mt19937 randomGenerator(310);
    uniform_int_distribution<int> burst(1, 10);
    uniform_int_distribution<int> priority(1, 100);

    for (int i = 0; i < count; i++) {
        int arrival = i * 2;
        int burstTime = burst(randomGenerator);
        tasks[i] = {i + 1, priority(randomGenerator), arrival,
                    burstTime, arrival + 5000};
    }
}

Statistics runEDF(Task tasks[], int count) {
    HeapMaster<Task, 1000, EDFLess> scheduler;
    Statistics result = {0, 0};
    int taskIndex = 0;

    for (int time = 0; taskIndex < count || !scheduler.empty(); time++) {
        while (taskIndex < count && tasks[taskIndex].arrivalTime <= time)
            scheduler.push(tasks[taskIndex++]);

        if (!scheduler.empty()) {
            Task current = scheduler.top();
            scheduler.pop();
            current.burstTime--;

            if (current.burstTime > 0)
                scheduler.push(current);
            else {
                result.completed++;
                if (time + 1 > current.deadline)
                    result.misses++;
            }
        }
    }

    return result;
}

Statistics runFixedPriority(Task tasks[], int count) {
    HeapMaster<Task, 1000, PriorityGreater> scheduler;
    Statistics result = {0, 0};
    int taskIndex = 0;

    for (int time = 0; taskIndex < count || !scheduler.empty(); time++) {
        while (taskIndex < count && tasks[taskIndex].arrivalTime <= time)
            scheduler.push(tasks[taskIndex++]);

        if (!scheduler.empty()) {
            Task current = scheduler.top();
            scheduler.pop();
            current.burstTime--;

            if (current.burstTime > 0)
                scheduler.push(current);
            else {
                result.completed++;
                if (time + 1 > current.deadline)
                    result.misses++;
            }
        }
    }

    return result;
}

void heapForgeChampion() {
    cout << "\n10. HeapForge Champion\n";
    const int TASK_COUNT = 1000;
    Task tasks[TASK_COUNT];
    makeTasks(tasks, TASK_COUNT);

    Statistics edf = runEDF(tasks, TASK_COUNT);
    Statistics fixed = runFixedPriority(tasks, TASK_COUNT);

    cout << "EDF: missed=" << edf.misses
         << ", completed=" << edf.completed << '\n';
    cout << "Fixed-Priority: missed=" << fixed.misses
         << ", completed=" << fixed.completed << '\n';
}

int main() {
    firstBlood();
    extractor();
    minAndMax();
    heapSortExample();
    treeVision();
    priorityScheduler();
    edfScheduler();
    dynamicPriority();
    buildHeapTest();
    heapForgeChampion();

    cout << "\nHeapMaster lab - all challenges executed\n";
    return 0;
}
