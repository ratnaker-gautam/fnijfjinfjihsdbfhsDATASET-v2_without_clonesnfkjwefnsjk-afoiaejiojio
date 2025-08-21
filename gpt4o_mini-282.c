//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: grateful
#include <stdio.h>

void printBinary(int n, int bits) {
    for (int i = bits - 1; i >= 0; i--) {
        printf("%d", (n & (1 << i)) ? 1 : 0);
    }
    printf("\n");
}

// Function to demonstrate bitwise AND operation
void bitwiseAndDemo(int a, int b) {
    printf("Bitwise AND between ");
    printBinary(a, 8);
    printf(" and ");
    printBinary(b, 8);
    printf("is: ");
    printBinary(a & b, 8);
}

// Function to demonstrate bitwise OR operation
void bitwiseOrDemo(int a, int b) {
    printf("Bitwise OR between ");
    printBinary(a, 8);
    printf(" and ");
    printBinary(b, 8);
    printf("is: ");
    printBinary(a | b, 8);
}

// Function to demonstrate bitwise XOR operation
void bitwiseXorDemo(int a, int b) {
    printf("Bitwise XOR between ");
    printBinary(a, 8);
    printf(" and ");
    printBinary(b, 8);
    printf("is: ");
    printBinary(a ^ b, 8);
}

// Function to demonstrate bitwise NOT operation
void bitwiseNotDemo(int a) {
    printf("Bitwise NOT of ");
    printBinary(a, 8);
    printf("is: ");
    printBinary(~a, 8);
}

// Function to demonstrate left shift operation
void leftShiftDemo(int a, int shift) {
    printf("Left shifting ");
    printBinary(a, 8);
    printf("by %d gives: ", shift);
    printBinary(a << shift, 8);
}

// Function to demonstrate right shift operation
void rightShiftDemo(int a, int shift) {
    printf("Right shifting ");
    printBinary(a, 8);
    printf("by %d gives: ", shift);
    printBinary(a >> shift, 8);
}

// Main function to run demonstrations
int main() {
    printf("Welcome to the Bitwise Operations Demonstration!\n");
    printf("Let's explore the beauty of bitwise operations in C.\n");

    int a = 29; // 00011101
    int b = 15; // 00001111

    printf("\nStarting with our two sample integers:\n");
    printf("Integer 'a': ");
    printBinary(a, 8);
    printf("Integer 'b': ");
    printBinary(b, 8);

    printf("\n=============================\n");

    // Demonstrating AND operation
    bitwiseAndDemo(a, b);
    printf("\n=============================\n");

    // Demonstrating OR operation
    bitwiseOrDemo(a, b);
    printf("\n=============================\n");

    // Demonstrating XOR operation
    bitwiseXorDemo(a, b);
    printf("\n=============================\n");

    // Demonstrating NOT operation
    bitwiseNotDemo(a);
    printf("\n=============================\n");

    // Demonstrating left shift operation
    int shiftLeft = 2;
    leftShiftDemo(a, shiftLeft);
    printf("\n=============================\n");

    // Demonstrating right shift operation
    int shiftRight = 2;
    rightShiftDemo(a, shiftRight);
    printf("\n=============================\n");

    printf("Thank you for exploring this wonderful world of bitwise operations!\n");
    printf("Feel free to modify the values of 'a' and 'b' in the code to see more examples.\n");
    
    return 0;
}