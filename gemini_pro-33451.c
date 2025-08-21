//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BIT(n) (1 << (n))

// 100+ lines of brave bitwise operations

// Set the nth bit of a byte
uint8_t set_bit(uint8_t b, uint8_t n) {
    return b | BIT(n);
}

// Clear the nth bit of a byte
uint8_t clear_bit(uint8_t b, uint8_t n) {
    return b & ~BIT(n);
}

// Toggle the nth bit of a byte
uint8_t toggle_bit(uint8_t b, uint8_t n) {
    return b ^ BIT(n);
}

// Check if the nth bit of a byte is set
uint8_t is_bit_set(uint8_t b, uint8_t n) {
    return (b & BIT(n)) != 0;
}

// Print the binary representation of a byte
void print_binary(uint8_t b) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (b & BIT(i)) != 0);
    }
    printf("\n");
}

int main() {
    uint8_t b = 0b10101010;

    // Set the 3rd bit
    b = set_bit(b, 3);
    printf("Set the 3rd bit: ");
    print_binary(b);

    // Clear the 5th bit
    b = clear_bit(b, 5);
    printf("Clear the 5th bit: ");
    print_binary(b);

    // Toggle the 7th bit
    b = toggle_bit(b, 7);
    printf("Toggle the 7th bit: ");
    print_binary(b);

    // Check if the 2nd bit is set
    printf("Is the 2nd bit set? %d\n", is_bit_set(b, 2));

    // Print the binary representation of the byte
    printf("Binary representation: ");
    print_binary(b);

    return 0;
}