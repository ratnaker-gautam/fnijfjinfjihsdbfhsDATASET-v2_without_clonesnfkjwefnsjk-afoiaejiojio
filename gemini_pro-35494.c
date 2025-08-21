//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND on two numbers
unsigned int bitwise_and(unsigned int a, unsigned int b) {
    return a & b;
}

// Function to perform bitwise OR on two numbers
unsigned int bitwise_or(unsigned int a, unsigned int b) {
    return a | b;
}

// Function to perform bitwise XOR on two numbers
unsigned int bitwise_xor(unsigned int a, unsigned int b) {
    return a ^ b;
}

// Function to perform bitwise NOT on a number
unsigned int bitwise_not(unsigned int a) {
    return ~a;
}

// Function to perform bitwise left shift on a number
unsigned int bitwise_left_shift(unsigned int a, unsigned int b) {
    return a << b;
}

// Function to perform bitwise right shift on a number
unsigned int bitwise_right_shift(unsigned int a, unsigned int b) {
    return a >> b;
}

// Function to print the binary representation of a number
void print_binary(unsigned int a) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (a >> i) & 1);
    }
    printf("\n");
}

int main() {
    // Initialize two numbers
    unsigned int a = 12;
    unsigned int b = 25;

    // Perform bitwise AND on the two numbers
    unsigned int result_and = bitwise_and(a, b);

    // Perform bitwise OR on the two numbers
    unsigned int result_or = bitwise_or(a, b);

    // Perform bitwise XOR on the two numbers
    unsigned int result_xor = bitwise_xor(a, b);

    // Perform bitwise NOT on the first number
    unsigned int result_not = bitwise_not(a);

    // Perform bitwise left shift on the first number by 2 positions
    unsigned int result_left_shift = bitwise_left_shift(a, 2);

    // Perform bitwise right shift on the first number by 2 positions
    unsigned int result_right_shift = bitwise_right_shift(a, 2);

    // Print the results
    printf("Binary representation of %u: ", a);
    print_binary(a);
    printf("Binary representation of %u: ", b);
    print_binary(b);
    printf("Result of bitwise AND: %u\n", result_and);
    printf("Binary representation of %u: ", result_and);
    print_binary(result_and);
    printf("Result of bitwise OR: %u\n", result_or);
    printf("Binary representation of %u: ", result_or);
    print_binary(result_or);
    printf("Result of bitwise XOR: %u\n", result_xor);
    printf("Binary representation of %u: ", result_xor);
    print_binary(result_xor);
    printf("Result of bitwise NOT: %u\n", result_not);
    printf("Binary representation of %u: ", result_not);
    print_binary(result_not);
    printf("Result of bitwise left shift: %u\n", result_left_shift);
    printf("Binary representation of %u: ", result_left_shift);
    print_binary(result_left_shift);
    printf("Result of bitwise right shift: %u\n", result_right_shift);
    printf("Binary representation of %u: ", result_right_shift);
    print_binary(result_right_shift);

    return 0;
}