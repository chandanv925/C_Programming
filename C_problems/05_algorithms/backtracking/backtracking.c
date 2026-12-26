/*
 * Backtracking:
 * Searches a decision space by trying choices, undoing them when they fail,
 * and continuing with the remaining options. Demonstrates N-Queens constraint
 * placement and subset generation. Use it for puzzles, combinations,
 * permutations, and constraint-satisfaction problems.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static bool can_place(const int *columns, int row, int column) {
    for (int previous = 0; previous < row; previous++)
        if (columns[previous] == column ||
            abs(columns[previous] - column) == row - previous) return false;
    return true;
}

static int solve_n_queens(int *columns, int row, int size) {
    if (row == size) return 1;
    int solutions = 0;
    for (int column = 0; column < size; column++) {
        if (can_place(columns, row, column)) {
            columns[row] = column;
            solutions += solve_n_queens(columns, row + 1, size);
        }
    }
    return solutions;
}

static void generate_subsets(const int *values, size_t size, size_t index,
                             int *current, size_t current_size) {
    if (index == size) {
        printf("{");
        for (size_t i = 0; i < current_size; i++)
            printf("%s%d", i == 0 ? "" : ",", current[i]);
        printf("}\n");
        return;
    }
    generate_subsets(values, size, index + 1, current, current_size);
    current[current_size] = values[index];
    generate_subsets(values, size, index + 1, current, current_size + 1);
}

int main(void) {
    int columns[8] = {0};
    printf("8-Queens solutions=%d\n", solve_n_queens(columns, 0, 8));
    int values[] = {1, 2, 3}, current[3];
    generate_subsets(values, 3, 0, current, 0);
    return EXIT_SUCCESS;
}
