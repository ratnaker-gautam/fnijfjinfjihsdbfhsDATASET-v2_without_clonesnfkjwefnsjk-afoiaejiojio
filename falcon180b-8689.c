//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

/* Function to perform bitwise AND operation */
unsigned int bitwise_and(unsigned int a, unsigned int b) {
    return a & b;
}

/* Function to perform bitwise OR operation */
unsigned int bitwise_or(unsigned int a, unsigned int b) {
    return a | b;
}

/* Function to perform bitwise XOR operation */
unsigned int bitwise_xor(unsigned int a, unsigned int b) {
    return a ^ b;
}

/* Function to perform bitwise NOT operation */
unsigned int bitwise_not(unsigned int a) {
    return ~a;
}

/* Function to perform bitwise left shift operation */
unsigned int bitwise_left_shift(unsigned int a, int b) {
    return a << b;
}

/* Function to perform bitwise right shift operation */
unsigned int bitwise_right_shift(unsigned int a, int b) {
    return a >> b;
}

/* Main function */
int main() {
    /* Example 1: Bitwise AND operation */
    unsigned int a = 0b10101010;
    unsigned int b = 0b00110011;
    unsigned int result = bitwise_and(a, b);
    printf("Result of bitwise AND operation: %u\n", result);

    /* Example 2: Bitwise OR operation */
    unsigned int c = 0b11001100;
    unsigned int d = 0b10101010;
    result = bitwise_or(c, d);
    printf("Result of bitwise OR operation: %u\n", result);

    /* Example 3: Bitwise XOR operation */
    unsigned int e = 0b10010110;
    unsigned int f = 0b11001100;
    result = bitwise_xor(e, f);
    printf("Result of bitwise XOR operation: %u\n", result);

    /* Example 4: Bitwise NOT operation */
    unsigned int g = 0b10101010;
    result = bitwise_not(g);
    printf("Result of bitwise NOT operation: %u\n", result);

    /* Example 5: Bitwise left shift operation */
    unsigned int h = 0b10101010;
    int shift = 4;
    result = bitwise_left_shift(h, shift);
    printf("Result of bitwise left shift operation: %u\n", result);

    /* Example 6: Bitwise right shift operation */
    int i = 0b10101010;
    shift = 4;
    result = bitwise_right_shift(i, shift);
    printf("Result of bitwise right shift operation: %u\n", result);

    return 0;
}