//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: active
#include <stdio.h>
#include <stdint.h>

// Function to display the binary representation of a number
void displayBinary(uint32_t num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

// Function to perform bitwise AND operation
void bitwiseAnd(uint32_t a, uint32_t b) {
    uint32_t result = a & b;
    printf("Bitwise AND of ");
    displayBinary(a);
    printf(" and ");
    displayBinary(b);
    printf("is: ");
    displayBinary(result);
}

// Function to perform bitwise OR operation
void bitwiseOr(uint32_t a, uint32_t b) {
    uint32_t result = a | b;
    printf("Bitwise OR of ");
    displayBinary(a);
    printf(" and ");
    displayBinary(b);
    printf("is: ");
    displayBinary(result);
}

// Function to perform bitwise XOR operation
void bitwiseXor(uint32_t a, uint32_t b) {
    uint32_t result = a ^ b;
    printf("Bitwise XOR of ");
    displayBinary(a);
    printf(" and ");
    displayBinary(b);
    printf("is: ");
    displayBinary(result);
}

// Function to perform bitwise NOT operation
void bitwiseNot(uint32_t a) {
    uint32_t result = ~a;
    printf("Bitwise NOT of ");
    displayBinary(a);
    printf("is: ");
    displayBinary(result);
}

// Function to perform left shift operation
void leftShift(uint32_t a, int shift) {
    uint32_t result = a << shift;
    printf("Left shift of ");
    displayBinary(a);
    printf(" by %d positions is: ", shift);
    displayBinary(result);
}

// Function to perform right shift operation
void rightShift(uint32_t a, int shift) {
    uint32_t result = a >> shift;
    printf("Right shift of ");
    displayBinary(a);
    printf(" by %d positions is: ", shift);
    displayBinary(result);
}

// Main function to execute the bitwise operations
int main() {
    uint32_t num1 = 29; // 00000000000000000000000000011101
    uint32_t num2 = 15; // 00000000000000000000000000001111
    
    printf("Original Numbers:\n");
    printf("Num1: ");
    displayBinary(num1);
    printf("Num2: ");
    displayBinary(num2);
    
    printf("\nPerforming Bitwise Operations:\n\n");
    
    bitwiseAnd(num1, num2);
    printf("\n");
    
    bitwiseOr(num1, num2);
    printf("\n");
    
    bitwiseXor(num1, num2);
    printf("\n");
    
    bitwiseNot(num1);
    printf("\n");
    
    bitwiseNot(num2);
    printf("\n");
    
    int shiftAmount = 2;
    leftShift(num1, shiftAmount);
    printf("\n");
    
    rightShift(num1, shiftAmount);
    printf("\n");
    
    return 0;
}