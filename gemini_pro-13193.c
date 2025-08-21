//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Bitwise AND (&)
    int a = 5; // 0101
    int b = 3; // 0011
    int c = a & b; // 0001

    // Bitwise OR (|)
    a = 5; // 0101
    b = 3; // 0011
    c = a | b; // 0111

    // Bitwise XOR (^)
    a = 5; // 0101
    b = 3; // 0011
    c = a ^ b; // 0110

    // Bitwise NOT (~)
    a = 5; // 0101
    c = ~a; // 1010

    // Bitwise left shift (<<)
    a = 5; // 0101
    c = a << 2; // 10100

    // Bitwise right shift (>>)
    a = 5; // 0101
    c = a >> 2; // 0001

    // Bitwise assignment operators
    a = 5; // 0101
    a &= 3; // 0001
    a |= 3; // 0111
    a ^= 3; // 0110
    a <<= 2; // 10100
    a >>= 2; // 0001

    // Example: Check if a number is even or odd
    a = 5; // 0101
    if (a & 1) {
        printf("Odd\n");
    } else {
        printf("Even\n");
    }

    // Example: Set the nth bit of a number
    a = 5; // 0101
    int n = 2;
    a |= (1 << n); // 0111

    // Example: Clear the nth bit of a number
    a = 5; // 0101
    a &= ~(1 << n); // 0100

    // Example: Toggle the nth bit of a number
    a = 5; // 0101
    a ^= (1 << n); // 0111

    return 0;
}