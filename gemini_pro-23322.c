//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Declare variables
    int a = 5;
    int b = 7;
    int c = 0;

    // Bitwise AND
    c = a & b;
    printf("Bitwise AND: %d\n", c); // Output: 5

    // Bitwise OR
    c = a | b;
    printf("Bitwise OR: %d\n", c); // Output: 7

    // Bitwise XOR
    c = a ^ b;
    printf("Bitwise XOR: %d\n", c); // Output: 2

    // Bitwise NOT
    c = ~a;
    printf("Bitwise NOT: %d\n", c); // Output: -6

    // Bitwise left shift
    c = a << 2;
    printf("Bitwise left shift: %d\n", c); // Output: 20

    // Bitwise right shift
    c = a >> 2;
    printf("Bitwise right shift: %d\n", c); // Output: 1

    // Bitwise rotate left
    c = (a << 2) | (a >> 6);
    printf("Bitwise rotate left: %d\n", c); // Output: 10

    // Bitwise rotate right
    c = (a >> 2) | (a << 6);
    printf("Bitwise rotate right: %d\n", c); // Output: 0

    // Bitwise extract bits
    c = a & 0x0F;
    printf("Bitwise extract bits: %d\n", c); // Output: 5

    // Bitwise set bits
    c = a | 0x08;
    printf("Bitwise set bits: %d\n", c); // Output: 13

    // Bitwise clear bits
    c = a & ~0x04;
    printf("Bitwise clear bits: %d\n", c); // Output: 1

    // Bitwise toggle bits
    c = a ^ 0x02;
    printf("Bitwise toggle bits: %d\n", c); // Output: 7

    return 0;
}