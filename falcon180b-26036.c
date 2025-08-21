//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND operation
void bitwise_and(unsigned int num1, unsigned int num2) {
    printf("Bitwise AND Operation:\n");
    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);
    printf("Result: %d\n\n", num1 & num2);
}

// Function to perform bitwise OR operation
void bitwise_or(unsigned int num1, unsigned int num2) {
    printf("Bitwise OR Operation:\n");
    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);
    printf("Result: %d\n\n", num1 | num2);
}

// Function to perform bitwise XOR operation
void bitwise_xor(unsigned int num1, unsigned int num2) {
    printf("Bitwise XOR Operation:\n");
    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);
    printf("Result: %d\n\n", num1 ^ num2);
}

// Function to perform bitwise NOT operation
void bitwise_not(unsigned int num) {
    printf("Bitwise NOT Operation:\n");
    printf("Number: %d\n", num);
    printf("Result: %d\n\n", ~num);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(unsigned int num, int shift) {
    printf("Bitwise Left Shift Operation:\n");
    printf("Number: %d\n", num);
    printf("Shift: %d\n", shift);
    printf("Result: %d\n\n", num << shift);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(unsigned int num, int shift) {
    printf("Bitwise Right Shift Operation:\n");
    printf("Number: %d\n", num);
    printf("Shift: %d\n", shift);
    printf("Result: %d\n\n", num >> shift);
}

// Main function
int main() {
    // Bitwise AND operation
    bitwise_and(5, 3);

    // Bitwise OR operation
    bitwise_or(5, 3);

    // Bitwise XOR operation
    bitwise_xor(5, 3);

    // Bitwise NOT operation
    bitwise_not(5);

    // Bitwise left shift operation
    bitwise_left_shift(5, 2);

    // Bitwise right shift operation
    bitwise_right_shift(5, 2);

    return 0;
}