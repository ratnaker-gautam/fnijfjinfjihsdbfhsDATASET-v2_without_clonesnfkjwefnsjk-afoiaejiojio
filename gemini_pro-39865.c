//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

// Recursive function to perform bitwise OR operation on two numbers
uint64_t bitwise_or_recursive(uint64_t a, uint64_t b) {
    if (a == 0) {
        return b;
    } else if (b == 0) {
        return a;
    } else {
        return (a | b) + bitwise_or_recursive(a & b, a ^ b);
    }
}

// Recursive function to perform bitwise AND operation on two numbers
uint64_t bitwise_and_recursive(uint64_t a, uint64_t b) {
    if (a == 0 || b == 0) {
        return 0;
    } else {
        return (a & b) + bitwise_and_recursive(a & ~b, b & ~a);
    }
}

// Recursive function to perform bitwise XOR operation on two numbers
uint64_t bitwise_xor_recursive(uint64_t a, uint64_t b) {
    if (a == 0 && b == 0) {
        return 0;
    } else if (a == 0) {
        return b;
    } else if (b == 0) {
        return a;
    } else {
        return (a ^ b) + bitwise_xor_recursive(a & b, ~a & ~b);
    }
}

// Recursive function to perform bitwise NOT operation on a number
uint64_t bitwise_not_recursive(uint64_t a) {
    if (a == 0) {
        return ~0;
    } else {
        return ~a + bitwise_not_recursive(~a);
    }
}

// Recursive function to perform bitwise left shift operation on a number
uint64_t bitwise_left_shift_recursive(uint64_t a, uint64_t n) {
    if (n == 0) {
        return a;
    } else {
        return (a << 1) + bitwise_left_shift_recursive(a, n - 1);
    }
}

// Recursive function to perform bitwise right shift operation on a number
uint64_t bitwise_right_shift_recursive(uint64_t a, uint64_t n) {
    if (n == 0) {
        return a;
    } else {
        return (a >> 1) + bitwise_right_shift_recursive(a, n - 1);
    }
}

int main() {
    // Test the recursive bitwise operations

    uint64_t a = 0b10101010101010101010101010101010;
    uint64_t b = 0b01010101010101010101010101010101;

    printf("Bitwise OR (a | b) = %lu\n", bitwise_or_recursive(a, b));
    printf("Bitwise AND (a & b) = %lu\n", bitwise_and_recursive(a, b));
    printf("Bitwise XOR (a ^ b) = %lu\n", bitwise_xor_recursive(a, b));
    printf("Bitwise NOT (~a) = %lu\n", bitwise_not_recursive(a));
    printf("Bitwise left shift (a << 3) = %lu\n", bitwise_left_shift_recursive(a, 3));
    printf("Bitwise right shift (a >> 3) = %lu\n", bitwise_right_shift_recursive(a, 3));

    return 0;
}