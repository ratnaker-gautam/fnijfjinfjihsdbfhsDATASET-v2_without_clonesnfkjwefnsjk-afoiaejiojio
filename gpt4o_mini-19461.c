//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: Ken Thompson
#include <stdio.h>

void printBinary(int n) {
    for (int i = 31; i >= 0; i--) {
        int bit = (n >> i) & 1;
        printf("%d", bit);
    }
    printf("\n");
}

int bitwiseAND(int a, int b) {
    return a & b;
}

int bitwiseOR(int a, int b) {
    return a | b;
}

int bitwiseXOR(int a, int b) {
    return a ^ b;
}

int bitwiseNOT(int a) {
    return ~a;
}

int leftShift(int a, int positions) {
    return a << positions;
}

int rightShift(int a, int positions) {
    return a >> positions;
}

void demonstrateBitwiseOperations(int a, int b) {
    printf("Demonstrating bitwise operations on a = %d and b = %d\n", a, b);
    printf("Binary representation of a: ");
    printBinary(a);
    printf("Binary representation of b: ");
    printBinary(b);
    
    printf("a AND b: %d\n", bitwiseAND(a, b));
    printf("Binary: ");
    printBinary(bitwiseAND(a, b));

    printf("a OR b: %d\n", bitwiseOR(a, b));
    printf("Binary: ");
    printBinary(bitwiseOR(a, b));

    printf("a XOR b: %d\n", bitwiseXOR(a, b));
    printf("Binary: ");
    printBinary(bitwiseXOR(a, b));

    printf("NOT a: %d\n", bitwiseNOT(a));
    printf("Binary: ");
    printBinary(bitwiseNOT(a));

    printf("NOT b: %d\n", bitwiseNOT(b));
    printf("Binary: ");
    printBinary(bitwiseNOT(b));

    int leftShiftAmount = 2;
    int rightShiftAmount = 2;
    printf("a << %d: %d\n", leftShiftAmount, leftShift(a, leftShiftAmount));
    printf("Binary: ");
    printBinary(leftShift(a, leftShiftAmount));

    printf("a >> %d: %d\n", rightShiftAmount, rightShift(a, rightShiftAmount));
    printf("Binary: ");
    printBinary(rightShift(a, rightShiftAmount));
}

int main() {
    int a = 12;  // 00000000000000000000000000001100
    int b = 10;  // 00000000000000000000000000001010

    demonstrateBitwiseOperations(a, b);

    printf("\nExploring some more specific examples:\n");
    int c = 5; // 00000000000000000000000000000101
    int d = 3; // 00000000000000000000000000000011

    printf("For c = %d and d = %d\n", c, d);
    printf("c AND d: %d\n", bitwiseAND(c, d));
    printf("Binary: ");
    printBinary(bitwiseAND(c, d));

    printf("c OR d: %d\n", bitwiseOR(c, d));
    printf("Binary: ");
    printBinary(bitwiseOR(c, d));

    printf("c XOR d: %d\n", bitwiseXOR(c, d));
    printf("Binary: ");
    printBinary(bitwiseXOR(c, d));

    printf("NOT c: %d\n", bitwiseNOT(c));
    printf("Binary: ");
    printBinary(bitwiseNOT(c));

    printf("NOT d: %d\n", bitwiseNOT(d));
    printf("Binary: ");
    printBinary(bitwiseNOT(d));

    printf("Performing shifts on c:\n");
    printf("c << 1: %d\n", leftShift(c, 1));
    printf("Binary: ");
    printBinary(leftShift(c, 1));

    printf("c >> 1: %d\n", rightShift(c, 1));
    printf("Binary: ");
    printBinary(rightShift(c, 1));

    return 0;
}