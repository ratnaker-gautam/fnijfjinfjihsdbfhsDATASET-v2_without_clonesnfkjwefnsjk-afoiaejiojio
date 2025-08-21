//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: happy
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BITS_PER_BYTE 8
#define BITS_PER_WORD 32

int main() {
    uint32_t color = 0x00FF0000; // Green
    uint32_t mask = 0x0000FF00; // Blue

    // Bitwise AND
    uint32_t and_result = color & mask;
    printf("AND: %08x\n", and_result);

    // Bitwise OR
    uint32_t or_result = color | mask;
    printf("OR: %08x\n", or_result);

    // Bitwise XOR
    uint32_t xor_result = color ^ mask;
    printf("XOR: %08x\n", xor_result);

    // Bitwise NOT
    uint32_t not_result = ~color;
    printf("NOT: %08x\n", not_result);

    // Bitshift left
    uint32_t shift_result = color << 4;
    printf("LEFT: %08x\n", shift_result);

    // Bitshift right
    uint32_t shift_result2 = color >> 4;
    printf("RIGHT: %08x\n", shift_result2);

    // Bitwise AND with a bitmask
    uint32_t bitmask = 0x00000001; // Bit 0 set
    uint32_t and_result2 = color & bitmask;
    printf("AND with bitmask: %08x\n", and_result2);

    // Bitwise OR with a bitmask
    uint32_t or_result3 = color | bitmask;
    printf("OR with bitmask: %08x\n", or_result3);

    // Bitwise XOR with a bitmask
    uint32_t xor_result4 = color ^ bitmask;
    printf("XOR with bitmask: %08x\n", xor_result4);

    return 0;
}