//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Initialize some variables
    int a = 10;
    int b = 5;
    int c = 0;

    // Perform bitwise operations
    c = a & b;  // Bitwise AND
    printf("Bitwise AND (a & b): %d\n", c);

    c = a | b;  // Bitwise OR
    printf("Bitwise OR (a | b): %d\n", c);

    c = a ^ b;  // Bitwise XOR
    printf("Bitwise XOR (a ^ b): %d\n", c);

    c = ~a;  // Bitwise NOT
    printf("Bitwise NOT (~a): %d\n", c);

    c = a << 2;  // Bitwise left shift
    printf("Bitwise left shift (a << 2): %d\n", c);

    c = a >> 2;  // Bitwise right shift
    printf("Bitwise right shift (a >> 2): %d\n", c);

    // Check if a bit is set
    int bit_position = 2;
    if (a & (1 << bit_position)) {
        printf("Bit %d in a is set.\n", bit_position);
    } else {
        printf("Bit %d in a is not set.\n", bit_position);
    }

    // Set a bit
    a |= (1 << bit_position);
    printf("After setting bit %d, a is: %d\n", bit_position, a);

    // Clear a bit
    a &= ~(1 << bit_position);
    printf("After clearing bit %d, a is: %d\n", bit_position, a);

    // Toggle a bit
    a ^= (1 << bit_position);
    printf("After toggling bit %d, a is: %d\n", bit_position, a);

    return 0;
}