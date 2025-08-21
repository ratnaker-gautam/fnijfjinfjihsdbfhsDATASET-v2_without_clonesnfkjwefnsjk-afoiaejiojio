//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>

int main() {
    // Bitwise AND (&)
    int a = 10; // 1010 in binary
    int b = 6;  // 0110 in binary
    int c = a & b; // 0110 in binary = 6
    printf("a & b = %d\n", c);

    // Bitwise OR (|)
    c = a | b; // 1110 in binary = 14
    printf("a | b = %d\n", c);

    // Bitwise XOR (^)
    c = a ^ b; // 1000 in binary = 8
    printf("a ^ b = %d\n", c);

    // Bitwise NOT (~)
    c = ~a; // 0101 in binary = -11
    printf("~a = %d\n", c);

    // Bitwise left shift (<<)
    c = a << 2; // 101000 in binary = 40
    printf("a << 2 = %d\n", c);

    // Bitwise right shift (>>)
    c = a >> 2; // 0010 in binary = 2
    printf("a >> 2 = %d\n", c);

    // Bitwise operators used for bit manipulation and optimization
    // Example: Check if a number is even or odd
    int n = 10;
    if (n & 1) {
        printf("%d is odd\n", n);
    } else {
        printf("%d is even\n", n);
    }

    // Example: Swap two numbers without using a temporary variable
    int x = 10;
    int y = 6;
    x = x ^ y;
    y = x ^ y;
    x = x ^ y;
    printf("After swap: x = %d, y = %d\n", x, y);

    // Example: Find the maximum of two numbers using bitwise operators
    int max = a > b ? a : b;
    printf("Maximum of a and b: %d\n", max);

    return 0;
}