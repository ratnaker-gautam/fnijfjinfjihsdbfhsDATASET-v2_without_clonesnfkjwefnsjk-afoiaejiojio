//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: automated
#include <stdio.h>
#include <stdint.h>

// Custom bit manipulation functions
uint32_t bit_set(uint32_t value, uint8_t bit_position);
uint32_t bit_clear(uint32_t value, uint8_t bit_position);
uint32_t bit_toggle(uint32_t value, uint8_t bit_position);
uint32_t bit_check(uint32_t value, uint8_t bit_position);

int main() {
    // Sample value to perform bit manipulation on
    uint32_t value = 0xABCDEF01;

    // Set the 4th bit (0-based index)
    value = bit_set(value, 3);
    printf("Bit 3 set: 0x%08X\n", value);

    // Clear the 7th bit
    value = bit_clear(value, 6);
    printf("Bit 6 cleared: 0x%08X\n", value);

    // Toggle the 12th bit
    value = bit_toggle(value, 11);
    printf("Bit 11 toggled: 0x%08X\n", value);

    // Check if the 15th bit is set
    int bit_15_set = bit_check(value, 14);
    printf("Bit 14 set: %d\n", bit_15_set);

    // Perform bitwise operations
    uint32_t result;

    // AND operation: sets bits only where both values have 1s
    result = value & 0x55555555;
    printf("AND: 0x%08X\n", result);

    // OR operation: sets bits where either value has a 1
    result = value | 0xAAAAAAAA;
    printf("OR: 0x%08X\n", result);

    // XOR operation: sets bits where only one value has a 1
    result = value ^ 0x33333333;
    printf("XOR: 0x%08X\n", result);

    // NOT operation: inverts all bits
    result = ~value;
    printf("NOT: 0x%08X\n", result);

    // Rotate bits left and right
    uint8_t num_bits = 4;
    result = value << num_bits;
    printf("Rotate left %d bits: 0x%08X\n", num_bits, result);

    result = value >> num_bits;
    printf("Rotate right %d bits: 0x%08X\n", num_bits, result);

    return 0;
}

// Custom bit manipulation functions
uint32_t bit_set(uint32_t value, uint8_t bit_position) {
    return value | (1 << bit_position);
}

uint32_t bit_clear(uint32_t value, uint8_t bit_position) {
    return value & ~(1 << bit_position);
}

uint32_t bit_toggle(uint32_t value, uint8_t bit_position) {
    return value ^ (1 << bit_position);
}

uint32_t bit_check(uint32_t value, uint8_t bit_position) {
    return (value & (1 << bit_position)) ? 1 : 0;
}