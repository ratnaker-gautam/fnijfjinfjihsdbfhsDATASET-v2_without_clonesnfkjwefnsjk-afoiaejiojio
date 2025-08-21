//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: scientific
#include <stdio.h>

int main() {
    int a, b, c, d, e, f;
    int result;

    // Set up some input values
    a = 0b10101010; // 10101010 in binary
    b = 0b11001110; // 11001110 in binary
    c = 0b10101001; // 10101001 in binary
    d = 0b11110000; // 11110000 in binary
    e = 0b10001010; // 10001010 in binary
    f = 0b10010001; // 10010001 in binary

    // Perform bitwise AND operation
    result = a & b; // 10101010 & 11001110 = 10001110
    printf("Bitwise AND of a and b: %d\n", result);

    // Perform bitwise OR operation
    result = a | b; // 10101010 | 11001110 = 11102120
    printf("Bitwise OR of a and b: %d\n", result);

    // Perform bitwise XOR operation
    result = a ^ b; // 10101010 ^ 11001110 = 10010000
    printf("Bitwise XOR of a and b: %d\n", result);

    // Perform bitwise NOT operation
    result = ~a; // ~0b10101010 = 0b11010101
    printf("Bitwise NOT of a: %d\n", result);

    // Perform bit shift left operation
    result = a << 2; // 0b10101010 << 2 = 0b11002020
    printf("Bit shift left of a by 2: %d\n", result);

    // Perform bit shift right operation
    result = a >> 2; // 0b10101010 >> 2 = 0b01001000
    printf("Bit shift right of a by 2: %d\n", result);

    // Perform bitwise AND with a mask
    result = a & 0b11000000; // 0b10101010 & 0b11000000 = 0b10000000
    printf("Bitwise AND of a with mask: %d\n", result);

    // Perform bitwise OR with a mask
    result = a | 0b11000000; // 0b10101010 | 0b11000000 = 0b11000000
    printf("Bitwise OR of a with mask: %d\n", result);

    // Perform bitwise XOR with a mask
    result = a ^ 0b11000000; // 0b10101010 ^ 0b11000000 = 0b10000000
    printf("Bitwise XOR of a with mask: %d\n", result);

    return 0;
}