//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define a macro to print binary representation of a number
#define PRINT_BINARY_REPRESENTATION(n) \
    do { \
        printf("Binary representation of %u: ", n); \
        for (int i = 31; i >= 0; i--) { \
            printf("%d", (n >> i) & 1); \
        } \
        printf("\n"); \
    } while (0)

int main() {
    // Declare two 32-bit unsigned integers
    uint32_t a = 0b10101010101010101010101010101010;
    uint32_t b = 0b01010101010101010101010101010101;

    // Print the binary representations of a and b
    PRINT_BINARY_REPRESENTATION(a);
    PRINT_BINARY_REPRESENTATION(b);

    // Perform bitwise AND operation on a and b
    uint32_t c = a & b;
    printf("Bitwise AND of a and b: 0x%08x\n", c);
    PRINT_BINARY_REPRESENTATION(c);

    // Perform bitwise OR operation on a and b
    uint32_t d = a | b;
    printf("Bitwise OR of a and b: 0x%08x\n", d);
    PRINT_BINARY_REPRESENTATION(d);

    // Perform bitwise XOR operation on a and b
    uint32_t e = a ^ b;
    printf("Bitwise XOR of a and b: 0x%08x\n", e);
    PRINT_BINARY_REPRESENTATION(e);

    // Perform bitwise NOT operation on a
    uint32_t f = ~a;
    printf("Bitwise NOT of a: 0x%08x\n", f);
    PRINT_BINARY_REPRESENTATION(f);

    // Perform bitwise left shift operation on a by 2 bits
    uint32_t g = a << 2;
    printf("Bitwise left shift of a by 2 bits: 0x%08x\n", g);
    PRINT_BINARY_REPRESENTATION(g);

    // Perform bitwise right shift operation on a by 2 bits
    uint32_t h = a >> 2;
    printf("Bitwise right shift of a by 2 bits: 0x%08x\n", h);
    PRINT_BINARY_REPRESENTATION(h);

    return 0;
}