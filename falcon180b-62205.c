//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define BIT_SIZE 8

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11110000;
    unsigned int result = 0;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND: %u\n", result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR: %u\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR: %u\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT: %u\n", result);

    // Left shift operation
    result = num1 << 2;
    printf("Left shift by 2: %u\n", result);

    // Right shift operation
    result = num2 >> 2;
    printf("Right shift by 2: %u\n", result);

    // Bitwise AND with a constant
    result = num1 & 0b10101010;
    printf("Bitwise AND with a constant: %u\n", result);

    // Bitwise OR with a constant
    result = num1 | 0b11110000;
    printf("Bitwise OR with a constant: %u\n", result);

    // Bitwise XOR with a constant
    result = num1 ^ 0b11110000;
    printf("Bitwise XOR with a constant: %u\n", result);

    // Bitwise NOT with a constant
    result = ~0b10101010;
    printf("Bitwise NOT with a constant: %u\n", result);

    // Bitwise AND with all 1s
    result = num1 & 0xFF;
    printf("Bitwise AND with all 1s: %u\n", result);

    // Bitwise OR with all 0s
    result = num1 | 0x00;
    printf("Bitwise OR with all 0s: %u\n", result);

    // Bitwise XOR with all 1s
    result = num1 ^ 0xFF;
    printf("Bitwise XOR with all 1s: %u\n", result);

    // Bitwise NOT with all 0s
    result = ~0x00;
    printf("Bitwise NOT with all 0s: %u\n", result);

    return 0;
}