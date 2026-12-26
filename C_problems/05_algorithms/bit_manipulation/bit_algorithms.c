/*
 * Bit Manipulation Algorithms:
 * Performs common operations directly on binary representation. Demonstrates
 * set-bit counting, power-of-two testing, and get/set/clear/toggle operations.
 * Use these techniques for flags, masks, compact storage, and low-level
 * performance-sensitive logic.
 */
#include <stdio.h>
#include <stdlib.h>

/* O(1): population count using bit clearing. */
int count_set_bits(unsigned int value) {
    int count = 0;
    while (value != 0) {
        value &= value - 1;
        count++;
    }
    return count;
}

/* O(1): positive power of two test. */
int is_power_of_two(unsigned int value) {
    return value != 0 && (value & (value - 1)) == 0;
}

/* O(1): get, set, clear, and toggle a bit. */
unsigned int get_bit(unsigned int value, int position) {
    return (value >> position) & 1U;
}

unsigned int set_bit(unsigned int value, int position) {
    return value | (1U << position);
}

unsigned int clear_bit(unsigned int value, int position) {
    return value & ~(1U << position);
}

unsigned int toggle_bit(unsigned int value, int position) {
    return value ^ (1U << position);
}

int main(void) {
    printf("set bits(29)=%d\n", count_set_bits(29));
    printf("16 power-of-two=%s\n", is_power_of_two(16) ? "yes" : "no");
    printf("toggle bit 1: %u\n", toggle_bit(5, 1));
    return EXIT_SUCCESS;
}
