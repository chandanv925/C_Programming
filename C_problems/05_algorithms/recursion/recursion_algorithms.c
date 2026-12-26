/*
 * Recursion Algorithms:
 * Shows how a function can solve a problem by calling itself with a smaller
 * input. Demonstrates factorial, recursive Fibonacci, and Tower of Hanoi.
 * Recursion is useful for self-similar problems, trees, and divide-and-conquer
 * solutions, but requires a clear base case.
 */
#include <stdio.h>
#include <stdlib.h>

long long factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

long long fibonacci_recursive(int n) {
    return n <= 1 ? n : fibonacci_recursive(n - 1) + fibonacci_recursive(n - 2);
}

static void move_disks(int count, char source, char destination, char auxiliary) {
    if (count == 0) return;
    move_disks(count - 1, source, auxiliary, destination);
    printf("move %c -> %c\n", source, destination);
    move_disks(count - 1, auxiliary, destination, source);
}

int main(void) {
    printf("factorial(6)=%lld\n", factorial(6));
    printf("fibonacci(10)=%lld\n", fibonacci_recursive(10));
    move_disks(3, 'A', 'C', 'B');
    return EXIT_SUCCESS;
}
