//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

int main() {

    // Bitwise operators example
    int a = 60; // 0011 1100
    int b = 13; // 0000 1101

    // Bitwise AND operator (&)
    int result_and = a & b;
    printf("Bitwise AND of %d and %d is %d\n", a, b, result_and);

    // Bitwise OR operator (|)
    int result_or = a | b;
    printf("Bitwise OR of %d and %d is %d\n", a, b, result_or);

    // Bitwise XOR operator (^)
    int result_xor = a ^ b;
    printf("Bitwise XOR of %d and %d is %d\n", a, b, result_xor);

    // Bitwise NOT operator (~)
    int result_not = ~a;
    printf("Bitwise NOT of %d is %d\n", a, result_not);

    // Bitwise left shift operator (<<)
    int result_left_shift = a << 2;
    printf("Bitwise left shift of %d by 2 is %d\n", a, result_left_shift);

    // Bitwise right shift operator (>>)
    int result_right_shift = a >> 2;
    printf("Bitwise right shift of %d by 2 is %d\n", a, result_right_shift);

    // Bitwise AND assignment operator (&=)
    int c = 25; // 0001 1001
    c &= 3; // 0000 0011
    printf("Bitwise AND assignment of %d and 3 is %d\n", c, c);

    // Bitwise OR assignment operator (|=)
    c |= 12; // 0001 1100
    printf("Bitwise OR assignment of %d and 12 is %d\n", c, c);

    // Bitwise XOR assignment operator (^=)
    c ^= 7; // 0001 1010
    printf("Bitwise XOR assignment of %d and 7 is %d\n", c, c);

    // Bitwise NOT assignment operator (~=)
    c = ~c; // 1110 0111
    printf("Bitwise NOT assignment of %d is %d\n", c, c);

    // Bitwise left shift assignment operator (<<=)
    c <<= 2; // 1110 0111
    printf("Bitwise left shift assignment of %d by 2 is %d\n", c, c);

    // Bitwise right shift assignment operator (>>=)
    c >>= 2; // 0001 0111
    printf("Bitwise right shift assignment of %d by 2 is %d\n", c, c);

    return 0;
}