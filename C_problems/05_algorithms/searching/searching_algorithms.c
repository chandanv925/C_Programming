/*
 * Searching Algorithms:
 * Linear search scans every element and works on unsorted data. Binary search
 * repeatedly halves a sorted array for faster lookup. This file demonstrates
 * both methods and shows when each one is appropriate.
 */
#include <stdio.h>
#include <stdlib.h>

/* O(n): works for sorted or unsorted arrays. */
int linear_search(const int *array, size_t size, int target) {
    for (size_t i = 0; i < size; i++)
        if (array[i] == target) return (int)i;
    return -1;
}

/* O(log n): requires a sorted array. */
int binary_search(const int *array, size_t size, int target) {
    size_t low = 0, high = size;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (array[mid] < target) low = mid + 1;
        else high = mid;
    }
    return low < size && array[low] == target ? (int)low : -1;
}

int main(void) {
    int values[] = {2, 5, 8, 12, 16, 23, 38};
    size_t size = sizeof(values) / sizeof(values[0]);
    printf("linear 23: %d\n", linear_search(values, size, 23));
    printf("binary 23: %d\n", binary_search(values, size, 23));
    printf("binary 9: %d\n", binary_search(values, size, 9));
    return EXIT_SUCCESS;
}
