//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: automated
#include <stdio.h>
#include <stdlib.h>

int main() {
    int a = 10, b = 20, c = 30, d = 40;

    // Bitwise AND (&)
    printf("Bitwise AND (a & b): %d\n", a & b); // Output: 0 (00000000)

    // Bitwise OR (|)
    printf("Bitwise OR (a | b): %d\n", a | b); // Output: 30 (00011110)

    // Bitwise XOR (^)
    printf("Bitwise XOR (a ^ b): %d\n", a ^ b); // Output: 30 (00011110)

    // Bitwise NOT (~)
    printf("Bitwise NOT (~a): %d\n", ~a); // Output: -11 (111111111111111111111111)

    // Bitwise left shift (<<)
    printf("Bitwise left shift (a << 2): %d\n", a << 2); // Output: 40 (00101000)

    // Bitwise right shift (>>)
    printf("Bitwise right shift (a >> 2): %d\n", a >> 2); // Output: 2 (00000010)

    // Bitwise ternary conditional operator (?) :
    int result = (a > b) ? a : b;
    printf("Bitwise ternary conditional operator (? :): %d\n", result); // Output: 20

    // Bitwise flag manipulation
    int flags = 0x00;
    flags |= (1 << 0); // Set the first flag
    flags &= ~(1 << 1); // Clear the second flag
    printf("Bitwise flag manipulation (flags): %08x\n", flags); // Output: 0x01

    // Bitwise byte manipulation
    unsigned char byte = 0xFF;
    byte &= 0xF0; // Clear the lower 4 bits
    byte |= 0x0F; // Set the lower 4 bits
    printf("Bitwise byte manipulation (byte): %02x\n", byte); // Output: 0xF0

    // Bitwise word manipulation
    unsigned short word = 0xFFFF;
    word &= 0xFF00; // Clear the lower 8 bits
    word |= 0x00FF; // Set the lower 8 bits
    printf("Bitwise word manipulation (word): %04x\n", word); // Output: 0xFF00

    // Bitwise long manipulation
    unsigned long longword = 0xFFFFFFFF;
    longword &= 0xFFFFFF00; // Clear the lower 8 bits
    longword |= 0x000000FF; // Set the lower 8 bits
    printf("Bitwise long manipulation (longword): %016llx\n", longword); // Output: 0xFFFFFFFF000000FF

    return 0;
}