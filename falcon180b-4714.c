//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8 // size of bit array

void print_bits(unsigned char bit_array) {
    int i;
    for (i = 7; i >= 0; i--) {
        printf("%d", (bit_array >> i) & 1);
    }
}

int main() {
    unsigned char bit_array;

    // Set all bits to 1
    bit_array = 0xff;
    printf("All bits set to 1: ");
    print_bits(bit_array);
    printf("\n");

    // Set all bits to 0
    bit_array = 0x00;
    printf("All bits set to 0: ");
    print_bits(bit_array);
    printf("\n");

    // Toggle bits
    bit_array = 0x55;
    printf("Toggle bits: ");
    bit_array = ~bit_array;
    print_bits(bit_array);
    printf("\n");

    // Shift bits left
    bit_array = 0xaa;
    printf("Shift bits left: ");
    bit_array <<= 2;
    print_bits(bit_array);
    printf("\n");

    // Shift bits right
    bit_array = 0xff;
    printf("Shift bits right: ");
    bit_array >>= 2;
    print_bits(bit_array);
    printf("\n");

    // Bitwise AND
    bit_array = 0x7f;
    printf("Bitwise AND: ");
    bit_array &= 0x3f;
    print_bits(bit_array);
    printf("\n");

    // Bitwise OR
    bit_array = 0x3f;
    printf("Bitwise OR: ");
    bit_array |= 0x80;
    print_bits(bit_array);
    printf("\n");

    // Bitwise XOR
    bit_array = 0x5a;
    printf("Bitwise XOR: ");
    bit_array ^= 0x5a;
    print_bits(bit_array);
    printf("\n");

    // Bitwise NOT
    bit_array = 0x5a;
    printf("Bitwise NOT: ");
    bit_array = ~bit_array;
    print_bits(bit_array);
    printf("\n");

    return 0;
}