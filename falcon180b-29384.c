//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: innovative
#include <stdio.h>

// Function to perform bitwise AND operation
unsigned int bitwise_and(unsigned int a, unsigned int b) {
    return a & b;
}

// Function to perform bitwise OR operation
unsigned int bitwise_or(unsigned int a, unsigned int b) {
    return a | b;
}

// Function to perform bitwise XOR operation
unsigned int bitwise_xor(unsigned int a, unsigned int b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
unsigned int bitwise_not(unsigned int a) {
    return ~a;
}

// Function to perform bitwise left shift operation
unsigned int bitwise_left_shift(unsigned int a, int n) {
    return a << n;
}

// Function to perform bitwise right shift operation
unsigned int bitwise_right_shift(unsigned int a, int n) {
    return a >> n;
}

// Function to check if a number is a power of 2
int is_power_of_two(unsigned int n) {
    return (n & (n - 1)) == 0;
}

int main() {
    // Example usage
    unsigned int a = 0b10101010;
    unsigned int b = 0b01010101;

    printf("Bitwise AND: %u\n", bitwise_and(a, b));
    printf("Bitwise OR: %u\n", bitwise_or(a, b));
    printf("Bitwise XOR: %u\n", bitwise_xor(a, b));
    printf("Bitwise NOT: %u\n", bitwise_not(a));
    printf("Bitwise left shift: %u\n", bitwise_left_shift(a, 2));
    printf("Bitwise right shift: %u\n", bitwise_right_shift(a, 2));
    printf("Is %u a power of 2? %s\n", a, is_power_of_two(a)? "Yes" : "No");

    return 0;
}