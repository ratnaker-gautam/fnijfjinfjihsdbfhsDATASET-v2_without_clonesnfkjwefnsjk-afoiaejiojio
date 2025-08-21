//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: all-encompassing
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Utility function to print the binary representation of a number
void print_binary(uint32_t num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

int main() {
    // Declare two 32-bit unsigned integers
    uint32_t a = 0xABCDEF01;
    uint32_t b = 0x56789ABC;

    // Bitwise AND operation (&)
    uint32_t c = a & b;
    printf("Bitwise AND (a & b):\n");
    print_binary(a);
    print_binary(b);
    print_binary(c);
    printf("\n");

    // Bitwise OR operation (|)
    uint32_t d = a | b;
    printf("Bitwise OR (a | b):\n");
    print_binary(a);
    print_binary(b);
    print_binary(d);
    printf("\n");

    // Bitwise XOR operation (^)
    uint32_t e = a ^ b;
    printf("Bitwise XOR (a ^ b):\n");
    print_binary(a);
    print_binary(b);
    print_binary(e);
    printf("\n");

    // Bitwise NOT operation (~)
    uint32_t f = ~a;
    printf("Bitwise NOT (~a):\n");
    print_binary(a);
    print_binary(f);
    printf("\n");

    // Bitwise left shift operation (<<)
    uint32_t g = a << 2;
    printf("Bitwise left shift (a << 2):\n");
    print_binary(a);
    print_binary(g);
    printf("\n");

    // Bitwise right shift operation (>>)
    uint32_t h = a >> 2;
    printf("Bitwise right shift (a >> 2):\n");
    print_binary(a);
    print_binary(h);
    printf("\n");

    // Bitwise right rotation operation (ROR)
    uint32_t i = a >> 2 | a << (32 - 2);
    printf("Bitwise right rotation (a ROR 2):\n");
    print_binary(a);
    print_binary(i);
    printf("\n");

    // Bitwise left rotation operation (ROL)
    uint32_t j = a << 2 | a >> (32 - 2);
    printf("Bitwise left rotation (a ROL 2):\n");
    print_binary(a);
    print_binary(j);
    printf("\n");

    // Bitwise swap operation
    uint32_t k = ((a & 0x0000FFFF) << 16) | ((a & 0xFFFF0000) >> 16);
    printf("Bitwise swap (a SWAP):\n");
    print_binary(a);
    print_binary(k);
    printf("\n");

    // Count the number of set bits in a number
    uint32_t l = a;
    int count = 0;
    while (l) {
        count += l & 1;
        l >>= 1;
    }
    printf("Number of set bits in a (a): %d\n", count);

    // Check if a number is a power of 2
    uint32_t m = 0x80000000;
    while (m) {
        if (m == a) {
            printf("a is a power of 2\n");
            break;
        }
        m >>= 1;
    }
    if (!m) { printf("a is not a power of 2\n"); }

    return 0;
}