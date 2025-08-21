//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: inquisitive
/*
 * Inquisitive C Performance-Critical Component Example
 * By [Your Name]
 *
 * This is a performance-critical component example written in C,
 * designed to intrigue and challenge the reader. It implements
 * a unique algorithm to calculate the factorial of a number,
 * using bit manipulation and recursion. The function is
 * optimized for low-level performance and minimal stack usage.
 *
 * Use this code at your own risk! It may contain hidden
 * complexities and edge cases that are not immediately apparent.
 */

#include <stdint.h>
#include <stdio.h>

// Function prototype
uint64_t factorial_bitmanipulation(uint64_t n);

int main() {
    uint64_t number = 20; // Change this value to test different numbers

    printf("Factorial of %llu = %llu\n", number, factorial_bitmanipulation(number));

    return 0;
}

// Factorial calculation using bit manipulation and recursion
uint64_t factorial_bitmanipulation(uint64_t n) {
    if (n == 0 || n == 1) {
        return 1;
    }

    uint64_t high = n >> 1;
    uint64_t low = n & 0x1;

    uint64_t high_factorial = factorial_bitmanipulation(high);

    // Calculate (n - 1)! using bit manipulation
    uint64_t bitmask = 0x1;
    uint64_t product = 1;

    for (uint64_t i = 0; i < high; i++) {
        product *= (low | bitmask);
        bitmask <<= 1;
    }

    return high_factorial * product;
}