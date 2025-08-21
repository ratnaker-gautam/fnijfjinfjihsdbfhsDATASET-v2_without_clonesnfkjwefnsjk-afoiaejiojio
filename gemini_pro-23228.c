//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Bitwise operations example program
int main() {
    // Define some variables
    int a = 5;
    int b = 3;

    // Bitwise AND (&)
    printf("Bitwise AND (a & b): %d\n", a & b); // Output: 1

    // Bitwise OR (|)
    printf("Bitwise OR (a | b): %d\n", a | b); // Output: 7

    // Bitwise XOR (^)
    printf("Bitwise XOR (a ^ b): %d\n", a ^ b); // Output: 6

    // Bitwise NOT (~)
    printf("Bitwise NOT (~a): %d\n", ~a); // Output: -6

    // Bitwise left shift (<<)
    printf("Bitwise left shift (a << 2): %d\n", a << 2); // Output: 20

    // Bitwise right shift (>>)
    printf("Bitwise right shift (a >> 2): %d\n", a >> 2); // Output: 1

    // Bitwise addition (+)
    printf("Bitwise addition (a + b): %d\n", a + b); // Output: 8

    // Bitwise subtraction (-)
    printf("Bitwise subtraction (a - b): %d\n", a - b); // Output: 2

    // Bitwise multiplication (*)
    printf("Bitwise multiplication (a * b): %d\n", a * b); // Output: 15

    // Bitwise division (/)
    printf("Bitwise division (a / b): %d\n", a / b); // Output: 1

    // Bitwise modulus (%)
    printf("Bitwise modulus (a %% b): %d\n", a % b); // Output: 2

    // Bitwise AND assignment (&=)
    a &= b;
    printf("Bitwise AND assignment (a &= b): %d\n", a); // Output: 1

    // Bitwise OR assignment (|=)
    a |= b;
    printf("Bitwise OR assignment (a |= b): %d\n", a); // Output: 7

    // Bitwise XOR assignment (^=)
    a ^= b;
    printf("Bitwise XOR assignment (a ^= b): %d\n", a); // Output: 6

    // Bitwise left shift assignment (<<=)
    a <<= 2;
    printf("Bitwise left shift assignment (a <<= 2): %d\n", a); // Output: 24

    // Bitwise right shift assignment (>>=)
    a >>= 2;
    printf("Bitwise right shift assignment (a >>= 2): %d\n", a); // Output: 6

    // Bitwise addition assignment (+=)
    a += b;
    printf("Bitwise addition assignment (a += b): %d\n", a); // Output: 9

    // Bitwise subtraction assignment (-=)
    a -= b;
    printf("Bitwise subtraction assignment (a -= b): %d\n", a); // Output: 6

    // Bitwise multiplication assignment (*=)
    a *= b;
    printf("Bitwise multiplication assignment (a *= b): %d\n", a); // Output: 18

    // Bitwise division assignment (/=)
    a /= b;
    printf("Bitwise division assignment (a /= b): %d\n", a); // Output: 6

    // Bitwise modulus assignment (%=)
    a %= b;
    printf("Bitwise modulus assignment (a %%= b): %d\n", a); // Output: 0

    return 0;
}