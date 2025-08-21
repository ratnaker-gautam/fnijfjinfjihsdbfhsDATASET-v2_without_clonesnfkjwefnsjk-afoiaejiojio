//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise OR operation
void bitwise_or(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);
}

// Function to perform bitwise AND operation
void bitwise_and(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(unsigned int num1, unsigned int num2) {
    unsigned int result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);
}

// Function to perform bitwise NOT operation
void bitwise_not(unsigned int num) {
    unsigned int result = ~num;
    printf("Bitwise NOT of %d is %d\n", num, result);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(unsigned int num, int shift) {
    unsigned int result = num << shift;
    printf("Bitwise left shift of %d by %d is %d\n", num, shift, result);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(unsigned int num, int shift) {
    unsigned int result = num >> shift;
    printf("Bitwise right shift of %d by %d is %d\n", num, shift, result);
}

int main() {
    // Example usage of bitwise operations
    bitwise_or(5, 7);
    bitwise_and(5, 7);
    bitwise_xor(5, 7);
    bitwise_not(5);
    bitwise_left_shift(5, 2);
    bitwise_right_shift(5, 2);

    return 0;
}