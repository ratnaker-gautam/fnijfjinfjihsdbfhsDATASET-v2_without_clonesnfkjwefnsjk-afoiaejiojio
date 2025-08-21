//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: satisfied
#include <stdio.h>

int main() {
    // Initialize variables
    int a = 10;
    int b = 5;
    int result;

    // Bitwise AND (&)
    result = a & b;
    printf("Bitwise AND (a & b): %d\n", result);

    // Bitwise OR (|)
    result = a | b;
    printf("Bitwise OR (a | b): %d\n", result);

    // Bitwise XOR (^)
    result = a ^ b;
    printf("Bitwise XOR (a ^ b): %d\n", result);

    // Bitwise NOT (~)
    result = ~a;
    printf("Bitwise NOT (~a): %d\n", result);

    // Bitwise left shift (<<)
    result = a << 2;
    printf("Bitwise left shift (a << 2): %d\n", result);

    // Bitwise right shift (>>)
    result = a >> 2;
    printf("Bitwise right shift (a >> 2): %d\n", result);

    // Bitwise complement (~)
    result = ~0;
    printf("Bitwise complement (~0): %d\n", result);

    // Bitwise ternary operator (?)
    int min = (a < b) ? a : b;
    printf("Bitwise ternary operator (a < b) ? a : b): %d\n", min);

    // Bitwise flag manipulation
    int flags = 0;
    flags |= (1 << 0); // Set the first flag
    flags &= ~(1 << 1); // Clear the second flag
    printf("Bitwise flag manipulation (flags): %d\n", flags);

    // Bitwise tricks
    a = 10;
    a = a << 1; // Multiply by 2
    a = a + a; // Multiply by 4
    a = a >> 1; // Divide by 4
    printf("Bitwise tricks (a): %d\n", a);

    return 0;
}