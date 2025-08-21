//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NUM_BITS 8
#define NUM_BYTES (NUM_BITS / 8)

// Function to set a bit at a specified position to 1
void set_bit(uint8_t *byte_array, int bit_position) {
    int byte_index = bit_position / NUM_BITS;
    int bit_index = bit_position % NUM_BITS;

    // Set the bit to 1 by ORing with 1 << bit_index
    byte_array[byte_index] |= (1 << bit_index);
}

// Function to clear a bit at a specified position to 0
void clear_bit(uint8_t *byte_array, int bit_position) {
    int byte_index = bit_position / NUM_BITS;
    int bit_index = bit_position % NUM_BITS;

    // Clear the bit to 0 by ANDing with ~(1 << bit_index)
    byte_array[byte_index] &= ~(1 << bit_index);
}

// Function to check if a bit at a specified position is set to 1
int check_bit(uint8_t *byte_array, int bit_position) {
    int byte_index = bit_position / NUM_BITS;
    int bit_index = bit_position % NUM_BITS;

    // Check if the bit is set to 1 by ANDing with (1 << bit_index)
    return (byte_array[byte_index] & (1 << bit_index));
}

int main() {
    uint8_t byte_array[NUM_BYTES];
    int bit_position;

    // Initialize the byte array to all 0s
    memset(byte_array, 0, NUM_BYTES);

    // Set the bit at position 3 to 1
    set_bit(byte_array, 3);

    // Clear the bit at position 4 to 0
    clear_bit(byte_array, 4);

    // Check if the bit at position 3 is set to 1
    if (check_bit(byte_array, 3)) {
        printf("Bit at position 3 is set to 1\n");
    } else {
        printf("Bit at position 3 is set to 0\n");
    }

    // Check if the bit at position 4 is set to 1
    if (check_bit(byte_array, 4)) {
        printf("Bit at position 4 is set to 1\n");
    } else {
        printf("Bit at position 4 is set to 0\n");
    }

    return 0;
}