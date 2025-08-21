//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>

// Function to perform bitwise AND operation
void bitwise_and(unsigned char a, unsigned char b) {
    printf("Bitwise AND of %d and %d is %d\n", a, b, a & b);
}

// Function to perform bitwise OR operation
void bitwise_or(unsigned char a, unsigned char b) {
    printf("Bitwise OR of %d and %d is %d\n", a, b, a | b);
}

// Function to perform bitwise XOR operation
void bitwise_xor(unsigned char a, unsigned char b) {
    printf("Bitwise XOR of %d and %d is %d\n", a, b, a ^ b);
}

// Function to perform bitwise NOT operation
void bitwise_not(unsigned char a) {
    printf("Bitwise NOT of %d is %d\n", a, ~a);
}

// Function to perform bitwise shift left operation
void bitwise_left_shift(unsigned char a, int n) {
    printf("Bitwise left shift of %d by %d is %d\n", a, n, a << n);
}

// Function to perform bitwise shift right operation
void bitwise_right_shift(unsigned char a, int n) {
    printf("Bitwise right shift of %d by %d is %d\n", a, n, a >> n);
}

int main() {
    // Testing bitwise AND operation
    bitwise_and(5, 3);
    
    // Testing bitwise OR operation
    bitwise_or(5, 3);
    
    // Testing bitwise XOR operation
    bitwise_xor(5, 3);
    
    // Testing bitwise NOT operation
    bitwise_not(5);
    
    // Testing bitwise shift left operation
    bitwise_left_shift(5, 2);
    
    // Testing bitwise shift right operation
    bitwise_right_shift(5, 2);

    return 0;
}