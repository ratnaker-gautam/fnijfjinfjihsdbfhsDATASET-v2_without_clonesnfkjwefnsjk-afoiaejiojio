//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Cyberpunk
#include <stdio.h>

// Function to perform bitwise AND operation
void bitwise_and(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 & num2;
    printf("Bitwise AND of %u and %u is %u\n", num1, num2, result);
}

// Function to perform bitwise OR operation
void bitwise_or(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 | num2;
    printf("Bitwise OR of %u and %u is %u\n", num1, num2, result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 ^ num2;
    printf("Bitwise XOR of %u and %u is %u\n", num1, num2, result);
}

// Function to perform bitwise NOT operation
void bitwise_not(unsigned int num) {
    unsigned int result = ~num;
    printf("Bitwise NOT of %u is %u\n", num, result);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(unsigned int num, int shift) {
    unsigned int result = num << shift;
    printf("Bitwise left shift of %u by %d is %u\n", num, shift, result);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(unsigned int num, int shift) {
    unsigned int result = num >> shift;
    printf("Bitwise right shift of %u by %d is %u\n", num, shift, result);
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11010000;

    // Bitwise AND operation
    bitwise_and(num1, num2);

    // Bitwise OR operation
    bitwise_or(num1, num2);

    // Bitwise XOR operation
    bitwise_xor(num1, num2);

    // Bitwise NOT operation
    bitwise_not(num1);

    // Bitwise left shift operation
    bitwise_left_shift(num1, 2);

    // Bitwise right shift operation
    bitwise_right_shift(num1, 2);

    return 0;
}