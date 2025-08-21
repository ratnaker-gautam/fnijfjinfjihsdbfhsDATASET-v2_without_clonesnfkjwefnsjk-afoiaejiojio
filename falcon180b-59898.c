//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: mathematical
#include <stdio.h>

// Function to perform bitwise AND operation on two numbers
unsigned int bitwise_and(unsigned int num1, unsigned int num2) {
    return num1 & num2;
}

// Function to perform bitwise OR operation on two numbers
unsigned int bitwise_or(unsigned int num1, unsigned int num2) {
    return num1 | num2;
}

// Function to perform bitwise XOR operation on two numbers
unsigned int bitwise_xor(unsigned int num1, unsigned int num2) {
    return num1 ^ num2;
}

// Function to perform bitwise NOT operation on a number
unsigned int bitwise_not(unsigned int num) {
    return ~num;
}

// Function to perform bitwise left shift operation on a number
unsigned int bitwise_left_shift(unsigned int num, int shift) {
    return num << shift;
}

// Function to perform bitwise right shift operation on a number
unsigned int bitwise_right_shift(unsigned int num, int shift) {
    return num >> shift;
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11110000;

    // Bitwise AND operation
    unsigned int result1 = bitwise_and(num1, num2);
    printf("Bitwise AND operation result: %u\n", result1);

    // Bitwise OR operation
    unsigned int result2 = bitwise_or(num1, num2);
    printf("Bitwise OR operation result: %u\n", result2);

    // Bitwise XOR operation
    unsigned int result3 = bitwise_xor(num1, num2);
    printf("Bitwise XOR operation result: %u\n", result3);

    // Bitwise NOT operation
    unsigned int result4 = bitwise_not(num1);
    printf("Bitwise NOT operation result: %u\n", result4);

    // Bitwise left shift operation
    unsigned int result5 = bitwise_left_shift(num1, 2);
    printf("Bitwise left shift operation result: %u\n", result5);

    // Bitwise right shift operation
    unsigned int result6 = bitwise_right_shift(num1, 2);
    printf("Bitwise right shift operation result: %u\n", result6);

    return 0;
}