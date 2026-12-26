# C Programming Material

A structured collection of C programming examples, exercises, and reference notes.
The repository is organized as a learning path, with each source file kept
independent so it can be studied or compiled on its own.

## Learning path

| Section | Topics |
| --- | --- |
| `01_fundamentals/` | Bit operations, number theory, conversions, macros, matrix operations, and formatted I/O |
| `02_arrays/` | Array manipulation, searching, merging, rotation, and duplicate removal |
| `03_strings/` | String operations, palindromes, conversion, and substring handling |
| `04_data_structures/` | Arrays, sorting, stacks, queues, trees, heaps, graphs, hash tables, tries, sets, and sparse matrices |
| `05_algorithms/` | Searching, sorting, graph, dynamic programming, greedy, backtracking, divide-and-conquer, math, string, bit, and recursion algorithms |
| `06_reference/` | C programming questions and reference notes |

## Repository layout

```text
.
├── 01_fundamentals/
│   └── basic_problems.c
├── 02_arrays/
│   └── array_problems.c
├── 03_strings/
│   └── string_problems.c
├── 04_data_structures/
│   ├── arrays/
│   │   └── array_adt.c
│   ├── linked_lists/
│   │   ├── singly_linked_list.c
│   │   ├── circular_linked_list.c
│   │   ├── doubly_linked_list.c
│   │   └── circular_doubly_linked_list.c
│   ├── stacks/
│   │   └── array_stack.c
│   ├── queues/
│   │   ├── array_queue.c
│   │   └── deque.c
│   ├── trees/
│   │   ├── binary_search_tree.c
│   │   └── avl_tree.c
│   ├── heaps/
│   │   └── binary_heap.c
│   ├── priority_queues/
│   │   └── priority_queue.c
│   ├── hash_tables/
│   │   └── chaining_hash_table.c
│   ├── tries/
│   │   └── trie.c
│   ├── graphs/
│   │   └── adjacency_list_graph.c
│   ├── sets/
│   │   └── disjoint_set.c
│   └── matrices/
│       └── sparse_matrix.c
├── 05_algorithms/
│   ├── searching/
│   ├── sorting/
│   │   ├── array_sorting.c
│   │   └── sorting_algorithms.c
│   ├── graphs/
│   ├── dynamic_programming/
│   ├── greedy/
│   ├── backtracking/
│   ├── divide_conquer/
│   ├── math/
│   ├── strings/
│   ├── bit_manipulation/
│   └── recursion/
├── 06_reference/
│   └── programming_QA.txt
├── CMakeLists.txt
└── CONTRIBUTING.md
```

## Building

The CMake configuration builds every `.c` file as a separate executable.
Each source file contains its own `main()` function.

```sh
cmake -S . -B build
cmake --build build
```

On Windows with Visual Studio, select a configuration when building:

```sh
cmake --build build --config Debug
```

The generated executables are placed in the `build` directory.

## Adding material

Use the section that matches the topic:

- Fundamentals and language features: `01_fundamentals`
- Array exercises: `02_arrays`
- String exercises: `03_strings`
- Data structures: the matching subfolder under `04_data_structures`
- Algorithms: the matching technique folder under `05_algorithms`
- Concept questions and notes: `06_reference`

Keep examples focused, add a short comment for a non-obvious algorithm, and
use descriptive file names. See [CONTRIBUTING.md](CONTRIBUTING.md) for naming
and coding conventions.
