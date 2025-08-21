//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND operation
void bitwise_and(int a, int b) {
    int result = a & b;
    printf("Result of bitwise AND operation: %d\n", result);
}

// Function to perform bitwise OR operation
void bitwise_or(int a, int b) {
    int result = a | b;
    printf("Result of bitwise OR operation: %d\n", result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(int a, int b) {
    int result = a ^ b;
    printf("Result of bitwise XOR operation: %d\n", result);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(int a, int b) {
    int result = a << b;
    printf("Result of bitwise left shift operation: %d\n", result);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(int a, int b) {
    int result = a >> b;
    printf("Result of bitwise right shift operation: %d\n", result);
}

int main() {
    int a = 10;
    int b = 5;

    // Perform bitwise AND operation
    bitwise_and(a, b);

    // Perform bitwise OR operation
    bitwise_or(a, b);

    // Perform bitwise XOR operation
    bitwise_xor(a, b);

    // Perform bitwise left shift operation
    bitwise_left_shift(a, 2);

    // Perform bitwise right shift operation
    bitwise_right_shift(a, 2);

    return 0;
}