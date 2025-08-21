//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

/*
 * This program demonstrates the use of bitwise operators in C.
 *
 * Bitwise operators are used to perform operations on individual bits of data.
 * They can be used to set, clear, or toggle bits, as well as to perform
 * logical operations such as AND, OR, and XOR.
 *
 * This program provides a number of examples of how bitwise operators can be used.
 */

int main() {
    // Set the first bit of a number.
    int number = 0;
    number |= (1 << 0);
    printf("The first bit of %d is set to 1.\n", number);

    // Clear the second bit of a number.
    number &= ~(1 << 1);
    printf("The second bit of %d is cleared to 0.\n", number);

    // Toggle the third bit of a number.
    number ^= (1 << 2);
    printf("The third bit of %d is toggled to 1.\n", number);

    // Perform a logical AND operation on two numbers.
    int number1 = 0b1010;
    int number2 = 0b1100;
    int result = number1 & number2;
    printf("The result of the logical AND operation is %d.\n", result);

    // Perform a logical OR operation on two numbers.
    result = number1 | number2;
    printf("The result of the logical OR operation is %d.\n", result);

    // Perform a logical XOR operation on two numbers.
    result = number1 ^ number2;
    printf("The result of the logical XOR operation is %d.\n", result);

    // Shift a number left by one bit.
    number = 0b1010;
    number <<= 1;
    printf("The result of shifting %d left by one bit is %d.\n", number);

    // Shift a number right by one bit.
    number >>= 1;
    printf("The result of shifting %d right by one bit is %d.\n", number);

    return 0;
}