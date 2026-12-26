/*
 * Mathematical Algorithms:
 * Demonstrates binary exponentiation for fast powers, Euclid's algorithm for
 * greatest common divisor, and the sieve of Eratosthenes for finding primes.
 * These methods reduce repeated arithmetic and are useful in number theory,
 * cryptography basics, modular calculations, and prime generation.
 */
#include <stdio.h>
#include <stdlib.h>

/* O(log b): binary exponentiation. */
long long binary_power(long long base, int exponent) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent & 1) result *= base;
        base *= base;
        exponent >>= 1;
    }
    return result;
}

/* O(log min(a,b)): Euclidean GCD. */
long long greatest_common_divisor(long long a, long long b) {
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a < 0 ? -a : a;
}

/* O(n log log n): marks all primes up to limit. */
void sieve_of_eratosthenes(int limit) {
    if (limit < 2) return;
    int *prime = calloc((size_t)limit + 1, sizeof(*prime));
    if (prime == NULL) return;
    for (int i = 2; i <= limit; i++) prime[i] = 1;
    for (int i = 2; i * i <= limit; i++)
        if (prime[i])
            for (int j = i * i; j <= limit; j += i) prime[j] = 0;
    for (int i = 2; i <= limit; i++)
        if (prime[i]) printf("%d ", i);
    putchar('\n');
    free(prime);
}

int main(void) {
    printf("2^10=%lld\n", binary_power(2, 10));
    printf("gcd(48,18)=%lld\n", greatest_common_divisor(48, 18));
    printf("primes to 30: ");
    sieve_of_eratosthenes(30);
    return EXIT_SUCCESS;
}
