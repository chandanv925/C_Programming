# Algorithms

This section contains focused, runnable C implementations organized by
problem-solving technique. Every source file contains a `main()` demo and can
be built independently by the repository CMake configuration.

## Algorithm catalog

| Algorithm | Folder | Best use case |
| --- | --- | --- |
| Linear search | `searching` | Small or unsorted collections |
| Binary search | `searching` | Fast lookup in sorted arrays |
| Bubble sort | `sorting` | Teaching and very small arrays |
| Selection sort | `sorting` | Small arrays when minimizing swaps matters |
| Insertion sort | `sorting` | Small or nearly sorted arrays |
| Merge sort | `sorting` | Stable, predictable O(n log n) sorting |
| Quick sort | `sorting` | Fast general-purpose in-place sorting |
| Heap sort | `sorting` | O(n log n) sorting with constant extra space |
| Array sorting demo | `sorting` | Learning-oriented bubble, selection, and merge sort |
| Breadth-first search | `graphs` | Shortest unweighted paths and level traversal |
| Depth-first search | `graphs` | Connectivity, cycles, and path exploration |
| Dijkstra's algorithm | `graphs` | Shortest paths with non-negative weights |
| Bellman-Ford | `graphs` | Shortest paths with negative weights |
| Fibonacci DP | `dynamic_programming` | Overlapping subproblems and memoization |
| Longest common subsequence | `dynamic_programming` | Sequence similarity and diffing |
| 0/1 knapsack | `dynamic_programming` | Optimal selection with a capacity constraint |
| Longest increasing subsequence | `dynamic_programming` | Ordered subsequence optimization |
| Activity selection | `greedy` | Maximum compatible interval selection |
| Fractional knapsack | `greedy` | Maximizing value when items can be divided |
| N-Queens | `backtracking` | Constraint-satisfaction placement problems |
| Subset generation | `backtracking` | Enumerating combinations and subsets |
| Merge divide-and-conquer | `divide_conquer` | Recursive splitting and merging |
| Binary exponentiation | `math` | Fast integer powers |
| Euclidean GCD | `math` | Greatest common divisor and modular arithmetic |
| Sieve of Eratosthenes | `math` | Finding many primes in a range |
| KMP string search | `strings` | Fast substring matching with repeated prefixes |
| Rabin-Karp | `strings` | Multiple substring searches using hashing |
| Bit count | `bit_manipulation` | Population count and binary analysis |
| Power-of-two test | `bit_manipulation` | Fast binary checks |
| Factorial recursion | `recursion` | Recursive numeric computation |
| Tower of Hanoi | `recursion` | Understanding recursive state transfer |

## Folder layout

```text
05_algorithms/
├── searching/
├── sorting/
├── graphs/
├── dynamic_programming/
├── greedy/
├── backtracking/
├── divide_conquer/
├── math/
├── strings/
├── bit_manipulation/
└── recursion/
```

## Adding an algorithm

Create one focused source file in the matching category. Include:

- A short comment describing the problem and complexity.
- A reusable function without hard-coded input.
- A small `main()` demonstration.
- A row in the catalog above with a practical use case.
