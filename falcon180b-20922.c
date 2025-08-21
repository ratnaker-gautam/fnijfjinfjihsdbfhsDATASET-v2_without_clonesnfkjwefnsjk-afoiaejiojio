//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise OR operation on two integers
int bitwise_or(int a, int b) {
    return a | b;
}

// Function to perform bitwise AND operation on two integers
int bitwise_and(int a, int b) {
    return a & b;
}

// Function to perform bitwise XOR operation on two integers
int bitwise_xor(int a, int b) {
    return a ^ b;
}

// Function to perform bitwise shift left operation on an integer
int shift_left(int a, int n) {
    return a << n;
}

// Function to perform bitwise shift right operation on an integer
int shift_right(int a, int n) {
    return a >> n;
}

// Function to perform bitwise NOT operation on an integer
int bitwise_not(int a) {
    return ~a;
}

int main() {
    int a = 10, b = 20;

    // Bitwise OR operation
    printf("Bitwise OR of %d and %d is %d\n", a, b, bitwise_or(a, b));

    // Bitwise AND operation
    printf("Bitwise AND of %d and %d is %d\n", a, b, bitwise_and(a, b));

    // Bitwise XOR operation
    printf("Bitwise XOR of %d and %d is %d\n", a, b, bitwise_xor(a, b));

    // Bitwise shift left operation
    printf("Bitwise shift left of %d by 2 is %d\n", a, shift_left(a, 2));

    // Bitwise shift right operation
    printf("Bitwise shift right of %d by 2 is %d\n", a, shift_right(a, 2));

    // Bitwise NOT operation
    printf("Bitwise NOT of %d is %d\n", a, bitwise_not(a));

    return 0;
}