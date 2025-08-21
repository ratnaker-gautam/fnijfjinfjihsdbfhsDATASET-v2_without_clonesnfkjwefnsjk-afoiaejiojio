//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND operation
unsigned int bitwise_and(unsigned int a, unsigned int b) {
    return (a & b);
}

// Function to perform bitwise OR operation
unsigned int bitwise_or(unsigned int a, unsigned int b) {
    return (a | b);
}

// Function to perform bitwise XOR operation
unsigned int bitwise_xor(unsigned int a, unsigned int b) {
    return (a ^ b);
}

// Function to perform bitwise NOT operation
unsigned int bitwise_not(unsigned int a) {
    return (~a);
}

// Function to perform bitwise left shift operation
unsigned int bitwise_left_shift(unsigned int a, int b) {
    return (a << b);
}

// Function to perform bitwise right shift operation
unsigned int bitwise_right_shift(unsigned int a, int b) {
    return (a >> b);
}

int main() {
    unsigned int num1 = 0b1101011;
    unsigned int num2 = 0b1010101;

    // Bitwise AND operation
    unsigned int result1 = bitwise_and(num1, num2);
    printf("Bitwise AND of %u and %u is %u\n", num1, num2, result1);

    // Bitwise OR operation
    unsigned int result2 = bitwise_or(num1, num2);
    printf("Bitwise OR of %u and %u is %u\n", num1, num2, result2);

    // Bitwise XOR operation
    unsigned int result3 = bitwise_xor(num1, num2);
    printf("Bitwise XOR of %u and %u is %u\n", num1, num2, result3);

    // Bitwise NOT operation
    unsigned int result4 = bitwise_not(num1);
    printf("Bitwise NOT of %u is %u\n", num1, result4);

    // Bitwise left shift operation
    unsigned int result5 = bitwise_left_shift(num1, 3);
    printf("Bitwise left shift of %u by 3 is %u\n", num1, result5);

    // Bitwise right shift operation
    unsigned int result6 = bitwise_right_shift(num1, 3);
    printf("Bitwise right shift of %u by 3 is %u\n", num1, result6);

    return 0;
}