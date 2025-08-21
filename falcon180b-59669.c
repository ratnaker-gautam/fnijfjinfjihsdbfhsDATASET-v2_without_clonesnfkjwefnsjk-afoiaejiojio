//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: mind-bending
#include <stdio.h>

#define BIT_COUNT 32

int main() {
    unsigned int num1 = 0xABCDEF12;
    unsigned int num2 = 0x34567890;
    unsigned int result;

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
    result = num1 << 5;
    printf("Left shift by 5: %X\n", result);

    // Right shift operation
    result = num1 >> 5;
    printf("Right shift by 5: %X\n", result);

    // Bitwise rotation operation
    result = (num1 << 5) | (num1 >> (BIT_COUNT - 5));
    printf("Bitwise rotation: %X\n", result);

    // Bitwise manipulation using bitwise operators
    unsigned char byte = 0xAF;
    unsigned char mask = 0x0F;
    unsigned char value = 0x07;

    // Bitwise AND operation
    printf("Byte: %X, Mask: %X, Value: %X\n", byte, mask, value);
    printf("Bitwise AND: %X\n", byte & mask);

    // Bitwise OR operation
    printf("Bitwise OR: %X\n", byte | value);

    // Bitwise XOR operation
    printf("Bitwise XOR: %X\n", byte ^ value);

    // Bitwise NOT operation
    printf("Bitwise NOT: %X\n", ~byte);

    return 0;
}