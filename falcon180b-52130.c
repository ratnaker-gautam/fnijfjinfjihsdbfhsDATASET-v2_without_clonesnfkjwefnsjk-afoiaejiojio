//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: ultraprecise
#include <stdio.h>

int main() {
    int a = 0b10101010, b = 0b10101100, c = 0;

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

    // Left Shift
    c = a << 2;
    printf("Left Shift: %d\n", c);

    // Right Shift
    c = a >> 2;
    printf("Right Shift: %d\n", c);

    // Bitwise AND with a mask
    c = a & 0b11111100;
    printf("Bitwise AND with a mask: %d\n", c);

    // Bitwise OR with a mask
    c = b | 0b00000100;
    printf("Bitwise OR with a mask: %d\n", c);

    // Bitwise XOR with a mask
    c = b ^ 0b11111000;
    printf("Bitwise XOR with a mask: %d\n", c);

    // Bitwise NOT with a mask
    c = ~b & 0b11111111;
    printf("Bitwise NOT with a mask: %d\n", c);

    // Bitwise AND with a rotated mask
    c = a & (0b11111100 >> 2);
    printf("Bitwise AND with a rotated mask: %d\n", c);

    // Bitwise OR with a rotated mask
    c = b | (0b00000100 << 2);
    printf("Bitwise OR with a rotated mask: %d\n", c);

    // Bitwise XOR with a rotated mask
    c = b ^ (0b11111000 >> 2);
    printf("Bitwise XOR with a rotated mask: %d\n", c);

    // Bitwise NOT with a rotated mask
    c = ~b & (0b11111111 << 2);
    printf("Bitwise NOT with a rotated mask: %d\n", c);

    return 0;
}