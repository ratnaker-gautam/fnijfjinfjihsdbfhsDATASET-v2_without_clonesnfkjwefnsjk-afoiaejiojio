//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    int num1 = 0b10101010;
    int num2 = 0b01010101;
    int result;

    result = num1 | num2;
    printf("OR operation result: %d\n", result);

    result = num1 & num2;
    printf("AND operation result: %d\n", result);

    result = num1 ^ num2;
    printf("XOR operation result: %d\n", result);

    result = num1 << 2;
    printf("Left shift operation result: %d\n", result);

    result = num1 >> 2;
    printf("Right shift operation result: %d\n", result);

    result = ~num1;
    printf("Bitwise NOT operation result: %d\n", result);

    int mask = 0b11111111;
    result = num1 & mask;
    printf("Bitwise AND with mask operation result: %d\n", result);

    mask = 0b00001111;
    result = num1 | mask;
    printf("Bitwise OR with mask operation result: %d\n", result);

    mask = 0b00001000;
    result = num1 ^ mask;
    printf("Bitwise XOR with mask operation result: %d\n", result);

    mask = 0b11110000;
    result = num1 & mask;
    printf("Bitwise AND with mask operation result: %d\n", result);

    mask = 0b00000100;
    result = num1 | mask;
    printf("Bitwise OR with mask operation result: %d\n", result);

    mask = 0b00000001;
    result = num1 ^ mask;
    printf("Bitwise XOR with mask operation result: %d\n", result);

    return 0;
}