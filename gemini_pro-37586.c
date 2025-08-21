//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define some custom bitwise operators
#define BITWISE_AND(a, b) ((a) & (b))
#define BITWISE_OR(a, b) ((a) | (b))
#define BITWISE_XOR(a, b) ((a) ^ (b))
#define BITWISE_NOT(a) (~a)
#define BITWISE_LSHIFT(a, b) ((a) << (b))
#define BITWISE_RSHIFT(a, b) ((a) >> (b))

// Define a custom bitwise type
typedef uint8_t bitwise_t;

// Define some custom bitwise functions
bitwise_t bitwise_set_bit(bitwise_t value, uint8_t bit) {
    return value | (1 << bit);
}

bitwise_t bitwise_clear_bit(bitwise_t value, uint8_t bit) {
    return value & ~(1 << bit);
}

bitwise_t bitwise_toggle_bit(bitwise_t value, uint8_t bit) {
    return value ^ (1 << bit);
}

bitwise_t bitwise_get_bit(bitwise_t value, uint8_t bit) {
    return (value >> bit) & 1;
}

// Print a bitwise value in binary format
void bitwise_print_binary(bitwise_t value) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", bitwise_get_bit(value, i));
    }
    printf("\n");
}

// Main function
int main() {
    // Create a bitwise value
    bitwise_t value = 0b10101010;

    // Print the original value in binary format
    printf("Original value: ");
    bitwise_print_binary(value);

    // Set the 3rd bit
    value = bitwise_set_bit(value, 3);

    // Print the value after setting the 3rd bit
    printf("After setting the 3rd bit: ");
    bitwise_print_binary(value);

    // Clear the 5th bit
    value = bitwise_clear_bit(value, 5);

    // Print the value after clearing the 5th bit
    printf("After clearing the 5th bit: ");
    bitwise_print_binary(value);

    // Toggle the 7th bit
    value = bitwise_toggle_bit(value, 7);

    // Print the value after toggling the 7th bit
    printf("After toggling the 7th bit: ");
    bitwise_print_binary(value);

    // Get the value of the 2nd bit
    int bit_value = bitwise_get_bit(value, 2);

    // Print the value of the 2nd bit
    printf("Value of the 2nd bit: %d\n", bit_value);

    return 0;
}