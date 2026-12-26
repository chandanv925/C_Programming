/*
 * Dynamic Programming:
 * Solves problems by storing results for smaller subproblems instead of
 * recomputing them. Demonstrates Fibonacci, longest common subsequence,
 * 0/1 knapsack, and longest increasing subsequence. Use DP when a problem has
 * overlapping subproblems and optimal substructure.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* O(n), O(1): bottom-up Fibonacci. */
long long fibonacci(int n) {
    long long previous = 0, current = 1;
    for (int i = 0; i < n; i++) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return previous;
}

/* O(m*n): longest common subsequence length. */
int lcs_length(const char *a, const char *b) {
    size_t m = strlen(a), n = strlen(b);
    int *previous = calloc(n + 1, sizeof(*previous));
    int *current = calloc(n + 1, sizeof(*current));
    if (previous == NULL || current == NULL) {
        free(previous); free(current); return 0;
    }
    for (size_t i = 1; i <= m; i++) {
        for (size_t j = 1; j <= n; j++)
            current[j] = a[i - 1] == b[j - 1]
                ? previous[j - 1] + 1
                : (previous[j] > current[j - 1] ? previous[j] : current[j - 1]);
        int *temp = previous; previous = current; current = temp;
    }
    int result = previous[n];
    free(previous); free(current);
    return result;
}

/* O(n*capacity): 0/1 knapsack maximum value. */
int knapsack(const int *weights, const int *values, size_t count, int capacity) {
    int *dp = calloc((size_t)capacity + 1, sizeof(*dp));
    if (dp == NULL) return 0;
    for (size_t i = 0; i < count; i++)
        for (int c = capacity; c >= weights[i]; c--)
            if (dp[c - weights[i]] + values[i] > dp[c])
                dp[c] = dp[c - weights[i]] + values[i];
    int result = dp[capacity];
    free(dp);
    return result;
}

/* O(n^2): longest strictly increasing subsequence length. */
int lis_length(const int *array, size_t size) {
    int *dp = malloc(size * sizeof(*dp));
    if (dp == NULL) return 0;
    int best = 0;
    for (size_t i = 0; i < size; i++) {
        dp[i] = 1;
        for (size_t j = 0; j < i; j++)
            if (array[j] < array[i] && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
        if (dp[i] > best) best = dp[i];
    }
    free(dp);
    return best;
}

int main(void) {
    printf("fib(10)=%lld\n", fibonacci(10));
    printf("LCS=%d\n", lcs_length("ABCBDAB", "BDCABA"));
    int weights[] = {2, 3, 4}, values[] = {3, 4, 5};
    printf("knapsack=%d\n", knapsack(weights, values, 3, 5));
    int sequence[] = {10, 9, 2, 5, 3, 7, 101, 18};
    printf("LIS=%d\n", lis_length(sequence, 8));
    return EXIT_SUCCESS;
}
