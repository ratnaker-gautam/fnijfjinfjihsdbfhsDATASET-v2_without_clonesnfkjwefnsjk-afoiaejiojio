//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: immersive
#include <stdio.h>

// Program to demonstrate bitwise operations in C

// Function to perform bitwise AND operation
void bitwise_and(int a, int b) {
    int result = a & b;
    printf("Bitwise AND of %d and %d is: %d\n", a, b, result);
}

// Function to perform bitwise OR operation
void bitwise_or(int a, int b) {
    int result = a | b;
    printf("Bitwise OR of %d and %d is: %d\n", a, b, result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(int a, int b) {
    int result = a ^ b;
    printf("Bitwise XOR of %d and %d is: %d\n", a, b, result);
}

// Function to perform bitwise NOT operation
void bitwise_not(int a) {
    int result = ~a;
    printf("Bitwise NOT of %d is: %d\n", a, result);
}

// Function to perform bitwise left shift operation
void bitwise_left_shift(int a, int b) {
    int result = a << b;
    printf("Bitwise left shift of %d by %d is: %d\n", a, b, result);
}

// Function to perform bitwise right shift operation
void bitwise_right_shift(int a, int b) {
    int result = a >> b;
    printf("Bitwise right shift of %d by %d is: %d\n", a, b, result);
}

int main() {
    int a = 10, b = 5;

    // Bitwise AND operation
    bitwise_and(a, b);

    // Bitwise OR operation
    bitwise_or(a, b);

    // Bitwise XOR operation
    bitwise_xor(a, b);

    // Bitwise NOT operation
    bitwise_not(a);

    // Bitwise left shift operation
    bitwise_left_shift(a, 2);

    // Bitwise right shift operation
    bitwise_right_shift(a, 2);

    return 0;
}