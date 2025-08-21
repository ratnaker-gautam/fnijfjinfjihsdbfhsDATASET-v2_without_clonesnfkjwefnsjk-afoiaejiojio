//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NUM_BITS 32

int main() {
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b01010101;
    unsigned int num3 = 0b11111111;

    // Bitwise AND
    unsigned int result1 = num1 & num2;
    printf("Bitwise AND: %u\n", result1);

    // Bitwise OR
    unsigned int result2 = num1 | num2;
    printf("Bitwise OR: %u\n", result2);

    // Bitwise XOR
    unsigned int result3 = num1 ^ num2;
    printf("Bitwise XOR: %u\n", result3);

    // Bitwise NOT
    unsigned int result4 = ~num1;
    printf("Bitwise NOT: %u\n", result4);

    // Left shift
    unsigned int result5 = num1 << 4;
    printf("Left shift by 4: %u\n", result5);

    // Right shift
    unsigned int result6 = num3 >> 2;
    printf("Right shift by 2: %u\n", result6);

    // Bitwise AND with a fixed number
    unsigned int mask = 0b00001111;
    unsigned int result7 = num1 & mask;
    printf("Bitwise AND with a fixed number: %u\n", result7);

    // Bitwise OR with a fixed number
    unsigned int result8 = num1 | mask;
    printf("Bitwise OR with a fixed number: %u\n", result8);

    // Bitwise XOR with a fixed number
    unsigned int result9 = num1 ^ mask;
    printf("Bitwise XOR with a fixed number: %u\n", result9);

    // Bitwise NOT with a fixed number
    unsigned int result10 = ~mask;
    printf("Bitwise NOT with a fixed number: %u\n", result10);

    return 0;
}