//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: modular
#include <stdio.h>

// Define bitwise operations macros
#define BITWISE_AND(a, b) ((a) & (b))
#define BITWISE_OR(a, b) ((a) | (b))
#define BITWISE_XOR(a, b) ((a) ^ (b))
#define BITWISE_NOT(a) (~a)
#define BITWISE_LEFT_SHIFT(a, n) ((a) << (n))
#define BITWISE_RIGHT_SHIFT(a, n) ((a) >> (n))

// Define bit manipulation macros
#define BIT_SET(a, n) ((a) | (1 << n))
#define BIT_UNSET(a, n) ((a) & ~(1 << n))
#define BIT_TOGGLE(a, n) ((a) ^ (1 << n))
#define BIT_CHECK(a, n) (((a) >> n) & 1)

// Define bit field macros
#define BIT_FIELD(a, start, end) (((a) >> (start)) & (((1 << ((end) - (start) + 1)) - 1) << (start)))

// Print binary representation of an integer
void print_binary(unsigned int n) {
    unsigned int i;
    for (i = 31; i >= 0; i--) {
        printf("%d", BIT_CHECK(n, i));
    }
    printf("\n");
}

int main() {
    // Declare variables
    unsigned int a = 0b10101010;
    unsigned int b = 0b01010101;
    unsigned int c = 0;

    // Perform bitwise operations
    c = BITWISE_AND(a, b);
    printf("Bitwise AND: ");
    print_binary(c);

    c = BITWISE_OR(a, b);
    printf("Bitwise OR: ");
    print_binary(c);

    c = BITWISE_XOR(a, b);
    printf("Bitwise XOR: ");
    print_binary(c);

    c = BITWISE_NOT(a);
    printf("Bitwise NOT: ");
    print_binary(c);

    c = BITWISE_LEFT_SHIFT(a, 2);
    printf("Bitwise Left Shift: ");
    print_binary(c);

    c = BITWISE_RIGHT_SHIFT(a, 2);
    printf("Bitwise Right Shift: ");
    print_binary(c);

    // Perform bit manipulations
    c = BIT_SET(a, 3);
    printf("Bit Set: ");
    print_binary(c);

    c = BIT_UNSET(a, 3);
    printf("Bit Unset: ");
    print_binary(c);

    c = BIT_TOGGLE(a, 3);
    printf("Bit Toggle: ");
    print_binary(c);

    c = BIT_CHECK(a, 3);
    printf("Bit Check: %d\n", c);

    // Extract bit field
    c = BIT_FIELD(a, 2, 5);
    printf("Bit Field: ");
    print_binary(c);

    return 0;
}