/*
 * String Matching Algorithms:
 * Finds a pattern inside a text. KMP uses a prefix table to avoid rechecking
 * characters, while Rabin-Karp uses rolling hashes and verifies hash matches.
 * Use these algorithms for search, text editors, plagiarism detection, and
 * repeated substring processing.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* O(n+m): KMP substring search. */
int kmp_search(const char *text, const char *pattern) {
    size_t n = strlen(text), m = strlen(pattern);
    if (m == 0) return 0;
    if (m > n) return -1;
    size_t *prefix = malloc(m * sizeof(*prefix));
    if (prefix == NULL) return -1;
    prefix[0] = 0;
    for (size_t i = 1, matched = 0; i < m; i++) {
        while (matched > 0 && pattern[i] != pattern[matched]) matched = prefix[matched - 1];
        if (pattern[i] == pattern[matched]) matched++;
        prefix[i] = matched;
    }
    for (size_t i = 0, matched = 0; i < n; i++) {
        while (matched > 0 && text[i] != pattern[matched]) matched = prefix[matched - 1];
        if (text[i] == pattern[matched]) matched++;
        if (matched == m) {
            free(prefix);
            return (int)(i - m + 1);
        }
    }
    free(prefix);
    return -1;
}

/* O(n+m) expected: Rabin-Karp substring search. */
int rabin_karp_search(const char *text, const char *pattern) {
    size_t n = strlen(text), m = strlen(pattern);
    if (m == 0) return 0;
    if (m > n) return -1;
    const unsigned long base = 257, modulus = 1000000007;
    unsigned long pattern_hash = 0, window_hash = 0, factor = 1;
    for (size_t i = 0; i < m; i++) {
        pattern_hash = (pattern_hash * base + (unsigned char)pattern[i]) % modulus;
        window_hash = (window_hash * base + (unsigned char)text[i]) % modulus;
        if (i + 1 < m) factor = factor * base % modulus;
    }
    for (size_t i = 0; i <= n - m; i++) {
        if (pattern_hash == window_hash &&
            strncmp(text + i, pattern, m) == 0) return (int)i;
        if (i < n - m) {
            window_hash = (window_hash + modulus -
                           (unsigned long)(unsigned char)text[i] * factor % modulus) % modulus;
            window_hash = (window_hash * base +
                           (unsigned char)text[i + m]) % modulus;
        }
    }
    return -1;
}

int main(void) {
    const char *text = "ababcabcab";
    printf("KMP=%d\n", kmp_search(text, "abc"));
    printf("Rabin-Karp=%d\n", rabin_karp_search(text, "abc"));
    return EXIT_SUCCESS;
}
