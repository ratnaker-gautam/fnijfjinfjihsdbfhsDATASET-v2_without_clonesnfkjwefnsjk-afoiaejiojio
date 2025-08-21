//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to print binary representation of a number
void print_binary(unsigned int num) {
    char binary[33];
    int i = 0;
    while (num > 0) {
        binary[i++] = num % 2 + '0';
        num /= 2;
    }
    binary[i] = '\0';
    printf("%s\n", binary);
}

// Function to perform bitwise AND operation
unsigned int bitwise_and(unsigned int num1, unsigned int num2) {
    return num1 & num2;
}

// Function to perform bitwise OR operation
unsigned int bitwise_or(unsigned int num1, unsigned int num2) {
    return num1 | num2;
}

// Function to perform bitwise XOR operation
unsigned int bitwise_xor(unsigned int num1, unsigned int num2) {
    return num1 ^ num2;
}

// Function to perform bitwise NOT operation
unsigned int bitwise_not(unsigned int num) {
    return ~num;
}

// Function to perform bitwise left shift operation
unsigned int bitwise_left_shift(unsigned int num, int shift) {
    return num << shift;
}

// Function to perform bitwise right shift operation
unsigned int bitwise_right_shift(unsigned int num, int shift) {
    return num >> shift;
}

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11110000;

    printf("Binary representation of num1: ");
    print_binary(num1);
    printf("Binary representation of num2: ");
    print_binary(num2);

    unsigned int result_and = bitwise_and(num1, num2);
    unsigned int result_or = bitwise_or(num1, num2);
    unsigned int result_xor = bitwise_xor(num1, num2);
    unsigned int result_not = bitwise_not(num1);
    unsigned int result_left_shift = bitwise_left_shift(num1, 4);
    unsigned int result_right_shift = bitwise_right_shift(num1, 4);

    printf("Result of bitwise AND operation: ");
    print_binary(result_and);
    printf("Result of bitwise OR operation: ");
    print_binary(result_or);
    printf("Result of bitwise XOR operation: ");
    print_binary(result_xor);
    printf("Result of bitwise NOT operation: ");
    print_binary(result_not);
    printf("Result of bitwise left shift operation: ");
    print_binary(result_left_shift);
    printf("Result of bitwise right shift operation: ");
    print_binary(result_right_shift);

    return 0;
}