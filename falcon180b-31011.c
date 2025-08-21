//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    int num1 = 0b11010001;
    int num2 = 0b00110110;
    int result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND operation: %d\n", result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR operation: %d\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR operation: %d\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT operation: %d\n", result);

    // Left shift operation
    result = num1 << 4;
    printf("Left shift operation: %d\n", result);

    // Right shift operation
    result = num1 >> 4;
    printf("Right shift operation: %d\n", result);

    // Bitwise AND with a mask
    result = num1 & 0b11111100;
    printf("Bitwise AND with a mask: %d\n", result);

    // Bitwise OR with a mask
    result = num1 | 0b00000011;
    printf("Bitwise OR with a mask: %d\n", result);

    // Bitwise XOR with a mask
    result = num1 ^ 0b00001111;
    printf("Bitwise XOR with a mask: %d\n", result);

    // Bitwise NOT with a mask
    result = ~num1 & 0b11111111;
    printf("Bitwise NOT with a mask: %d\n", result);

    // Bitwise AND with a rotated mask
    result = num1 & (0b11111100 << 4);
    printf("Bitwise AND with a rotated mask: %d\n", result);

    // Bitwise OR with a rotated mask
    result = num1 | (0b00001111 >> 4);
    printf("Bitwise OR with a rotated mask: %d\n", result);

    return 0;
}