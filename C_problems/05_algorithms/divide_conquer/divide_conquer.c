/*
 * Divide-and-Conquer:
 * Splits a problem into smaller subproblems, solves each part, then combines
 * the results. This example finds the maximum contiguous subarray sum by
 * comparing the left, right, and crossing-middle solutions.
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* O(n log n): maximum contiguous subarray sum. */
static long long cross_sum(const int *array, size_t low, size_t mid, size_t high) {
    long long left_sum = LLONG_MIN, right_sum = LLONG_MIN;
    long long sum = 0;
    for (size_t i = mid; i > low; i--) {
        sum += array[i - 1];
        if (sum > left_sum) left_sum = sum;
    }
    sum = 0;
    for (size_t i = mid; i < high; i++) {
        sum += array[i];
        if (sum > right_sum) right_sum = sum;
    }
    return left_sum + right_sum;
}

static long long maximum_subarray_range(const int *array, size_t low, size_t high) {
    if (high - low == 1) return array[low];
    size_t mid = low + (high - low) / 2;
    long long left = maximum_subarray_range(array, low, mid);
    long long right = maximum_subarray_range(array, mid, high);
    long long cross = cross_sum(array, low, mid, high);
    if (left >= right && left >= cross) return left;
    if (right >= left && right >= cross) return right;
    return cross;
}

long long maximum_subarray(const int *array, size_t size) {
    return size == 0 ? 0 : maximum_subarray_range(array, 0, size);
}

int main(void) {
    int values[] = {-2, -3, 4, -1, -2, 1, 5, -3};
    printf("maximum subarray=%lld\n",
           maximum_subarray(values, sizeof(values) / sizeof(values[0])));
    return EXIT_SUCCESS;
}
