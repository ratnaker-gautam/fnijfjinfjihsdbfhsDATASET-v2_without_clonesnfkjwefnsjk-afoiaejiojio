//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define a macro to print binary representation of a value
#define PRINT_BINARY(value) \
    do { \
        for (int i = 31; i >= 0; i--) { \
            printf("%d", (value >> i) & 1); \
        } \
        printf("\n"); \
    } while (0)

// Define a macro to perform bitwise operations on two values
#define BITWISE_OP(op, a, b) \
    do { \
        printf("Result of %d %s %d = ", a, #op, b); \
        PRINT_BINARY(a op b); \
    } while (0)

// Define a function to perform bitwise AND operation
void bitwise_and(unsigned int a, unsigned int b) {
    BITWISE_OP(&, a, b);
}

// Define a function to perform bitwise OR operation
void bitwise_or(unsigned int a, unsigned int b) {
    BITWISE_OP(|, a, b);
}

// Define a function to perform bitwise XOR operation
void bitwise_xor(unsigned int a, unsigned int b) {
    BITWISE_OP(^, a, b);
}

// Define a function to perform bitwise NOT operation
void bitwise_not(unsigned int a) {
    printf("Result of ~%d = ", a);
    PRINT_BINARY(~a);
}

// Define a function to perform bitwise shift operation
void bitwise_shift(unsigned int a, int n) {
    printf("Result of %d << %d = ", a, n);
    PRINT_BINARY(a << n);
}

// Define a function to perform bitwise right shift operation
void bitwise_right_shift(unsigned int a, int n) {
    printf("Result of %d >> %d = ", a, n);
    PRINT_BINARY(a >> n);
}

int main() {
    // Test bitwise AND operation
    bitwise_and(0b11001100, 0b10101010);

    // Test bitwise OR operation
    bitwise_or(0b11001100, 0b10101010);

    // Test bitwise XOR operation
    bitwise_xor(0b11001100, 0b10101010);

    // Test bitwise NOT operation
    bitwise_not(0b11001100);

    // Test bitwise shift operation
    bitwise_shift(0b11001100, 4);

    // Test bitwise right shift operation
    bitwise_right_shift(0b11001100, 4);

    return 0;
}