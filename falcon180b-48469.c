//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    srand(time(NULL));
    int num1 = rand() % 10 + 1;
    int num2 = rand() % 10 + 1;
    int sum = 0;

    // Addition
    sum = num1 + num2;
    printf("Addition of %d and %d is %d\n", num1, num2, sum);

    // Subtraction
    sum = num1 - num2;
    printf("Subtraction of %d and %d is %d\n", num1, num2, sum);

    // Multiplication
    sum = num1 * num2;
    printf("Multiplication of %d and %d is %d\n", num1, num2, sum);

    // Division
    sum = num1 / num2;
    printf("Division of %d and %d is %d\n", num1, num2, sum);

    // Modulus
    sum = num1 % num2;
    printf("Modulus of %d and %d is %d\n", num1, num2, sum);

    // Bitwise AND
    sum = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, sum);

    // Bitwise OR
    sum = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, sum);

    // Bitwise XOR
    sum = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, sum);

    // Bitwise NOT
    sum = ~num1;
    printf("Bitwise NOT of %d is %d\n", num1, sum);

    // Left Shift
    sum = num1 << 2;
    printf("Left Shift of %d by 2 is %d\n", num1, sum);

    // Right Shift
    sum = num1 >> 2;
    printf("Right Shift of %d by 2 is %d\n", num1, sum);

    return 0;
}