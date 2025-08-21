//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>
#include <stdint.h>

// Function to perform bitwise AND operation on two 32-bit integers
uint32_t bitwise_and(uint32_t a, uint32_t b) {
    return a & b;
}

// Function to perform bitwise OR operation on two 32-bit integers
uint32_t bitwise_or(uint32_t a, uint32_t b) {
    return a | b;
}

// Function to perform bitwise XOR operation on two 32-bit integers
uint32_t bitwise_xor(uint32_t a, uint32_t b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation on a 32-bit integer
uint32_t bitwise_not(uint32_t a) {
    return ~a;
}

// Function to perform bitwise left shift operation on a 32-bit integer
uint32_t bitwise_left_shift(uint32_t a, unsigned int shift) {
    return a << shift;
}

// Function to perform bitwise right shift operation on a 32-bit integer
uint32_t bitwise_right_shift(uint32_t a, unsigned int shift) {
    return a >> shift;
}

int main() {
    // Initialize two 32-bit integers
    uint32_t a = 0x12345678;
    uint32_t b = 0xABCDEF01;

    // Perform bitwise AND operation
    uint32_t result_and = bitwise_and(a, b);
    printf("Bitwise AND: 0x%08X\n", result_and);

    // Perform bitwise OR operation
    uint32_t result_or = bitwise_or(a, b);
    printf("Bitwise OR: 0x%08X\n", result_or);

    // Perform bitwise XOR operation
    uint32_t result_xor = bitwise_xor(a, b);
    printf("Bitwise XOR: 0x%08X\n", result_xor);

    // Perform bitwise NOT operation
    uint32_t result_not = bitwise_not(a);
    printf("Bitwise NOT: 0x%08X\n", result_not);

    // Perform bitwise left shift operation
    uint32_t result_left_shift = bitwise_left_shift(a, 4);
    printf("Bitwise Left Shift: 0x%08X\n", result_left_shift);

    // Perform bitwise right shift operation
    uint32_t result_right_shift = bitwise_right_shift(a, 4);
    printf("Bitwise Right Shift: 0x%08X\n", result_right_shift);

    return 0;
}