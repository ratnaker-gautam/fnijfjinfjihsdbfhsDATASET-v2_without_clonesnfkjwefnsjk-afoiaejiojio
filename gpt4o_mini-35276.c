//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: standalone
#include <stdio.h>

// Function to print the binary representation of a number
void printBinary(int n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        int bit = (n >> i) & 1;
        printf("%d", bit);
    }
    printf("\n");
}

// Function to demonstrate bitwise operations
void bitwiseOperationsDemo(int a, int b) {
    printf("First Number: %d\n", a);
    printf("Second Number: %d\n", b);
    
    printf("Binary Representation:\n");
    printf("a: ");
    printBinary(a);
    printf("b: ");
    printBinary(b);

    // Bitwise AND
    int andResult = a & b;
    printf("a & b = %d\n", andResult);
    printf("Binary: ");
    printBinary(andResult);

    // Bitwise OR
    int orResult = a | b;
    printf("a | b = %d\n", orResult);
    printf("Binary: ");
    printBinary(orResult);

    // Bitwise XOR
    int xorResult = a ^ b;
    printf("a ^ b = %d\n", xorResult);
    printf("Binary: ");
    printBinary(xorResult);

    // Bitwise NOT
    int notA = ~a;
    printf("~a = %d\n", notA);
    printf("Binary: ");
    printBinary(notA);
    
    int notB = ~b;
    printf("~b = %d\n", notB);
    printf("Binary: ");
    printBinary(notB);
    
    // Left shift
    int leftShiftA = a << 2; // Shift left by 2
    printf("a << 2 = %d\n", leftShiftA);
    printf("Binary: ");
    printBinary(leftShiftA);

    // Right shift
    int rightShiftA = a >> 2; // Shift right by 2
    printf("a >> 2 = %d\n", rightShiftA);
    printf("Binary: ");
    printBinary(rightShiftA);
}

// Function to set, clear, and toggle bits
void manipulateBits(int* num, int bitPosition) {
    printf("Manipulating bits of %d at position %d:\n", *num, bitPosition);

    // Set the bit at bitPosition
    *num |= (1 << bitPosition);
    printf("Set bit: %d\n", *num);
    printf("Binary: ");
    printBinary(*num);

    // Clear the bit at bitPosition
    *num &= ~(1 << bitPosition);
    printf("Clear bit: %d\n", *num);
    printf("Binary: ");
    printBinary(*num);

    // Toggle the bit at bitPosition
    *num ^= (1 << bitPosition);
    printf("Toggle bit: %d\n", *num);
    printf("Binary: ");
    printBinary(*num);
}

int main() {
    int a = 29; // 0001 1101 in binary
    int b = 15; // 0000 1111 in binary

    // Demonstrate basic bitwise operations
    bitwiseOperationsDemo(a, b);

    // Bit manipulation tasks
    int num = 29; // Initial number to manipulate
    int bitPosition = 3; // Position of the bit to manipulate

    manipulateBits(&num, bitPosition);

    // Example of finding the number of 1 bits in an integer
    int count = 0;
    for (int i = 0; i < sizeof(num) * 8; i++) {
        if ((num >> i) & 1) {
            count++;
        }
    }
    printf("Number of 1 bits in %d: %d\n", num, count);

    // Example of creating a mask
    int mask = 0xFF; // 1111 1111 in binary
    printf("Mask: %d\n", mask);
    printf("Binary: ");
    printBinary(mask);

    // Performing AND operation with mask
    int maskedNum = num & mask;
    printf("Masked Number: %d\n", maskedNum);
    printf("Binary: ");
    printBinary(maskedNum);

    // Final thoughts
    printf("Bitwise operations provide powerful tools for low-level programming.\n");
    printf("Understanding these can help optimize performance and resource usage.\n");

    return 0;
}