//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of bits in a byte
#define BITS_PER_BYTE 8

// Function to print the bits of a byte
void print_bits(char byte) {
    for (int i = 0; i < BITS_PER_BYTE; i++) {
        printf("%d", (byte >> i) & 1);
    }
}

int main() {
    // Declare variables
    char byte1 = 0b11010110; // 210 in decimal
    char byte2 = 0b00101010; // 42 in decimal
    char result_byte;

    // Perform bitwise AND operation
    result_byte = byte1 & byte2;
    printf("Byte 1: ");
    print_bits(byte1);
    printf("\nByte 2: ");
    print_bits(byte2);
    printf("\nResult of AND operation: ");
    print_bits(result_byte);
    printf("\n");

    // Perform bitwise OR operation
    result_byte = byte1 | byte2;
    printf("Byte 1: ");
    print_bits(byte1);
    printf("\nByte 2: ");
    print_bits(byte2);
    printf("\nResult of OR operation: ");
    print_bits(result_byte);
    printf("\n");

    // Perform bitwise XOR operation
    result_byte = byte1 ^ byte2;
    printf("Byte 1: ");
    print_bits(byte1);
    printf("\nByte 2: ");
    print_bits(byte2);
    printf("\nResult of XOR operation: ");
    print_bits(result_byte);
    printf("\n");

    // Perform bitwise shift operations
    result_byte = byte1 << 2;
    printf("Byte 1: ");
    print_bits(byte1);
    printf("\nResult of left shift by 2: ");
    print_bits(result_byte);
    printf("\n");

    result_byte = byte1 >> 2;
    printf("Result of right shift by 2: ");
    print_bits(result_byte);
    printf("\n");

    result_byte = byte1 << 6;
    printf("Result of left shift by 6: ");
    print_bits(result_byte);
    printf("\n");

    result_byte = byte1 >> 6;
    printf("Result of right shift by 6: ");
    print_bits(result_byte);
    printf("\n");

    return 0;
}