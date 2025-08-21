//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main() {
    unsigned char a = 0b10101010;
    unsigned char b = 0b01010101;
    unsigned char c;

    // Bitwise AND
    c = a & b;
    printf("Bitwise AND: %d\n", c);

    // Bitwise OR
    c = a | b;
    printf("Bitwise OR: %d\n", c);

    // Bitwise XOR
    c = a ^ b;
    printf("Bitwise XOR: %d\n", c);

    // Bitwise NOT
    c = ~a;
    printf("Bitwise NOT: %d\n", c);

    // Left shift
    c = a << 2;
    printf("Left shift by 2: %d\n", c);

    // Right shift
    c = a >> 2;
    printf("Right shift by 2: %d\n", c);

    // Bitwise AND with 1
    c = a & 1;
    printf("Bitwise AND with 1: %d\n", c);

    // Bitwise OR with 1
    c = a | 1;
    printf("Bitwise OR with 1: %d\n", c);

    // Bitwise XOR with 1
    c = a ^ 1;
    printf("Bitwise XOR with 1: %d\n", c);

    // Bitwise NOT with 1
    c = ~a & 1;
    printf("Bitwise NOT with 1: %d\n", c);

    // Bitwise AND with 2
    c = a & 0b10;
    printf("Bitwise AND with 2: %d\n", c);

    // Bitwise OR with 2
    c = a | 0b10;
    printf("Bitwise OR with 2: %d\n", c);

    // Bitwise XOR with 2
    c = a ^ 0b10;
    printf("Bitwise XOR with 2: %d\n", c);

    // Bitwise NOT with 2
    c = ~a & 0b10;
    printf("Bitwise NOT with 2: %d\n", c);

    return 0;
}