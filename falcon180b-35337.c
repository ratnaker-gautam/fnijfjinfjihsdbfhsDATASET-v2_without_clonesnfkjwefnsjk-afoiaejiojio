//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define NUM_BITS 8

int main() {
    unsigned char num1 = 0xAA;
    unsigned char num2 = 0x55;
    unsigned char result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %X\n", result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %X\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %X\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %X\n", result);

    // Left shift operation
    result = num1 << 2;
    printf("Left shift by 2: %X\n", result);

    // Right shift operation
    result = num1 >> 2;
    printf("Right shift by 2: %X\n", result);

    // Bitwise AND operation with a mask
    unsigned char mask = 0x0F;
    result = num1 & mask;
    printf("Bitwise AND with mask: %X\n", result);

    // Bitwise OR operation with a mask
    result = num1 | mask;
    printf("Bitwise OR with mask: %X\n", result);

    // Bitwise XOR operation with a mask
    result = num1 ^ mask;
    printf("Bitwise XOR with mask: %X\n", result);

    // Bitwise NOT operation with a mask
    result = ~num1 & mask;
    printf("Bitwise NOT with mask: %X\n", result);

    // Bitwise AND operation with a mask
    result = (num1 & mask) | (num2 & ~mask);
    printf("Bitwise AND with mask and OR with another number: %X\n", result);

    return 0;
}