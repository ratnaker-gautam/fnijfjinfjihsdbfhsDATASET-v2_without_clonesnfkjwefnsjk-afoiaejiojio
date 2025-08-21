//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: authentic
#include <stdio.h>

#define MAX_BITS 8

// Function to print binary representation of a number
void printBinary(unsigned int num) {
    for (int i = MAX_BITS - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf(" ");
}

// Function to perform bitwise operations
void bitwiseOperations(unsigned int a, unsigned int b) {
    unsigned int andResult = a & b;
    unsigned int orResult = a | b;
    unsigned int xorResult = a ^ b;
    unsigned int notA = ~a;
    unsigned int notB = ~b;
    unsigned int leftShiftA = a << 1;
    unsigned int rightShiftA = a >> 1;

    printf("Bitwise Operations:\n");
    printf("A: ");
    printBinary(a);
    printf("\nB: ");
    printBinary(b);
    printf("\nA AND B: ");
    printBinary(andResult);
    printf("\nA OR B: ");
    printBinary(orResult);
    printf("\nA XOR B: ");
    printBinary(xorResult);
    printf("\nNOT A: ");
    printBinary(notA);
    printf("\nNOT B: ");
    printBinary(notB);
    printf("\nA LEFT SHIFT: ");
    printBinary(leftShiftA);
    printf("\nA RIGHT SHIFT: ");
    printBinary(rightShiftA);
    
    printf("\n");
}

// Function to demonstrate use of bitwise operations on an array
void bitwiseArrayDemo() {
    unsigned int arr[] = {3, 5, 12, 10, 6};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Array Bitwise Operations:\n");
    
    for (int i = 0; i < size; i++) {
        printf("Element %d: ", arr[i]);
        printBinary(arr[i]);
    }
    
    // Perform AND with each element and 5
    unsigned int andTarget = 5;
    printf("\nApplying AND with %d:\n", andTarget);
    for (int i = 0; i < size; i++) {
        unsigned int result = arr[i] & andTarget;
        printf("Element %d AND %d: ", arr[i], andTarget);
        printBinary(result);
    }
    
    // Swap bits of the first and second elements using XOR
    printf("\nSwapping bits of first two elements (3 and 5) using XOR:\n");
    printf("Before Swap: Element1: %d, Element2: %d\n", arr[0], arr[1]);
    
    arr[0] = arr[0] ^ arr[1];
    arr[1] = arr[0] ^ arr[1];
    arr[0] = arr[0] ^ arr[1];
    
    printf("After Swap: Element1: %d, Element2: %d\n\n", arr[0], arr[1]);
}

// Function to set, clear, and toggle bits
void manipulateBits(unsigned int num) {
    unsigned int setBitPosition = 2;  // Set the 2nd bit
    unsigned int clearBitPosition = 1; // Clear the 1st bit
    unsigned int toggleBitPosition = 3; // Toggle the 3rd bit

    printf("Original number: ");
    printBinary(num);

    // Set Bit
    num = num | (1 << setBitPosition);
    printf("After setting bit %d: ", setBitPosition);
    printBinary(num);
    
    // Clear Bit
    num = num & ~(1 << clearBitPosition);
    printf("After clearing bit %d: ", clearBitPosition);
    printBinary(num);
    
    // Toggle Bit
    num = num ^ (1 << toggleBitPosition);
    printf("After toggling bit %d: ", toggleBitPosition);
    printBinary(num);

    printf("\n");
}

// Main function
int main() {
    printf("Bitwise Operations Example Program\n");
    unsigned int a = 9; // 00001001
    unsigned int b = 14; // 00001110

    printf("Demo of Bitwise Operations:\n\n");
    bitwiseOperations(a, b);
    bitwiseArrayDemo();
    manipulateBits(a);

    return 0;
}