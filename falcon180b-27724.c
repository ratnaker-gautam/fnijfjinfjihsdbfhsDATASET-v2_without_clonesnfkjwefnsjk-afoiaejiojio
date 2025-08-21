//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to perform bitwise AND operation
void bitwise_and(unsigned int a, unsigned int b) {
    unsigned int result = a & b;
    printf("Bitwise AND result: %d\n", result);
}

// Function to perform bitwise OR operation
void bitwise_or(unsigned int a, unsigned int b) {
    unsigned int result = a | b;
    printf("Bitwise OR result: %d\n", result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(unsigned int a, unsigned int b) {
    unsigned int result = a ^ b;
    printf("Bitwise XOR result: %d\n", result);
}

// Function to perform bitwise NOT operation
void bitwise_not(unsigned int a) {
    unsigned int result = ~a;
    printf("Bitwise NOT result: %d\n", result);
}

// Function to perform bitwise shift left operation
void bitwise_shift_left(unsigned int a, int n) {
    unsigned int result = a << n;
    printf("Bitwise shift left result: %d\n", result);
}

// Function to perform bitwise shift right operation
void bitwise_shift_right(unsigned int a, int n) {
    unsigned int result = a >> n;
    printf("Bitwise shift right result: %d\n", result);
}

int main() {
    // Example usage
    unsigned int a = 0b10101010;
    unsigned int b = 0b11111111;

    printf("Bitwise AND:\n");
    bitwise_and(a, b);

    printf("Bitwise OR:\n");
    bitwise_or(a, b);

    printf("Bitwise XOR:\n");
    bitwise_xor(a, b);

    printf("Bitwise NOT:\n");
    bitwise_not(a);

    printf("Bitwise shift left by 2:\n");
    bitwise_shift_left(a, 2);

    printf("Bitwise shift right by 2:\n");
    bitwise_shift_right(a, 2);

    return 0;
}