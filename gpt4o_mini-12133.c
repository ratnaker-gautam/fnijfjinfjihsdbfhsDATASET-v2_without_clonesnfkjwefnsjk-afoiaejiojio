//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: mathematical
#include <stdio.h>

#define MAX_SIZE 32  // Define the maximum size for bit representation

// Function prototypes
void printBinary(int number);
int bitwiseAnd(int a, int b);
int bitwiseOr(int a, int b);
int bitwiseXor(int a, int b);
int bitwiseNot(int a);
int leftShift(int a, int positions);
int rightShift(int a, int positions);

// Function to print the binary representation of a number
void printBinary(int number) {
    for(int i = MAX_SIZE - 1; i >= 0; i--) {
        printf("%d", (number >> i) & 1);
    }
    printf("\n");
}

// Function to perform bitwise AND
int bitwiseAnd(int a, int b) {
    return a & b;
}

// Function to perform bitwise OR
int bitwiseOr(int a, int b) {
    return a | b;
}

// Function to perform bitwise XOR
int bitwiseXor(int a, int b) {
    return a ^ b;
}

// Function to perform bitwise NOT
int bitwiseNot(int a) {
    return ~a;
}

// Function to perform left shift
int leftShift(int a, int positions) {
    return a << positions;
}

// Function to perform right shift
int rightShift(int a, int positions) {
    return a >> positions;
}

// Main function
int main() {
    int a = 29; // 00000000000000000000000000011101 in binary
    int b = 15; // 00000000000000000000000000001111 in binary

    printf("Initial Values:\n");
    printf("A = %d in binary: ", a);
    printBinary(a);
    printf("B = %d in binary: ", b);
    printBinary(b);

    printf("\nBitwise Operations Results:\n");

    int andResult = bitwiseAnd(a, b);
    printf("A & B = %d in binary: ", andResult);
    printBinary(andResult);

    int orResult = bitwiseOr(a, b);
    printf("A | B = %d in binary: ", orResult);
    printBinary(orResult);
    
    int xorResult = bitwiseXor(a, b);
    printf("A ^ B = %d in binary: ", xorResult);
    printBinary(xorResult);

    int notAResult = bitwiseNot(a);
    printf("~A = %d in binary: ", notAResult);
    printBinary(notAResult);
    
    int notBResult = bitwiseNot(b);
    printf("~B = %d in binary: ", notBResult);
    printBinary(notBResult);

    int leftShiftA = leftShift(a, 1);
    printf("A << 1 = %d in binary: ", leftShiftA);
    printBinary(leftShiftA);

    int rightShiftA = rightShift(a, 1);
    printf("A >> 1 = %d in binary: ", rightShiftA);
    printBinary(rightShiftA);

    printf("\nSummary of Operations on A and B:\n");
    printf("A: ");
    printBinary(a);
    printf("B: ");
    printBinary(b);
    printf("A & B: ");
    printBinary(andResult);
    printf("A | B: ");
    printBinary(orResult);
    printf("A ^ B: ");
    printBinary(xorResult);
    printf("~A: ");
    printBinary(notAResult);
    printf("~B: ");
    printBinary(notBResult);
    printf("A << 1: ");
    printBinary(leftShiftA);
    printf("A >> 1: ");
    printBinary(rightShiftA);

    printf("\nConclusion:\n");
    printf("Bitwise operations provide efficient ways to manipulate data at the bit level. They have wide applications in programming, especially in low-level tasks.\n");

    return 0;
}