//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>
#include <stdint.h>

// Bitwise AND
uint32_t bitwise_and(uint32_t a, uint32_t b) {
    return a & b;
}

// Bitwise OR
uint32_t bitwise_or(uint32_t a, uint32_t b) {
    return a | b;
}

// Bitwise XOR
uint32_t bitwise_xor(uint32_t a, uint32_t b) {
    return a ^ b;
}

// Bitwise NOT
uint32_t bitwise_not(uint32_t a) {
    return ~a;
}

// Bitwise left shift
uint32_t bitwise_left_shift(uint32_t a, uint32_t b) {
    return a << b;
}

// Bitwise right shift
uint32_t bitwise_right_shift(uint32_t a, uint32_t b) {
    return a >> b;
}

int main() {
    uint32_t a = 0x12345678;
    uint32_t b = 0x000000FF;
    uint32_t c = 0x00000001;

    // Bitwise AND
    printf("0x%08x & 0x%04x = 0x%08x\n", a, b, bitwise_and(a, b));

    // Bitwise OR
    printf("0x%08x | 0x%04x = 0x%08x\n", a, b, bitwise_or(a, b));

    // Bitwise XOR
    printf("0x%08x ^ 0x%04x = 0x%08x\n", a, b, bitwise_xor(a, b));

    // Bitwise NOT
    printf("0x%08x ~= 0x%08x\n", a, bitwise_not(a));

    // Bitwise left shift
    printf("0x%08x << 4 = 0x%08x\n", a, bitwise_left_shift(a, 4));

    // Bitwise right shift
    printf("0x%08x >> 4 = 0x%08x\n", a, bitwise_right_shift(a, 4));

    return 0;
}