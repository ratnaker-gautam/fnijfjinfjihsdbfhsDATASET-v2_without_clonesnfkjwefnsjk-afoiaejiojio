//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: safe
#include <stdio.h>
#include <stdint.h>

// Bitwise operations

// Set bit at position 'index' in 'value' to 'value'
#define SET_BIT(value, index) (value | (1 << index))

// Clear bit at position 'index' in 'value'
#define CLEAR_BIT(value, index) (value & ~(1 << index))

// Check if bit at position 'index' is set in 'value'
#define IS_SET_BIT(value, index) (value & (1 << index))

// Check if bit at position 'index' is clear in 'value'
#define IS_CLEAR_BIT(value, index) (!(value & (1 << index)))

// Swap two bits at positions 'index1' and 'index2' in 'value'
#define SWAP_BITS(value, index1, index2) \
    (value ^ (((value >> index1) & 1) << index2) | \
     (((value >> index2) & 1) << index1))

int main() {
    uint32_t value = 0x12345678;

    // Set bit at position 3
    value = SET_BIT(value, 3);
    printf("Value after setting bit 3: %#x\n", value);

    // Clear bit at position 3
    value = CLEAR_BIT(value, 3);
    printf("Value after clearing bit 3: %#x\n", value);

    // Check if bit at position 3 is set
    if (IS_SET_BIT(value, 3)) {
        printf("Bit at position 3 is set\n");
    } else {
        printf("Bit at position 3 is clear\n");
    }

    // Check if bit at position 3 is clear
    if (IS_CLEAR_BIT(value, 3)) {
        printf("Bit at position 3 is clear\n");
    } else {
        printf("Bit at position 3 is set\n");
    }

    // Swap bits at positions 2 and 3
    value = SWAP_BITS(value, 2, 3);
    printf("Value after swapping bits 2 and 3: %#x\n", value);

    return 0;
}