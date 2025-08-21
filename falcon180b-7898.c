//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define BIT_SET 1
#define BIT_CLEAR 0

// Function to set a bit in a byte
void set_bit(unsigned char *byte, int bit) {
    *byte |= (1 << bit);
}

// Function to clear a bit in a byte
void clear_bit(unsigned char *byte, int bit) {
    *byte &= ~(1 << bit);
}

// Function to toggle a bit in a byte
void toggle_bit(unsigned char *byte, int bit) {
    *byte ^= (1 << bit);
}

// Function to check if a bit is set in a byte
int is_bit_set(unsigned char byte, int bit) {
    return (byte & (1 << bit))!= 0;
}

// Function to get the value of a byte as a binary string
void byte_to_binary(unsigned char byte, char *binary) {
    int i;
    for (i = 0; i < 8; i++) {
        if (byte & (1 << i)) {
            binary[7 - i] = '1';
        } else {
            binary[7 - i] = '0';
        }
    }
    binary[8] = '\0';
}

// Function to print a byte as a binary string
void print_binary(unsigned char byte) {
    char binary[9];
    byte_to_binary(byte, binary);
    printf("%s", binary);
}

int main() {
    unsigned char byte = 0x0F; // 00001111

    printf("Original byte: ");
    print_binary(byte);

    set_bit(&byte, 2); // Set bit 2 (counting from 0)
    printf("\nAfter setting bit 2: ");
    print_binary(byte);

    clear_bit(&byte, 4); // Clear bit 4
    printf("\nAfter clearing bit 4: ");
    print_binary(byte);

    toggle_bit(&byte, 1); // Toggle bit 1
    printf("\nAfter toggling bit 1: ");
    print_binary(byte);

    int bit_value = is_bit_set(byte, 3); // Check if bit 3 is set
    printf("\nBit 3 is %sset.", bit_value? "" : "not ");

    return 0;
}