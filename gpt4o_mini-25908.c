//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: excited
#include <stdio.h>

void displayBinary(int num) {
    printf("Binary representation: ");
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

int main() {
    printf("Welcome to the Exciting Bitwise Operations Program!\n");
    
    int a = 29; // 0001 1101
    int b = 15; // 0000 1111
    printf("Initial values:\n");
    printf("a = %d, b = %d\n", a, b);
    printf("Let's display their binary representations:\n");
    printf("a = ");
    displayBinary(a);
    printf("b = ");
    displayBinary(b);

    // Bitwise AND
    printf("Performing Bitwise AND...\n");
    int andResult = a & b; // 0000 1101
    printf("a & b = %d\n", andResult);
    displayBinary(andResult);

    // Bitwise OR
    printf("Performing Bitwise OR...\n");
    int orResult = a | b; // 0001 1111
    printf("a | b = %d\n", orResult);
    displayBinary(orResult);

    // Bitwise XOR
    printf("Performing Bitwise XOR...\n");
    int xorResult = a ^ b; // 0001 0010
    printf("a ^ b = %d\n", xorResult);
    displayBinary(xorResult);

    // Bitwise NOT
    printf("Performing Bitwise NOT on a...\n");
    int notA = ~a; // 1110 0010
    printf("~a = %d\n", notA);
    displayBinary(notA);

    // Left Shift
    printf("Performing Left Shift on a...\n");
    int leftShiftA = a << 2; // 0111 0100
    printf("a << 2 = %d\n", leftShiftA);
    displayBinary(leftShiftA);

    // Right Shift
    printf("Performing Right Shift on a...\n");
    int rightShiftA = a >> 2; // 0000 0111
    printf("a >> 2 = %d\n", rightShiftA);
    displayBinary(rightShiftA);

    printf("Exploring more with functions!\n");

    // Function to demonstrate bit-wise operations on two numbers
    void performOperations(int x, int y) {
        printf("Operating on x = %d and y = %d\n", x, y);
        printf("AND: %d\n", x & y);
        printf("OR: %d\n", x | y);
        printf("XOR: %d\n", x ^ y);
        printf("NOT x: %d\n", ~x);
        printf("NOT y: %d\n", ~y);
        printf("x << 1: %d\n", x << 1);
        printf("y >> 1: %d\n", y >> 1);
    }

    // Test performOperations
    int x = 10; // 0000 1010
    int y = 5;  // 0000 0101
    performOperations(x, y);

    printf("That's all for our thrilling bitwise journey!\n");
    return 0;
}