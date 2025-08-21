//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include <stdio.h>
#include <stdint.h>

int main() {
    uint32_t num1 = 0x1A2B3C4;
    uint32_t num2 = 0x5A6B7C8;
    uint32_t result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %08X\n", result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %08X\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %08X\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %08X\n", result);

    // Bitwise left shift operation
    result = num1 << 4;
    printf("Bitwise left shift: %08X\n", result);

    // Bitwise right shift operation
    result = num1 >> 4;
    printf("Bitwise right shift: %08X\n", result);

    // Bitwise right shift with zero fill operation
    result = num1 >> 4;
    printf("Bitwise right shift with zero fill: %08X\n", result);

    // Bitwise complement operation
    result = ~num1;
    printf("Bitwise complement: %08X\n", result);

    // Bitwise AND with constant operation
    result = num1 & 0x0F;
    printf("Bitwise AND with constant: %08X\n", result);

    // Bitwise OR with constant operation
    result = num1 | 0x0F;
    printf("Bitwise OR with constant: %08X\n", result);

    // Bitwise XOR with constant operation
    result = num1 ^ 0x0F;
    printf("Bitwise XOR with constant: %08X\n", result);

    return 0;
}