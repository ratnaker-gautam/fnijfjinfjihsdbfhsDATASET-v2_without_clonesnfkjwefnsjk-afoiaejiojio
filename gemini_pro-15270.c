//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Define bitwise operators
#define AND &
#define OR |
#define XOR ^
#define NOT ~
#define LSHIFT <<
#define RSHIFT >>

// Define bitmasks
#define BIT0 0x01
#define BIT1 0x02
#define BIT2 0x04
#define BIT3 0x08
#define BIT4 0x10
#define BIT5 0x20
#define BIT6 0x40
#define BIT7 0x80

// Define bit positions
#define POS0 0
#define POS1 1
#define POS2 2
#define POS3 3
#define POS4 4
#define POS5 5
#define POS6 6
#define POS7 7

// Print binary representation of a number
void print_binary(unsigned int number) {
    for (int i = POS7; i >= POS0; i--) {
        printf("%d", (number & (1 << i)) != 0);
    }
}

int main() {
    // Initialize variables
    unsigned int a = 0x55;
    unsigned int b = 0xAA;
    unsigned int result;

    // Perform bitwise operations
    result = a AND b;
    printf("AND: ");
    print_binary(result);
    printf("\n");

    result = a OR b;
    printf("OR: ");
    print_binary(result);
    printf("\n");

    result = a XOR b;
    printf("XOR: ");
    print_binary(result);
    printf("\n");

    result = NOT a;
    printf("NOT: ");
    print_binary(result);
    printf("\n");

    result = a LSHIFT 2;
    printf("LSHIFT: ");
    print_binary(result);
    printf("\n");

    result = a RSHIFT 2;
    printf("RSHIFT: ");
    print_binary(result);
    printf("\n");

    // Check if a bit is set
    if ((a & BIT2) != 0) {
        printf("Bit 2 of 'a' is set\n");
    }

    // Set a bit
    a |= BIT3;
    printf("Bit 3 of 'a' was set\n");

    // Clear a bit
    a &= ~BIT4;
    printf("Bit 4 of 'a' was cleared\n");

    // Toggle a bit
    a ^= BIT5;
    printf("Bit 5 of 'a' was toggled\n");

    return 0;
}