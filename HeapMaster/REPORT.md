# HeapMaster Report

## Implementation

HeapMaster is a fixed-size template heap. The comparator determines the root:
`std::less<T>` creates a max-heap, while `std::greater<T>` creates a min-heap.
Push is O(log n), pop is O(log n), and buildHeap is O(n).

## Scheduling Comparison

EDF (earliest deadline first) and fixed-priority scheduling were simulated for
1,000 tasks with burst and arrival randomness. EDF compares deadlines, and
fixed priority compares the `priority` field.

EDF generally misses fewer deadlines because it prioritizes urgency. Fixed
priority may leave low-priority work waiting and misses the deadlines of tasks
that arrived behind higher-priority work. The exact counts are printed by
`main.cpp` when the program is run.
