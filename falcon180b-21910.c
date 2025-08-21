//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

int main() {
    int num1 = 0b101010; // binary number
    int num2 = 0b110011; // binary number
    int result;

    // Bitwise AND operation
    result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);

    // Bitwise OR operation
    result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);

    // Bitwise XOR operation
    result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);

    // Bitwise NOT operation
    result = ~num1;
    printf("Bitwise NOT of %d is %d\n", num1, result);

    // Bitwise left shift operation
    result = num1 << 2;
    printf("Bitwise left shift of %d by 2 is %d\n", num1, result);

    // Bitwise right shift operation
    result = num1 >> 2;
    printf("Bitwise right shift of %d by 2 is %d\n", num1, result);

    // Bitwise OR with zero operation
    result = num1 | 0;
    printf("Bitwise OR of %d and 0 is %d\n", num1, result);

    // Bitwise AND with zero operation
    result = num1 & 0;
    printf("Bitwise AND of %d and 0 is %d\n", num1, result);

    // Bitwise XOR with zero operation
    result = num1 ^ 0;
    printf("Bitwise XOR of %d and 0 is %d\n", num1, result);

    // Bitwise NOT with zero operation
    result = ~0;
    printf("Bitwise NOT of 0 is %d\n", result);

    return 0;
}