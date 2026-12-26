/*
 * Sparse Matrix:
 * Stores only non-zero entries as (row, column, value) triples instead of
 * allocating a full two-dimensional array. Supports set/get and transpose.
 * Use it for large matrices with few non-zero values, such as graph adjacency,
 * scientific data, and sparse machine-learning inputs.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int column;
    int value;
} Entry;

typedef struct {
    Entry *entries;
    int rows;
    int columns;
    int count;
    int capacity;
} SparseMatrix;

static SparseMatrix sparse_create(int rows, int columns, int capacity) {
    SparseMatrix matrix = {malloc((size_t)capacity * sizeof(*matrix.entries)),
                           rows, columns, 0, capacity};
    if (rows < 0 || columns < 0 || capacity <= 0 || matrix.entries == NULL) {
        free(matrix.entries);
        matrix.entries = NULL;
        matrix.rows = matrix.columns = matrix.capacity = 0;
    }
    return matrix;
}

static int sparse_set(SparseMatrix *matrix, int row, int column, int value) {
    if (row < 0 || column < 0 || row >= matrix->rows ||
        column >= matrix->columns || value == 0) return 0;
    if (matrix->count == matrix->capacity) return 0;
    matrix->entries[matrix->count++] = (Entry){row, column, value};
    return 1;
}

static int sparse_get(const SparseMatrix *matrix, int row, int column) {
    for (int i = 0; i < matrix->count; i++)
        if (matrix->entries[i].row == row &&
            matrix->entries[i].column == column)
            return matrix->entries[i].value;
    return 0;
}

static SparseMatrix sparse_transpose(const SparseMatrix *matrix) {
    SparseMatrix transpose = sparse_create(matrix->columns, matrix->rows,
                                            matrix->capacity);
    if (transpose.entries == NULL) return transpose;
    for (int i = 0; i < matrix->count; i++) {
        transpose.entries[transpose.count++] =
            (Entry){matrix->entries[i].column,
                    matrix->entries[i].row,
                    matrix->entries[i].value};
    }
    return transpose;
}

static void sparse_destroy(SparseMatrix *matrix) {
    free(matrix->entries);
    matrix->entries = NULL;
    matrix->rows = matrix->columns = matrix->count = matrix->capacity = 0;
}

int main(void) {
    SparseMatrix matrix = sparse_create(4, 5, 5);
    if (matrix.entries == NULL) return EXIT_FAILURE;

    sparse_set(&matrix, 0, 2, 7);
    sparse_set(&matrix, 1, 4, 9);
    sparse_set(&matrix, 3, 1, 5);

    SparseMatrix transpose = sparse_transpose(&matrix);
    if (transpose.entries == NULL) {
        sparse_destroy(&matrix);
        return EXIT_FAILURE;
    }

    printf("transpose[2][0] = %d\n", sparse_get(&transpose, 2, 0));
    printf("transpose[4][1] = %d\n", sparse_get(&transpose, 4, 1));

    sparse_destroy(&transpose);
    sparse_destroy(&matrix);
    return EXIT_SUCCESS;
}
