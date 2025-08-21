//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define some bitwise operators
#define AND &
#define OR |
#define XOR ^
#define NOT ~
#define LSHIFT <<
#define RSHIFT >>

// Define some bitmasks
#define MASK_LSB 0x01
#define MASK_MSB 0x80

// Define some functions
int get_bit(unsigned int value, unsigned int bit);
void set_bit(unsigned int *value, unsigned int bit);
void clear_bit(unsigned int *value, unsigned int bit);
void toggle_bit(unsigned int *value, unsigned int bit);
unsigned int count_bits(unsigned int value);
unsigned int reverse_bits(unsigned int value);

// Get the value of a bit
int get_bit(unsigned int value, unsigned int bit) {
    return (value >> bit) & MASK_LSB;
}

// Set a bit to 1
void set_bit(unsigned int *value, unsigned int bit) {
    *value |= (MASK_LSB << bit);
}

// Clear a bit to 0
void clear_bit(unsigned int *value, unsigned int bit) {
    *value &= ~(MASK_LSB << bit);
}

// Toggle a bit (0 to 1 or 1 to 0)
void toggle_bit(unsigned int *value, unsigned int bit) {
    *value ^= (MASK_LSB << bit);
}

// Count the number of bits set to 1
unsigned int count_bits(unsigned int value) {
    unsigned int count = 0;
    while (value) {
        count += (value & MASK_LSB);
        value >>= 1;
    }
    return count;
}

// Reverse the order of the bits
unsigned int reverse_bits(unsigned int value) {
    unsigned int reversed = 0;
    for (int i = 0; i < sizeof(unsigned int) * 8; i++) {
        reversed |= (get_bit(value, i) << (sizeof(unsigned int) * 8 - 1 - i));
    }
    return reversed;
}

// Print the binary representation of a number
void print_binary(unsigned int value) {
    for (int i = sizeof(unsigned int) * 8 - 1; i >= 0; i--) {
        printf("%d", get_bit(value, i));
    }
    printf("\n");
}

int main() {
    // Declare a variable and initialize it to 0
    unsigned int value = 0;

    // Set the 3rd bit to 1
    set_bit(&value, 2);

    // Clear the 5th bit to 0
    clear_bit(&value, 4);

    // Toggle the 7th bit (0 to 1 or 1 to 0)
    toggle_bit(&value, 6);

    // Print the value in binary
    print_binary(value);

    // Count the number of bits set to 1
    printf("Number of bits set to 1: %u\n", count_bits(value));

    // Reverse the order of the bits
    unsigned int reversed = reverse_bits(value);

    // Print the reversed value in binary
    print_binary(reversed);

    return 0;
}