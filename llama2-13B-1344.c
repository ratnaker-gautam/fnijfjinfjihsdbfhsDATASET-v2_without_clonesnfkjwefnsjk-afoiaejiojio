//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: retro
#include <stdio.h>
#include <stdint.h>

#define BITS_PER_BYTE 8
#define BITS_PER_WORD 32

// Utility functions
uint8_t get_low_byte(uint32_t value) {
    return (uint8_t)(value & 0x000000FF);
}

uint8_t get_high_byte(uint32_t value) {
    return (uint8_t)((value & 0x0000FF00) >> BITS_PER_BYTE);
}

uint8_t get_bit(uint32_t value, uint8_t bit_index) {
    return (uint8_t)((value >> bit_index) & 0x00000001);
}

void set_bit(uint32_t* value, uint8_t bit_index) {
    *value |= (1 << bit_index);
}

void clear_bit(uint32_t* value, uint8_t bit_index) {
    *value &= ~(1 << bit_index);
}

// Main program
int main() {
    uint32_t test_value = 0x12345678;

    // Bitwise AND
    uint32_t result = test_value & 0x000000FF;
    printf("AND with low byte: %08x\n", result);

    result = test_value & 0x0000FF00;
    printf("AND with high byte: %08x\n", result);

    // Bitwise OR
    result = test_value | 0x000000FF;
    printf("OR with low byte: %08x\n", result);

    result = test_value | 0x0000FF00;
    printf("OR with high byte: %08x\n", result);

    // Bitwise XOR
    result = test_value ^ 0x000000FF;
    printf("XOR with low byte: %08x\n", result);

    result = test_value ^ 0x0000FF00;
    printf("XOR with high byte: %08x\n", result);

    // Bitwise SHIFT
    result = test_value << 4;
    printf("SHIFT left 4 bits: %08x\n", result);

    result = test_value >> 4;
    printf("SHIFT right 4 bits: %08x\n", result);

    // Bitwise INVERT
    result = ~test_value;
    printf("INVERT: %08x\n", result);

    return 0;
}