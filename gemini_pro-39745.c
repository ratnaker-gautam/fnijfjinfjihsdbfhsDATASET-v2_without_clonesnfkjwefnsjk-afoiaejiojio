//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: relaxed
#include <stdio.h>

int main() {
    // Bitwise operators:
    // & (and), | (or), ^ (xor), << (left shift), >> (right shift), ~ (not)

    // Bitwise AND (&) operation:
    // 0 & 0 = 0
    // 0 & 1 = 0
    // 1 & 0 = 0
    // 1 & 1 = 1

    // Bitwise OR (|) operation:
    // 0 | 0 = 0
    // 0 | 1 = 1
    // 1 | 0 = 1
    // 1 | 1 = 1

    // Bitwise XOR (^) operation:
    // 0 ^ 0 = 0
    // 0 ^ 1 = 1
    // 1 ^ 0 = 1
    // 1 ^ 1 = 0

    // Bitwise left shift (<<) operation:
    // 0 << 1 = 0
    // 1 << 1 = 2
    // 10 << 1 = 20
    // 100 << 1 = 200

    // Bitwise right shift (>>) operation:
    // 0 >> 1 = 0
    // 1 >> 1 = 0
    // 10 >> 1 = 5
    // 100 >> 1 = 50

    // Bitwise NOT (~) operation:
    // ~0 = 1
    // ~1 = 0
    // ~10 = -11
    // ~100 = -101

    // Example:
    int a = 5; // 0101
    int b = 3; // 0011

    printf("a & b = %d\n", a & b); // 0001
    printf("a | b = %d\n", a | b); // 0111
    printf("a ^ b = %d\n", a ^ b); // 0110
    printf("a << 1 = %d\n", a << 1); // 1010
    printf("a >> 1 = %d\n", a >> 1); // 0010
    printf("~a = %d\n", ~a); // 1010

    return 0;
}