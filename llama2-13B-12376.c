//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: complex
#include <stdio.h>
#include <stdint.h>

int main() {
    uint32_t x = 0x12345678;
    uint32_t y = 0x89abcdef;
    uint32_t z = 0x10203040;

    // Bitwise AND
    x &= y;
    printf("x &= y: %08x\n", x);

    // Bitwise OR
    x |= y;
    printf("x |= y: %08x\n", x);

    // Bitwise XOR
    x ^= y;
    printf("x ^= y: %08x\n", x);

    // Bitwise SHIFT LEFT
    x <<= 4;
    printf("x <<= 4: %08x\n", x);

    // Bitwise SHIFT RIGHT
    x >>= 4;
    printf("x >>= 4: %08x\n", x);

    // Bitwise AND with conditional
    if (x & y) {
        printf("x & y: %08x\n", x);
    }

    // Bitwise OR with conditional
    if (x | y) {
        printf("x | y: %08x\n", x);
    }

    // Bitwise XOR with conditional
    if (x ^ y) {
        printf("x ^ y: %08x\n", x);
    }

    // Bitwise NOT
    x = ~x;
    printf("x = ~x: %08x\n", x);

    // Bitwise AND with bitmask
    x &= 0x100;
    printf("x &= 0x100: %08x\n", x);

    // Bitwise OR with bitmask
    x |= 0x200;
    printf("x |= 0x200: %08x\n", x);

    // Bitwise XOR with bitmask
    x ^= 0x300;
    printf("x ^= 0x300: %08x\n", x);

    return 0;
}