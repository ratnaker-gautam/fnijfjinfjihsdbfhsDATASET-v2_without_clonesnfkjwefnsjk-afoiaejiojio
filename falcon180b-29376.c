//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>

/* This program demonstrates various bitwise operations in C */

int main() {
    int num1 = 10, num2 = 5;
    int result;

    /* Bitwise AND operation */
    result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);

    /* Bitwise OR operation */
    result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);

    /* Bitwise XOR operation */
    result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);

    /* Bitwise NOT operation */
    result = ~num1;
    printf("Bitwise NOT of %d is %d\n", num1, result);

    /* Left shift operation */
    result = num1 << 2;
    printf("Left shift of %d by 2 is %d\n", num1, result);

    /* Right shift operation */
    result = num1 >> 2;
    printf("Right shift of %d by 2 is %d\n", num1, result);

    /* Bitwise AND with complement operation */
    result = num1 & (~num2);
    printf("Bitwise AND of %d and complement of %d is %d\n", num1, num2, result);

    /* Bitwise OR with complement operation */
    result = num1 | (~num2);
    printf("Bitwise OR of %d and complement of %d is %d\n", num1, num2, result);

    /* Bitwise XOR with complement operation */
    result = num1 ^ (~num2);
    printf("Bitwise XOR of %d and complement of %d is %d\n", num1, num2, result);

    /* Bitwise NOT with complement operation */
    result = ~num1 & num2;
    printf("Bitwise NOT of %d and complement of %d is %d\n", num1, num2, result);

    /* Bitwise NOT with complement operation */
    result = ~num1 & (~num2);
    printf("Bitwise NOT of %d and complement of %d is %d\n", num1, num2, result);

    /* Bitwise NOT with complement operation */
    result = ~num1 | (~num2);
    printf("Bitwise NOT of %d and complement of %d is %d\n", num1, num2, result);

    /* Bitwise NOT with complement operation */
    result = ~num1 ^ (~num2);
    printf("Bitwise NOT of %d and complement of %d is %d\n", num1, num2, result);

    return 0;
}