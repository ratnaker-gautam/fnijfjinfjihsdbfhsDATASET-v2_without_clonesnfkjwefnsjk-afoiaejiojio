//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: enthusiastic
#include <stdio.h>

// Function to print the binary representation of a number
void printBinary(int num) {
    // Assuming an int is 32 bits
    for (int i = 31; i >= 0; i--) {
        int bit = (num >> i) & 1; // Shifts right and masks with 1
        printf("%d", bit);
    }
    printf("\n");
}

// Function to perform AND operation
void bitwiseAND(int a, int b) {
    int result = a & b;
    printf("Bitwise AND of ");
    printBinary(a);
    printf("and ");
    printBinary(b);
    printf("is ");
    printBinary(result);
}

// Function to perform OR operation
void bitwiseOR(int a, int b) {
    int result = a | b;
    printf("Bitwise OR of ");
    printBinary(a);
    printf("and ");
    printBinary(b);
    printf("is ");
    printBinary(result);
}

// Function to perform XOR operation
void bitwiseXOR(int a, int b) {
    int result = a ^ b;
    printf("Bitwise XOR of ");
    printBinary(a);
    printf("and ");
    printBinary(b);
    printf("is ");
    printBinary(result);
}

// Function to perform NOT operation
void bitwiseNOT(int a) {
    int result = ~a;
    printf("Bitwise NOT of ");
    printBinary(a);
    printf("is ");
    printBinary(result);
}

// Function to perform left shift operation
void leftShift(int a, int positions) {
    int result = a << positions;
    printf("%d left shifted by %d positions is ", a, positions);
    printBinary(result);
}

// Function to perform right shift operation
void rightShift(int a, int positions) {
    int result = a >> positions;
    printf("%d right shifted by %d positions is ", a, positions);
    printBinary(result);
}

// Main function
int main() {
    // Let's get started with some exciting bitwise operations!
    int a = 29; // 00000000000000000000000000011101
    int b = 15; // 00000000000000000000000000001111

    printf("Welcome to the Bitwise Adventure!\n\n");

    printf("Let's explore two numbers:\n");
    printf("a = %d  => ", a);
    printBinary(a);
    printf("b = %d  => ", b);
    printBinary(b);
    printf("\n");

    // Perform bitwise AND
    bitwiseAND(a, b);
    printf("\n");

    // Perform bitwise OR
    bitwiseOR(a, b);
    printf("\n");

    // Perform bitwise XOR
    bitwiseXOR(a, b);
    printf("\n");

    // Perform bitwise NOT on a
    bitwiseNOT(a);
    printf("\n");

    // Perform bitwise NOT on b
    bitwiseNOT(b);
    printf("\n");

    // Perform left shift
    int shift_positions = 2;
    leftShift(a, shift_positions);
    printf("\n");

    // Perform right shift
    rightShift(a, shift_positions);
    printf("\n");

    // Extra fun: Demonstrate left shift and right shift on b
    printf("Now, let's check some shifts for b...\n");
    leftShift(b, shift_positions);
    printf("\n");
    rightShift(b, shift_positions);
    printf("\n");

    printf("Thus concludes our bitwise journey! Remember, a byte of code is worth a thousand bits!\n");
    
    return 0;
}