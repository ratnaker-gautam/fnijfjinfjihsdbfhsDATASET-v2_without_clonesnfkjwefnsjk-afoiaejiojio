//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: shocked
#include <stdio.h>

void printBinary(unsigned int num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
        if (i % 4 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}

unsigned int bitwiseAnd(unsigned int a, unsigned int b) {
    printf("Performing AND between:\n");
    printf("A: ");
    printBinary(a);
    printf("B: ");
    printBinary(b);
    
    unsigned int result = a & b;
    printf("Result of A & B:\n");
    printBinary(result);
    return result;
}

unsigned int bitwiseOr(unsigned int a, unsigned int b) {
    printf("Performing OR between:\n");
    printf("A: ");
    printBinary(a);
    printf("B: ");
    printBinary(b);
    
    unsigned int result = a | b;
    printf("Result of A | B:\n");
    printBinary(result);
    return result;
}

unsigned int bitwiseXor(unsigned int a, unsigned int b) {
    printf("Performing XOR between:\n");
    printf("A: ");
    printBinary(a);
    printf("B: ");
    printBinary(b);
    
    unsigned int result = a ^ b;
    printf("Result of A ^ B:\n");
    printBinary(result);
    return result;
}

unsigned int bitwiseNot(unsigned int a) {
    printf("Performing NOT on:\n");
    printf("A: ");
    printBinary(a);
    
    unsigned int result = ~a;
    printf("Result of ~A:\n");
    printBinary(result);
    return result;
}

unsigned int leftShift(unsigned int a, int positions) {
    printf("Performing left shift on A by %d positions:\n", positions);
    printf("A: ");
    printBinary(a);
    
    unsigned int result = a << positions;
    printf("Result of A << %d:\n", positions);
    printBinary(result);
    return result;
}

unsigned int rightShift(unsigned int a, int positions) {
    printf("Performing right shift on A by %d positions:\n", positions);
    printf("A: ");
    printBinary(a);
    
    unsigned int result = a >> positions;
    printf("Result of A >> %d:\n", positions);
    printBinary(result);
    return result;
}

int main() {
    unsigned int a = 0b1100; // 12 in decimal
    unsigned int b = 0b1010; // 10 in decimal

    printf("Initial values:\n");
    printf("A = ");
    printBinary(a);
    printf("B = ");
    printBinary(b);
    
    unsigned int andResult = bitwiseAnd(a, b);
    unsigned int orResult = bitwiseOr(a, b);
    unsigned int xorResult = bitwiseXor(a, b);
    unsigned int notA = bitwiseNot(a);
    unsigned int leftShiftResult = leftShift(a, 2);
    unsigned int rightShiftResult = rightShift(a, 2);
    
    printf("Final Results:\n");
    printf("AND Result = ");
    printBinary(andResult);
    printf("OR Result = ");
    printBinary(orResult);
    printf("XOR Result = ");
    printBinary(xorResult);
    printf("NOT A Result = ");
    printBinary(notA);
    printf("Left Shift Result = ");
    printBinary(leftShiftResult);
    printf("Right Shift Result = ");
    printBinary(rightShiftResult);
    
    return 0;
}