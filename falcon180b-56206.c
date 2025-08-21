//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

/*
 * This program demonstrates various bitwise operations in C.
 * It includes examples of bitwise AND, OR, XOR, left shift,
 * right shift, and bitwise NOT operations.
 */

int main() {
    int a, b, c, d, e;

    /* Bitwise AND */
    a = 0b10101010;
    b = 0b00110011;
    c = a & b;
    printf("Bitwise AND: %d\n", c);

    /* Bitwise OR */
    a = 0b10101010;
    b = 0b00110011;
    c = a | b;
    printf("Bitwise OR: %d\n", c);

    /* Bitwise XOR */
    a = 0b10101010;
    b = 0b00110011;
    c = a ^ b;
    printf("Bitwise XOR: %d\n", c);

    /* Left shift */
    a = 0b10101010;
    b = 2;
    c = a << b;
    printf("Left shift: %d\n", c);

    /* Right shift */
    a = 0b10101010;
    b = 2;
    c = a >> b;
    printf("Right shift: %d\n", c);

    /* Bitwise NOT */
    a = 0b10101010;
    b = ~a;
    printf("Bitwise NOT: %d\n", b);

    /* Bitwise NOT and 1's complement */
    a = 0b10101010;
    b = ~a;
    c = b + 1;
    printf("1's complement: %d\n", c);

    return 0;
}