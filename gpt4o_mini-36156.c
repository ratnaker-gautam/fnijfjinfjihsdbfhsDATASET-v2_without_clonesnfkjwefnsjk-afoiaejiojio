//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: introspective
#include <stdio.h>
#include <stdint.h>

// Function prototypes
void displayBinary(uint32_t num);
uint32_t leftShift(uint32_t num, int pos);
uint32_t rightShift(uint32_t num, int pos);
uint32_t bitwiseAnd(uint32_t a, uint32_t b);
uint32_t bitwiseOr(uint32_t a, uint32_t b);
uint32_t bitwiseXor(uint32_t a, uint32_t b);
uint32_t bitwiseNot(uint32_t num);
uint32_t toggleBit(uint32_t num, int pos);

int main() {
    uint32_t num1 = 29; // 0001 1101 in binary
    uint32_t num2 = 15; // 0000 1111 in binary

    printf("Bitwise Operations Demonstration\n\n");

    printf("Number 1 in binary: ");
    displayBinary(num1);
    
    printf("Number 2 in binary: ");
    displayBinary(num2);

    // Perform and display bitwise AND
    uint32_t andResult = bitwiseAnd(num1, num2);
    printf("\nBitwise AND (num1 & num2): ");
    displayBinary(andResult);

    // Perform and display bitwise OR
    uint32_t orResult = bitwiseOr(num1, num2);
    printf("\nBitwise OR (num1 | num2): ");
    displayBinary(orResult);

    // Perform and display bitwise XOR
    uint32_t xorResult = bitwiseXor(num1, num2);
    printf("\nBitwise XOR (num1 ^ num2): ");
    displayBinary(xorResult);

    // Perform and display bitwise NOT
    uint32_t notResult = bitwiseNot(num1);
    printf("\nBitwise NOT (~num1): ");
    displayBinary(notResult);

    // Perform and display left shift
    int leftShiftPos = 2;
    uint32_t leftShiftResult = leftShift(num1, leftShiftPos);
    printf("\nLeft Shift (num1 << %d): ", leftShiftPos);
    displayBinary(leftShiftResult);

    // Perform and display right shift
    int rightShiftPos = 2;
    uint32_t rightShiftResult = rightShift(num1, rightShiftPos);
    printf("\nRight Shift (num1 >> %d): ", rightShiftPos);
    displayBinary(rightShiftResult);

    // Toggle a specific bit
    int togglePos = 1; // Toggle second bit
    uint32_t toggledResult = toggleBit(num1, togglePos);
    printf("\nToggle Bit (toggle bit %d in num1): ", togglePos);
    displayBinary(toggledResult);

    return 0;
}

// Function to display binary representation of a number
void displayBinary(uint32_t num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

// Function for bitwise AND
uint32_t bitwiseAnd(uint32_t a, uint32_t b) {
    return a & b;
}

// Function for bitwise OR
uint32_t bitwiseOr(uint32_t a, uint32_t b) {
    return a | b;
}

// Function for bitwise XOR
uint32_t bitwiseXor(uint32_t a, uint32_t b) {
    return a ^ b;
}

// Function for bitwise NOT
uint32_t bitwiseNot(uint32_t num) {
    return ~num;
}

// Function for left shift
uint32_t leftShift(uint32_t num, int pos) {
    return num << pos;
}

// Function for right shift
uint32_t rightShift(uint32_t num, int pos) {
    return num >> pos;
}

// Function to toggle a specific bit in a number
uint32_t toggleBit(uint32_t num, int pos) {
    return num ^ (1 << pos);
}