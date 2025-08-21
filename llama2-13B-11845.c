//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>

#define N 16

int main() {
    int a, b, c, d, e, f, g, h, i, j, k, l;
    int result;

    // Example 1: Bitwise AND (&)
    a = 0xA;
    b = 0x5;
    c = a & b;
    printf("0xA & 0x5 = 0x%X\n", c);

    // Example 2: Bitwise OR (|)
    a = 0xA;
    b = 0x5;
    c = a | b;
    printf("0xA | 0x5 = 0x%X\n", c);

    // Example 3: Bitwise XOR (^)
    a = 0xA;
    b = 0x5;
    c = a ^ b;
    printf("0xA ^ 0x5 = 0x%X\n", c);

    // Example 4: Bitwise NOT (~)
    a = 0xA;
    c = ~a;
    printf("~0xA = 0x%X\n", c);

    // Example 5: Bit shifting left (<<)
    a = 0xA;
    b = 2;
    c = a << b;
    printf("0xA << 2 = 0x%X\n", c);

    // Example 6: Bit shifting right (>>)
    a = 0xA;
    b = 2;
    c = a >> b;
    printf("0xA >> 2 = 0x%X\n", c);

    // Example 7: Bitwise AND with a mask (&)
    a = 0xA;
    b = 0xF;
    c = a & b;
    printf("0xA & 0xF = 0x%X\n", c);

    // Example 8: Bitwise OR with a mask (|)
    a = 0xA;
    b = 0xF;
    c = a | b;
    printf("0xA | 0xF = 0x%X\n", c);

    // Example 9: Bitwise XOR with a mask (^)
    a = 0xA;
    b = 0xF;
    c = a ^ b;
    printf("0xA ^ 0xF = 0x%X\n", c);

    // Example 10: Bitwise NOT with a mask (~)
    a = 0xA;
    b = 0xF;
    c = ~a;
    printf("~0xA = 0x%X\n", c);

    return 0;
}