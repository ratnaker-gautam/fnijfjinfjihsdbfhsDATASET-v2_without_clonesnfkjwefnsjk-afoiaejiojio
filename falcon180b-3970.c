//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

// Function to print the binary equivalent of a decimal number
void print_binary(int n) {
    if (n == 0) {
        printf("0");
    } else {
        printf("%d", n);
        print_binary(n / 2);
    }
}

// Function to perform bitwise AND operation
int bitwise_and(int a, int b) {
    return a & b;
}

// Function to perform bitwise OR operation
int bitwise_or(int a, int b) {
    return a | b;
}

// Function to perform bitwise XOR operation
int bitwise_xor(int a, int b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
int bitwise_not(int a) {
    return ~a;
}

// Function to perform bitwise left shift operation
int bitwise_left_shift(int a, int b) {
    return a << b;
}

// Function to perform bitwise right shift operation
int bitwise_right_shift(int a, int b) {
    return a >> b;
}

// Main function to demonstrate bitwise operations
int main() {
    // Declare variables
    int num1, num2;

    // Initialize variables
    num1 = 60;
    num2 = 13;

    // Demonstrate bitwise AND operation
    printf("Bitwise AND operation: ");
    printf("%d AND %d = ", num1, num2);
    printf("%d\n", bitwise_and(num1, num2));

    // Demonstrate bitwise OR operation
    printf("Bitwise OR operation: ");
    printf("%d OR %d = ", num1, num2);
    printf("%d\n", bitwise_or(num1, num2));

    // Demonstrate bitwise XOR operation
    printf("Bitwise XOR operation: ");
    printf("%d XOR %d = ", num1, num2);
    printf("%d\n", bitwise_xor(num1, num2));

    // Demonstrate bitwise NOT operation
    printf("Bitwise NOT operation: ");
    printf("%d = ", num1);
    printf("%d\n", bitwise_not(num1));

    // Demonstrate bitwise left shift operation
    printf("Bitwise left shift operation: ");
    printf("%d << %d = ", num1, num2);
    printf("%d\n", bitwise_left_shift(num1, num2));

    // Demonstrate bitwise right shift operation
    printf("Bitwise right shift operation: ");
    printf("%d >> %d = ", num1, num2);
    printf("%d\n", bitwise_right_shift(num1, num2));

    return 0;
}