//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdint.h>

#define MAX_BITS 32

// Function to perform bitwise AND operation
uint32_t bitwise_and(uint32_t a, uint32_t b) {
    return a & b;
}

// Function to perform bitwise OR operation
uint32_t bitwise_or(uint32_t a, uint32_t b) {
    return a | b;
}

// Function to perform bitwise XOR operation
uint32_t bitwise_xor(uint32_t a, uint32_t b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
uint32_t bitwise_not(uint32_t a) {
    return ~a;
}

// Function to perform bitshift left operation
uint32_t bitshift_left(uint32_t a, uint32_t b) {
    return a << b;
}

// Function to perform bitshift right operation
uint32_t bitshift_right(uint32_t a, uint32_t b) {
    return a >> b;
}

int main() {
    // Initialize variables
    uint32_t a = 0x12345678, b = 0x09876543, c = 0x00000000;

    // Perform bitwise AND operation
    c = bitwise_and(a, b);
    printf("Bitwise AND: %08x\n", c);

    // Perform bitwise OR operation
    c = bitwise_or(a, b);
    printf("Bitwise OR: %08x\n", c);

    // Perform bitwise XOR operation
    c = bitwise_xor(a, b);
    printf("Bitwise XOR: %08x\n", c);

    // Perform bitwise NOT operation
    c = bitwise_not(a);
    printf("Bitwise NOT: %08x\n", c);

    // Perform bitshift left operation
    c = bitshift_left(a, 4);
    printf("Bitshift left: %08x\n", c);

    // Perform bitshift right operation
    c = bitshift_right(a, 4);
    printf("Bitshift right: %08x\n", c);

    return 0;
}