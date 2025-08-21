//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to convert a decimal number to binary string representation
void decimalToBinary(int num, char *binary) {
    for (int i = 0; i < 32; i++) {
        binary[31 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binary[32] = '\0'; // Null-terminate the string
}

// Function to perform bitwise AND operation
int bitwiseAND(int a, int b) {
    return a & b;
}

// Function to perform bitwise OR operation
int bitwiseOR(int a, int b) {
    return a | b;
}

// Function to perform bitwise XOR operation
int bitwiseXOR(int a, int b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
int bitwiseNOT(int a) {
    return ~a;
}

// Function to perform left shift operation
int leftShift(int a, int positions) {
    return a << positions;
}

// Function to perform right shift operation
int rightShift(int a, int positions) {
    return a >> positions;
}

// Function to display the results in a visionary format
void displayResults(int a, int b) {
    char binaryA[33], binaryB[33];
    
    decimalToBinary(a, binaryA);
    decimalToBinary(b, binaryB);
    
    printf("Input A  : %d (Binary: %s)\n", a, binaryA);
    printf("Input B  : %d (Binary: %s)\n", b, binaryB);
    
    int andResult = bitwiseAND(a, b);
    int orResult = bitwiseOR(a, b);
    int xorResult = bitwiseXOR(a, b);
    int notAResult = bitwiseNOT(a);
    int notBResult = bitwiseNOT(b);
    
    printf("\nBitwise Operations:\n");
    printf("AND      : %d (Binary: ", andResult);
    decimalToBinary(andResult, binaryA);
    printf("%s)\n", binaryA);
    
    printf("OR       : %d (Binary: ", orResult);
    decimalToBinary(orResult, binaryA);
    printf("%s)\n", binaryA);
    
    printf("XOR      : %d (Binary: ", xorResult);
    decimalToBinary(xorResult, binaryA);
    printf("%s)\n", binaryA);
    
    printf("NOT A    : %d (Binary: ", notAResult);
    decimalToBinary(notAResult, binaryA);
    printf("%s)\n", binaryA);

    printf("NOT B    : %d (Binary: ", notBResult);
    decimalToBinary(notBResult, binaryA);
    printf("%s)\n", binaryA);
}

// Function to handle the left/right shift operations
void shiftOperations(int a) {
    printf("\nLeft and Right Shift Operations for: %d (Binary: ", a);
    char binary[33];
    decimalToBinary(a, binary);
    printf("%s)\n", binary);
    
    for (int i = 1; i <= 3; i++) {
        printf("Left Shift by %d: %d (Binary: ", i, leftShift(a, i));
        decimalToBinary(leftShift(a, i), binary);
        printf("%s)\n", binary);
        
        printf("Right Shift by %d: %d (Binary: ", i, rightShift(a, i));
        decimalToBinary(rightShift(a, i), binary);
        printf("%s)\n", binary);
    }
}

// Main function to execute the bitwise operations
int main() {
    int a, b;
    char input[MAX_LENGTH];

    // Collecting user input
    printf("Enter the first integer (A): ");
    fgets(input, MAX_LENGTH, stdin);
    a = atoi(input);

    printf("Enter the second integer (B): ");
    fgets(input, MAX_LENGTH, stdin);
    b = atoi(input);

    // Displaying results
    displayResults(a, b);
    
    // Performing shift operations
    shiftOperations(a);
    shiftOperations(b);

    printf("\nThank you for exploring bitwise operations with us!\n");
    
    return 0;
}