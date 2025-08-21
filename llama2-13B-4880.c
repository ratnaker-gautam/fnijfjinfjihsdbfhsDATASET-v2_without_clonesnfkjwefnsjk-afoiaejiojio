//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: detailed
#include <stdio.h>

int main() {
    int num1, num2, result;
    unsigned int mask1, mask2, shift;

    // Bitwise AND operation
    num1 = 0b10101010;
    num2 = 0b10010010;
    result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);

    // Bitwise OR operation
    num1 = 0b10101010;
    num2 = 0b10010010;
    result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);

    // Bitwise XOR operation
    num1 = 0b10101010;
    num2 = 0b10010010;
    result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);

    // Bitshift left
    num1 = 0b10101010;
    shift = 2;
    result = num1 << shift;
    printf("Bitshift left of %d by %d is %d\n", num1, shift, result);

    // Bitshift right
    num1 = 0b10101010;
    shift = 2;
    result = num1 >> shift;
    printf("Bitshift right of %d by %d is %d\n", num1, shift, result);

    // Bitwise NOT operation
    num1 = 0b10101010;
    result = ~num1;
    printf("Bitwise NOT of %d is %d\n", num1, result);

    // Bitwise AND with mask
    num1 = 0b10101010;
    mask1 = 0b11000000;
    result = num1 & mask1;
    printf("Bitwise AND of %d with mask %d is %d\n", num1, mask1, result);

    // Bitwise OR with mask
    num1 = 0b10101010;
    mask1 = 0b11000000;
    result = num1 | mask1;
    printf("Bitwise OR of %d with mask %d is %d\n", num1, mask1, result);

    // Bitwise XOR with mask
    num1 = 0b10101010;
    mask1 = 0b11000000;
    result = num1 ^ mask1;
    printf("Bitwise XOR of %d with mask %d is %d\n", num1, mask1, result);

    return 0;
}