//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: funny
#include <stdio.h>

// Macros for bitwise operations
#define AND(a, b) ((a) & (b))
#define OR(a, b) ((a) | (b))
#define XOR(a, b) ((a) ^ (b))
#define NOT(a) (~a)
#define SHIFT_LEFT(a, b) ((a) << (b))
#define SHIFT_RIGHT(a, b) ((a) >> (b))

int main() {
    // Declare variables
    unsigned int a = 0b10101010;
    unsigned int b = 0b01010101;

    // Perform bitwise operations
    printf("AND: %u\n", AND(a, b));
    printf("OR: %u\n", OR(a, b));
    printf("XOR: %u\n", XOR(a, b));
    printf("NOT: %u\n", NOT(a));
    printf("SHIFT LEFT: %u\n", SHIFT_LEFT(a, 2));
    printf("SHIFT RIGHT: %u\n", SHIFT_RIGHT(a, 2));

    // A few funny scenarios with bitwise operations

    // Scenario 1: Check if a number is even or odd
    if (a & 1) {
        printf("Oops, %u is odd!\n", a);
    } else {
        printf("Yay, %u is even!\n", a);
    }

    // Scenario 2: Turn on every other bit in a number
    b = b | 0b01010101;
    printf("Every other bit turned on: %u\n", b);

    // Scenario 3: Count the number of 1s in a number
    int count = 0;
    while (a) {
        if (a & 1) {
            count++;
        }
        a >>= 1;
    }
    printf("Number of 1s: %d\n", count);

    // Scenario 4: Swap the values of two numbers without using a temporary variable
    a ^= b;
    b ^= a;
    a ^= b;
    printf("Swapped values: a = %u, b = %u\n", a, b);

    return 0;
}