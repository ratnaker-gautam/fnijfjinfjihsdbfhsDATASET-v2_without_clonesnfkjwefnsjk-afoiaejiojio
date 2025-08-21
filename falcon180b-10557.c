//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform bitwise AND operation
unsigned char bitwise_and(unsigned char a, unsigned char b) {
    return a & b;
}

// Function to perform bitwise OR operation
unsigned char bitwise_or(unsigned char a, unsigned char b) {
    return a | b;
}

// Function to perform bitwise XOR operation
unsigned char bitwise_xor(unsigned char a, unsigned char b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
unsigned char bitwise_not(unsigned char a) {
    return ~a;
}

// Function to perform bitwise left shift operation
unsigned char bitwise_left_shift(unsigned char a, int n) {
    return a << n;
}

// Function to perform bitwise right shift operation
unsigned char bitwise_right_shift(unsigned char a, int n) {
    return a >> n;
}

// Function to perform bitwise rotation operation
unsigned char bitwise_rotation(unsigned char a, int n) {
    return (a << n) | (a >> (8 - n));
}

int main() {
    // Example usage of bitwise operations
    unsigned char a = 0b10101010;
    unsigned char b = 0b01010101;

    printf("Bitwise AND: %d\n", bitwise_and(a, b));
    printf("Bitwise OR: %d\n", bitwise_or(a, b));
    printf("Bitwise XOR: %d\n", bitwise_xor(a, b));
    printf("Bitwise NOT: %d\n", bitwise_not(a));
    printf("Bitwise left shift: %d\n", bitwise_left_shift(a, 2));
    printf("Bitwise right shift: %d\n", bitwise_right_shift(a, 2));
    printf("Bitwise rotation: %d\n", bitwise_rotation(a, 2));

    return 0;
}