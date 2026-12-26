# Contributing to this C material

## File organization

Place new material in the most specific existing section:

- `01_fundamentals/` for C language fundamentals and general problems
- `02_arrays/` for array exercises
- `03_strings/` for string exercises
- `04_data_structures/arrays/` for array-based structures and sorting
- `04_data_structures/linked_lists/` for linked-list variants
- `04_data_structures/stacks/` for stack implementations
- `04_data_structures/queues/` for queues and deques
- `04_data_structures/trees/` for binary search trees and balanced trees
- `04_data_structures/heaps/` for heap implementations
- `04_data_structures/priority_queues/` for priority queue implementations
- `04_data_structures/hash_tables/` for hash table implementations
- `04_data_structures/tries/` for string-prefix structures
- `04_data_structures/graphs/` for graph representations and algorithms
- `04_data_structures/sets/` for set and union-find implementations
- `04_data_structures/matrices/` for matrix-specific structures
- `05_algorithms/searching/` for search algorithms
- `05_algorithms/sorting/` for sorting algorithms
- `05_algorithms/graphs/` for graph algorithms
- `05_algorithms/dynamic_programming/` for memoization and tabulation
- `05_algorithms/greedy/` for greedy algorithms
- `05_algorithms/backtracking/` for constraint search algorithms
- `05_algorithms/divide_conquer/` for divide-and-conquer algorithms
- `05_algorithms/math/` for numeric algorithms
- `05_algorithms/strings/` for text and pattern algorithms
- `05_algorithms/bit_manipulation/` for bitwise algorithms
- `05_algorithms/recursion/` for recursive algorithms
- `06_reference/` for notes and interview/reference material

Create a new numbered top-level section only when a topic cannot fit the
existing sections.

## Naming

- Use lowercase snake_case for source files.
- Use descriptive names such as `binary_search.c` or `stack.c`.
- Keep one focused topic per file.
- If a file contains a `main()` function, make it a runnable example.

## Code style

- Use C11 features when they improve clarity.
- Prefer descriptive function and variable names.
- Keep functions small and focused.
- Add comments only when the algorithm or intent is not self-explanatory.
- Handle invalid input and allocation failure explicitly.
- Avoid global state unless it is required by the example.

## Validation

Run the CMake build before submitting changes:

```sh
cmake -S . -B build
cmake --build build
```

If a source file is intentionally not standalone, document its expected
integration and add it to the CMake configuration as appropriate.
