//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: immersive
#include <stdio.h>

int main() {

    // Declare variables
    unsigned int num1 = 0b10101010;
    unsigned int num2 = 0b11010000;
    unsigned int result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND operation:\n");
    printf("num1: %b\n", num1);
    printf("num2: %b\n", num2);
    printf("result: %b\n", result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("\nBitwise OR operation:\n");
    printf("num1: %b\n", num1);
    printf("num2: %b\n", num2);
    printf("result: %b\n", result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("\nBitwise XOR operation:\n");
    printf("num1: %b\n", num1);
    printf("num2: %b\n", num2);
    printf("result: %b\n", result);

    // Bitwise NOT operation
    result = ~num1;
    printf("\nBitwise NOT operation:\n");
    printf("num1: %b\n", num1);
    printf("result: %b\n", result);

    // Bitwise left shift operation
    result = num1 << 2;
    printf("\nBitwise left shift operation:\n");
    printf("num1: %b\n", num1);
    printf("result: %b\n", result);

    // Bitwise right shift operation
    result = num1 >> 2;
    printf("\nBitwise right shift operation:\n");
    printf("num1: %b\n", num1);
    printf("result: %b\n", result);

    return 0;
}