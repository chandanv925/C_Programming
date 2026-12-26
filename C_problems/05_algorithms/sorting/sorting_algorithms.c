/*
 * Sorting Algorithms:
 * Demonstrates bubble, selection, insertion, merge, quick, and heap sort.
 * The examples compare simple O(n^2) teaching sorts with O(n log n) sorts,
 * including stable merge sort and in-place quick/heap sort. Use this file to
 * understand tradeoffs between speed, memory, stability, and simplicity.
 */
#include <stdio.h>
#include <stdlib.h>

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* O(n^2): simple teaching sort. */
void bubble_sort(int *array, size_t size) {
    for (size_t i = 0; i < size; i++)
        for (size_t j = 0; j + 1 < size - i; j++)
            if (array[j] > array[j + 1]) swap(&array[j], &array[j + 1]);
}

/* O(n^2): minimizes data movement. */
void selection_sort(int *array, size_t size) {
    for (size_t i = 0; i + 1 < size; i++) {
        size_t minimum = i;
        for (size_t j = i + 1; j < size; j++)
            if (array[j] < array[minimum]) minimum = j;
        if (minimum != i) swap(&array[i], &array[minimum]);
    }
}

/* O(n^2), O(n) for nearly sorted input. */
void insertion_sort(int *array, size_t size) {
    for (size_t i = 1; i < size; i++) {
        int value = array[i];
        size_t j = i;
        while (j > 0 && array[j - 1] > value) {
            array[j] = array[j - 1];
            j--;
        }
        array[j] = value;
    }
}

static void merge(int *array, int *temporary, size_t low, size_t mid, size_t high) {
    size_t i = low, j = mid, k = low;
    while (i < mid && j < high)
        temporary[k++] = array[i] <= array[j] ? array[i++] : array[j++];
    while (i < mid) temporary[k++] = array[i++];
    while (j < high) temporary[k++] = array[j++];
    for (k = low; k < high; k++) array[k] = temporary[k];
}

static void merge_sort_range(int *array, int *temporary, size_t low, size_t high) {
    if (high - low < 2) return;
    size_t mid = low + (high - low) / 2;
    merge_sort_range(array, temporary, low, mid);
    merge_sort_range(array, temporary, mid, high);
    merge(array, temporary, low, mid, high);
}

/* O(n log n), stable, uses O(n) extra memory. */
void merge_sort(int *array, size_t size) {
    int *temporary = malloc(size * sizeof(*temporary));
    if (temporary == NULL) return;
    merge_sort_range(array, temporary, 0, size);
    free(temporary);
}

static size_t partition(int *array, size_t low, size_t high) {
    int pivot = array[high - 1];
    size_t i = low;
    for (size_t j = low; j + 1 < high; j++)
        if (array[j] <= pivot) swap(&array[i++], &array[j]);
    swap(&array[i], &array[high - 1]);
    return i;
}

static void quick_sort_range(int *array, size_t low, size_t high) {
    if (high - low < 2) return;
    size_t pivot = partition(array, low, high);
    quick_sort_range(array, low, pivot);
    quick_sort_range(array, pivot + 1, high);
}

/* O(n log n) average, O(n^2) worst, in-place. */
void quick_sort(int *array, size_t size) {
    quick_sort_range(array, 0, size);
}

static void sift_down(int *array, size_t size, size_t root) {
    while (root * 2 + 1 < size) {
        size_t child = root * 2 + 1;
        if (child + 1 < size && array[child + 1] > array[child]) child++;
        if (array[root] >= array[child]) break;
        swap(&array[root], &array[child]);
        root = child;
    }
}

/* O(n log n), in-place, no recursion stack dependency. */
void heap_sort(int *array, size_t size) {
    for (size_t i = size / 2; i > 0; i--) sift_down(array, size, i - 1);
    for (size_t end = size; end > 1; end--) {
        swap(&array[0], &array[end - 1]);
        sift_down(array, end - 1, 0);
    }
}

static void print_array(const int *array, size_t size) {
    for (size_t i = 0; i < size; i++) printf("%d ", array[i]);
    putchar('\n');
}

int main(void) {
    int values[] = {9, 3, 7, 1, 5, 2, 8};
    size_t size = sizeof(values) / sizeof(values[0]);
    int copy[7];

    for (size_t i = 0; i < size; i++) copy[i] = values[i];
    bubble_sort(copy, size); print_array(copy, size);
    for (size_t i = 0; i < size; i++) copy[i] = values[i];
    selection_sort(copy, size); print_array(copy, size);
    for (size_t i = 0; i < size; i++) copy[i] = values[i];
    insertion_sort(copy, size); print_array(copy, size);
    for (size_t i = 0; i < size; i++) copy[i] = values[i];
    merge_sort(copy, size); print_array(copy, size);
    for (size_t i = 0; i < size; i++) copy[i] = values[i];
    quick_sort(copy, size); print_array(copy, size);
    for (size_t i = 0; i < size; i++) copy[i] = values[i];
    heap_sort(copy, size); print_array(copy, size);
    return EXIT_SUCCESS;
}
