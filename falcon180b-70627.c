//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to perform bitwise AND operation on two integers
void bitwise_and(int num1, int num2) {
    int result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);
}

// Function to perform bitwise OR operation on two integers
void bitwise_or(int num1, int num2) {
    int result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);
}

// Function to perform bitwise XOR operation on two integers
void bitwise_xor(int num1, int num2) {
    int result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);
}

// Function to perform bitwise NOT operation on an integer
void bitwise_not(int num) {
    int result = ~num;
    printf("Bitwise NOT of %d is %d\n", num, result);
}

// Function to perform bitwise left shift operation on an integer
void bitwise_left_shift(int num, int shift) {
    int result = num << shift;
    printf("Bitwise left shift of %d by %d is %d\n", num, shift, result);
}

// Function to perform bitwise right shift operation on an integer
void bitwise_right_shift(int num, int shift) {
    int result = num >> shift;
    printf("Bitwise right shift of %d by %d is %d\n", num, shift, result);
}

// Main function
int main() {
    // Example usage of bitwise AND operation
    bitwise_and(5, 3);

    // Example usage of bitwise OR operation
    bitwise_or(5, 3);

    // Example usage of bitwise XOR operation
    bitwise_xor(5, 3);

    // Example usage of bitwise NOT operation
    bitwise_not(5);

    // Example usage of bitwise left shift operation
    bitwise_left_shift(5, 2);

    // Example usage of bitwise right shift operation
    bitwise_right_shift(5, 2);

    return 0;
}