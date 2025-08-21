//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: complex
#include <stdio.h>
#include <stdint.h>

// Function to perform bitwise AND operation on two integers
uint32_t bitwise_and(uint32_t a, uint32_t b) {
    return a & b;
}

// Function to perform bitwise OR operation on two integers
uint32_t bitwise_or(uint32_t a, uint32_t b) {
    return a | b;
}

// Function to perform bitwise XOR operation on two integers
uint32_t bitwise_xor(uint32_t a, uint32_t b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation on an integer
uint32_t bitwise_not(uint32_t a) {
    return ~a;
}

// Function to perform bitwise left shift on an integer
uint32_t bitwise_shift_left(uint32_t a, uint32_t b) {
    return a << b;
}

// Function to perform bitwise right shift on an integer
uint32_t bitwise_shift_right(uint32_t a, uint32_t b) {
    return a >> b;
}

int main() {
    uint32_t a = 0x12345678;
    uint32_t b = 0x87654321;
    uint32_t c = 0x00000000;

    // Perform bitwise AND operation
    c = bitwise_and(a, b);
    printf("Bitwise AND: 0x%x\n", c);

    // Perform bitwise OR operation
    c = bitwise_or(a, b);
    printf("Bitwise OR: 0x%x\n", c);

    // Perform bitwise XOR operation
    c = bitwise_xor(a, b);
    printf("Bitwise XOR: 0x%x\n", c);

    // Perform bitwise NOT operation
    c = bitwise_not(a);
    printf("Bitwise NOT: 0x%x\n", c);

    // Perform bitwise left shift
    c = bitwise_shift_left(a, 2);
    printf("Bitwise left shift: 0x%x\n", c);

    // Perform bitwise right shift
    c = bitwise_shift_right(a, 2);
    printf("Bitwise right shift: 0x%x\n", c);

    return 0;
}