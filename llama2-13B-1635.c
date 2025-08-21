//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>
#include <stdint.h>

#define MASK_BITS (UINT_MAX >> 1)

int main() {
    uint32_t input, mask, result;

    // Example 1: Bitwise AND
    input = 0xA5000001;
    mask = 0x50000000;
    result = input & mask;
    printf("AND: %08x\n", result);

    // Example 2: Bitwise OR
    input = 0xA5000001;
    mask = 0x50000000;
    result = input | mask;
    printf("OR: %08x\n", result);

    // Example 3: Bitwise XOR
    input = 0xA5000001;
    mask = 0x50000000;
    result = input ^ mask;
    printf("XOR: %08x\n", result);

    // Example 4: Bitwise NOT
    input = 0xA5000001;
    result = ~input;
    printf("NOT: %08x\n", result);

    // Example 5: Bit shift left
    input = 0xA5000001;
    result = input << 1;
    printf("LEFT SHIFT: %08x\n", result);

    // Example 6: Bit shift right
    input = 0xA5000001;
    result = input >> 1;
    printf("RIGHT SHIFT: %08x\n", result);

    // Example 7: Bitwise AND with multiple bits
    input = 0xA5000001;
    mask = 0x50000000 | 0x00000001;
    result = input & mask;
    printf("AND with multiple bits: %08x\n", result);

    // Example 8: Bitwise OR with multiple bits
    input = 0xA5000001;
    mask = 0x50000000 | 0x00000001;
    result = input | mask;
    printf("OR with multiple bits: %08x\n", result);

    return 0;
}