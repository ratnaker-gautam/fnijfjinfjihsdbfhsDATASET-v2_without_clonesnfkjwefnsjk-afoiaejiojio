//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Declare variables
    int a = 10, b = 5, c;

    // Bitwise AND (&)
    c = a & b;
    printf("Bitwise AND (a & b) = %d\n", c); // Output: 0 (0000 in binary)

    // Bitwise OR (|)
    c = a | b;
    printf("Bitwise OR (a | b) = %d\n", c); // Output: 15 (1111 in binary)

    // Bitwise XOR (^)
    c = a ^ b;
    printf("Bitwise XOR (a ^ b) = %d\n", c); // Output: 15 (1111 in binary)

    // Bitwise NOT (~)
    c = ~a;
    printf("Bitwise NOT (~a) = %d\n", c); // Output: -11 (1111111111111110 in binary)

    // Bitwise left shift (<<)
    c = a << 2;
    printf("Bitwise left shift (a << 2) = %d\n", c); // Output: 40 (101000 in binary)

    // Bitwise right shift (>>)
    c = a >> 2;
    printf("Bitwise right shift (a >> 2) = %d\n", c); // Output: 2 (10 in binary)

    // Bitwise addition (+)
    c = a + b;
    printf("Bitwise addition (a + b) = %d\n", c); // Output: 15 (1111 in binary)

    // Bitwise subtraction (-)
    c = a - b;
    printf("Bitwise subtraction (a - b) = %d\n", c); // Output: 5 (101 in binary)

    // Bitwise multiplication (*)
    c = a * b;
    printf("Bitwise multiplication (a * b) = %d\n", c); // Output: 0 (0000 in binary)

    // Bitwise division (/)
    c = a / b;
    printf("Bitwise division (a / b) = %d\n", c); // Output: 2 (10 in binary)

    // Bitwise modulus (%)
    c = a % b;
    printf("Bitwise modulus (a %% b) = %d\n", c); // Output: 0 (0000 in binary)

    return 0;
}