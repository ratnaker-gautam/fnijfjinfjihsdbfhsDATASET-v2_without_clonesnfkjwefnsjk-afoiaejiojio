//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdint.h>

// Bitwise operations examples

int main() {
    uint32_t a, b, c;
    uint8_t  d;

    // Example 1: Bitwise AND
    a = 0x12345678;
    b = 0x89abcdef;
    c = a & b;
    printf("Bitwise AND of 0x12345678 and 0x89abcdef: %08x\n", c);

    // Example 2: Bitwise OR
    a = 0x12345678;
    b = 0x89abcdef;
    c = a | b;
    printf("Bitwise OR of 0x12345678 and 0x89abcdef: %08x\n", c);

    // Example 3: Bitwise XOR
    a = 0x12345678;
    b = 0x89abcdef;
    c = a ^ b;
    printf("Bitwise XOR of 0x12345678 and 0x89abcdef: %08x\n", c);

    // Example 4: Bitwise SHIFT LEFT
    a = 0x12345678;
    b = 3;
    c = a << b;
    printf("Bitwise SHIFT LEFT of 0x12345678 by 3: %08x\n", c);

    // Example 5: Bitwise SHIFT RIGHT
    a = 0x12345678;
    b = 3;
    c = a >> b;
    printf("Bitwise SHIFT RIGHT of 0x12345678 by 3: %08x\n", c);

    // Example 6: Bitwise NOT
    a = 0x12345678;
    c = ~a;
    printf("Bitwise NOT of 0x12345678: %08x\n", c);

    // Example 7: Bitwise INVERT
    a = 0x12345678;
    c = ~a;
    printf("Bitwise INVERT of 0x12345678: %08x\n", c);

    // Example 8: Bitwise ROTATE LEFT
    a = 0x12345678;
    b = 3;
    c = (a << b) | (a >> (32 - b));
    printf("Bitwise ROTATE LEFT of 0x12345678 by 3: %08x\n", c);

    // Example 9: Bitwise ROTATE RIGHT
    a = 0x12345678;
    b = 3;
    c = (a >> b) | (a << (32 - b));
    printf("Bitwise ROTATE RIGHT of 0x12345678 by 3: %08x\n", c);

    // Example 10: Bitwise FLIP
    a = 0x12345678;
    c = (a >> 1) | (a << 31);
    printf("Bitwise FLIP of 0x12345678: %08x\n", c);

    return 0;
}