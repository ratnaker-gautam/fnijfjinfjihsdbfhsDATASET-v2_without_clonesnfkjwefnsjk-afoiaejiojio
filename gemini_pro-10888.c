//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Define some bitwise operators
    #define AND &
    #define OR  |
    #define XOR ^
    #define NOT ~
    #define LSHIFT <<
    #define RSHIFT >>

    // Define some bitmasks
    #define BITMASK_0 0x01
    #define BITMASK_1 0x02
    #define BITMASK_2 0x04
    #define BITMASK_3 0x08
    #define BITMASK_4 0x10
    #define BITMASK_5 0x20
    #define BITMASK_6 0x40
    #define BITMASK_7 0x80

    // Define some variables
    int a = 0x55;
    int b = 0x33;

    // Print the original values of a and b
    printf("a = 0x%02X\n", a);
    printf("b = 0x%02X\n", b);

    // Perform bitwise AND operation
    int c = a AND b;
    printf("a AND b = 0x%02X\n", c);

    // Perform bitwise OR operation
    int d = a OR b;
    printf("a OR b = 0x%02X\n", d);

    // Perform bitwise XOR operation
    int e = a XOR b;
    printf("a XOR b = 0x%02X\n", e);

    // Perform bitwise NOT operation
    int f = NOT a;
    printf("NOT a = 0x%02X\n", f);

    // Perform bitwise left shift operation
    int g = a LSHIFT 2;
    printf("a << 2 = 0x%02X\n", g);

    // Perform bitwise right shift operation
    int h = a RSHIFT 2;
    printf("a >> 2 = 0x%02X\n", h);

    // Perform bitwise bitmask operations
    int i = a & BITMASK_0;
    printf("a & BITMASK_0 = 0x%02X\n", i);

    int j = a | BITMASK_1;
    printf("a | BITMASK_1 = 0x%02X\n", j);

    int k = a ^ BITMASK_2;
    printf("a ^ BITMASK_2 = 0x%02X\n", k);

    return 0;
}