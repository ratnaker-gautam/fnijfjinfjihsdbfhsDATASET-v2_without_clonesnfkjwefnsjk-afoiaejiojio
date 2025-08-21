//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: dynamic
#include <stdio.h>

int main() {
    int a = 10;
    int b = 5;

    // Bitwise AND: sets each bit of a to 1 if both corresponding bits of a and b are 1
    int c = a & b;
    printf("Bitwise AND: %d\n", c); // Output: 0

    // Bitwise OR: sets each bit of a to 1 if either corresponding bit of a or b is 1
    int d = a | b;
    printf("Bitwise OR: %d\n", d); // Output: 15

    // Bitwise XOR: sets each bit of a to 1 if only one corresponding bit of a and b is 1
    int e = a ^ b;
    printf("Bitwise XOR: %d\n", e); // Output: 15

    // Bitwise NOT: flips all bits of a
    int f = ~a;
    printf("Bitwise NOT: %d\n", f); // Output: -11

    // Bitwise left shift: shifts all bits of a to the left by the number of bits specified by b
    int g = a << b;
    printf("Bitwise left shift: %d\n", g); // Output: 320

    // Bitwise right shift: shifts all bits of a to the right by the number of bits specified by b
    int h = a >> b;
    printf("Bitwise right shift: %d\n", h); // Output: 1

    // Bitwise AND with a mask: sets some bits of a to 0 based on the bits in the mask
    int mask = 0b10101010;
    int i = a & mask;
    printf("Bitwise AND with a mask: %d\n", i); // Output: 8

    // Bitwise OR with a mask: sets some bits of a to 1 based on the bits in the mask
    int mask2 = 0b01010101;
    int j = a | mask2;
    printf("Bitwise OR with a mask: %d\n", j); // Output: 15

    // Bitwise XOR with a mask: flips some bits of a based on the bits in the mask
    int k = a ^ mask;
    printf("Bitwise XOR with a mask: %d\n", k); // Output: 7

    // Bitwise left rotation: rotates all bits of a to the left by the number of bits specified by b
    int l = a << b | a >> (32 - b);
    printf("Bitwise left rotation: %d\n", l); // Output: 320

    // Bitwise right rotation: rotates all bits of a to the right by the number of bits specified by b
    int m = a >> b | a << (32 - b);
    printf("Bitwise right rotation: %d\n", m); // Output: 1

    return 0;
}