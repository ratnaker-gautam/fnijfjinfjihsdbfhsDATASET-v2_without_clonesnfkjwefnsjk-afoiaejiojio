//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: high level of detail
#include <stdio.h>

int main() {
    // Declare and initialize variables
    unsigned int a = 0b10101010;
    unsigned int b = 0b01010101;
    unsigned int c;

    // Bitwise AND (&) operation
    c = a & b;
    printf("Bitwise AND (a & b): %u\n", c); // Output: 0b00000000

    // Bitwise OR (|) operation
    c = a | b;
    printf("Bitwise OR (a | b): %u\n", c); // Output: 0b11111111

    // Bitwise XOR (^) operation
    c = a ^ b;
    printf("Bitwise XOR (a ^ b): %u\n", c); // Output: 0b11111111

    // Bitwise NOT (~) operation
    c = ~a;
    printf("Bitwise NOT (~a): %u\n", c); // Output: 0b01010101

    // Bitwise left shift (<<) operation
    c = a << 2;
    printf("Bitwise left shift (a << 2): %u\n", c); // Output: 0b1010101000

    // Bitwise right shift (>>) operation
    c = a >> 2;
    printf("Bitwise right shift (a >> 2): %u\n", c); // Output: 0b00010101

    // Check if a bit is set using the bitwise AND (&) operator
    if (a & (1 << 3)) {
        printf("The 3rd bit of a is set\n");
    } else {
        printf("The 3rd bit of a is not set\n");
    }

    // Set a specific bit using the bitwise OR (|) operator
    a |= (1 << 5);
    printf("After setting the 5th bit: %u\n", a); // Output: 0b10101110

    // Clear a specific bit using the bitwise AND (&) operator and the bitwise complement (~) operator
    a &= ~(1 << 2);
    printf("After clearing the 2nd bit: %u\n", a); // Output: 0b10100110

    // Toggle a specific bit using the bitwise XOR (^) operator
    a ^= (1 << 4);
    printf("After toggling the 4th bit: %u\n", a); // Output: 0b10101001

    return 0;
}