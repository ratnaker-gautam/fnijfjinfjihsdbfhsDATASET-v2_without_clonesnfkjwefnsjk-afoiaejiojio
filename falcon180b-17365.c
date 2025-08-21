//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    // Bitwise operations example program
    int num1 = 0b10101010; // 170 in decimal
    int num2 = 0b00010101; // 21 in decimal
    int result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %d (0b%b)\n", result, result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %d (0b%b)\n", result, result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %d (0b%b)\n", result, result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %d (0b%b)\n", result, result);

    // Bitwise left shift operation
    result = num1 << 2; // shift left by 2 bits
    printf("Bitwise left shift: %d (0b%b)\n", result, result);

    // Bitwise right shift operation
    result = num1 >> 2; // shift right by 2 bits
    printf("Bitwise right shift: %d (0b%b)\n", result, result);

    // Bitwise right shift with sign extension
    result = num1 >> 4; // shift right by 4 bits
    printf("Bitwise right shift with sign extension: %d (0b%b)\n", result, result);

    // Bitwise complement operation
    result = ~num2;
    printf("Bitwise complement: %d (0b%b)\n", result, result);

    // Bitwise AND with a constant value
    result = num1 & 0b10101010;
    printf("Bitwise AND with constant value: %d (0b%b)\n", result, result);

    // Bitwise OR with a constant value
    result = num1 | 0b10101010;
    printf("Bitwise OR with constant value: %d (0b%b)\n", result, result);

    // Bitwise XOR with a constant value
    result = num1 ^ 0b10101010;
    printf("Bitwise XOR with constant value: %d (0b%b)\n", result, result);

    return 0;
}