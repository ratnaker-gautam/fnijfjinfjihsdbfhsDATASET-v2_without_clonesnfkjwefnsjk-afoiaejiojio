//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
    // Declare variables
    uint32_t num1 = 0b10101010;
    uint32_t num2 = 0b01100100;
    uint32_t result;

    // Perform bitwise operations
    result = num1 | num2;
    printf("OR operation result: %08X\n", result);

    result = num1 & num2;
    printf("AND operation result: %08X\n", result);

    result = num1 ^ num2;
    printf("XOR operation result: %08X\n", result);

    result = num1 << 2;
    printf("Left shift by 2 operation result: %08X\n", result);

    result = num1 >> 2;
    printf("Right shift by 2 operation result: %08X\n", result);

    result = ~num1;
    printf("Bitwise NOT operation result: %08X\n", result);

    // Perform bitwise operations on multiple variables
    uint32_t num3 = 0b11001000;
    uint32_t num4 = 0b00110011;
    uint32_t num5 = 0b10110110;

    result = num1 | num2 | num3 | num4 | num5;
    printf("OR operation on multiple variables result: %08X\n", result);

    result = num1 & num2 & num3 & num4 & num5;
    printf("AND operation on multiple variables result: %08X\n", result);

    result = num1 ^ num2 ^ num3 ^ num4 ^ num5;
    printf("XOR operation on multiple variables result: %08X\n", result);

    result = num1 | num2 | num3 | num4 | num5 | 0b10101010;
    printf("OR operation with constant value result: %08X\n", result);

    result = num1 & num2 & num3 & num4 & num5 & 0b10101010;
    printf("AND operation with constant value result: %08X\n", result);

    result = num1 ^ num2 ^ num3 ^ num4 ^ num5 ^ 0b10101010;
    printf("XOR operation with constant value result: %08X\n", result);

    return 0;
}