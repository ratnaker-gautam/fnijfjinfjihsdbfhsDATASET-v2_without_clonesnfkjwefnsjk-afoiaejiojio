//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: Ada Lovelace
#include <stdio.h>

// Function to display the bits of an integer
void displayBits(unsigned int num) {
    for (int i = sizeof(num) * 8 - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

// Function to perform bitwise AND operation
unsigned int bitwiseAnd(unsigned int a, unsigned int b) {
    return a & b;
}

// Function to perform bitwise OR operation
unsigned int bitwiseOr(unsigned int a, unsigned int b) {
    return a | b;
}

// Function to perform bitwise XOR operation
unsigned int bitwiseXor(unsigned int a, unsigned int b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
unsigned int bitwiseNot(unsigned int a) {
    return ~a;
}

// Function to perform left shift operation
unsigned int leftShift(unsigned int a, unsigned int shift) {
    return a << shift;
}

// Function to perform right shift operation
unsigned int rightShift(unsigned int a, unsigned int shift) {
    return a >> shift;
}

// Function to change a specific bit of a number
unsigned int changeBit(unsigned int num, int position, int bitValue) {
    if (bitValue) {
        num |= (1 << position); // Set the bit
    } else {
        num &= ~(1 << position); // Clear the bit
    }
    return num;
}

// Function to count the number of set bits in an integer
int countSetBits(unsigned int num) {
    int count = 0;
    while (num) {
        count += num & 1; // Increment count if the last bit is set
        num >>= 1; // Shift right to check the next bit
    }
    return count;
}

// Function to swap two numbers using bitwise XOR
void swap(int *a, int *b) {
    if (a != b) {
        *a = *a ^ *b;
        *b = *a ^ *b;
        *a = *a ^ *b;
    }
}

// Function to demonstrate all bitwise operations
void demonstrateBitwiseOperations() {
    unsigned int num1 = 29;  // 0001 1101
    unsigned int num2 = 15;  // 0000 1111

    printf("Number 1: ");
    displayBits(num1);

    printf("Number 2: ");
    displayBits(num2);

    // Bitwise AND
    unsigned int andResult = bitwiseAnd(num1, num2);
    printf("Bitwise AND: ");
    displayBits(andResult);

    // Bitwise OR
    unsigned int orResult = bitwiseOr(num1, num2);
    printf("Bitwise OR: ");
    displayBits(orResult);

    // Bitwise XOR
    unsigned int xorResult = bitwiseXor(num1, num2);
    printf("Bitwise XOR: ");
    displayBits(xorResult);

    // Bitwise NOT
    unsigned int notResult = bitwiseNot(num1);
    printf("Bitwise NOT of num1: ");
    displayBits(notResult);

    // Left Shift
    unsigned int leftShiftResult = leftShift(num1, 2);
    printf("Left Shift num1 by 2: ");
    displayBits(leftShiftResult);

    // Right Shift
    unsigned int rightShiftResult = rightShift(num1, 2);
    printf("Right Shift num1 by 2: ");
    displayBits(rightShiftResult);

    // Change a specific bit
    unsigned int changedBitResult = changeBit(num1, 0, 0);
    printf("Change bit 0 of num1 to 0: ");
    displayBits(changedBitResult);

    // Count set bits
    int setBitsCount = countSetBits(num1);
    printf("Number of set bits in num1: %d\n", setBitsCount);
    
    // Swap example
    int a = 5, b = 10;
    printf("Before swapping: a = %d, b = %d\n", a, b);
    swap(&a, &b);
    printf("After swapping: a = %d, b = %d\n", a, b);
}

int main() {
    printf("Demonstrating Bitwise Operations\n");
    demonstrateBitwiseOperations();
    return 0;
}