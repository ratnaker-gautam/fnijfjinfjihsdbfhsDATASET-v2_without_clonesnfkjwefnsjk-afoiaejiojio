//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
    // Declare variables
    uint8_t a = 0b11110000;
    uint8_t b = 0b00001111;

    // Print initial values
    printf("a: %08b\n", a);
    printf("b: %08b\n", b);

    // Perform bitwise AND operation
    uint8_t c = a & b;

    // Print result of AND operation
    printf("a & b: %08b\n", c);

    // Perform bitwise OR operation
    uint8_t d = a | b;

    // Print result of OR operation
    printf("a | b: %08b\n", d);

    // Perform bitwise XOR operation
    uint8_t e = a ^ b;

    // Print result of XOR operation
    printf("a ^ b: %08b\n", e);

    // Perform bitwise NOT operation on a
    uint8_t f = ~a;

    // Print result of NOT operation
    printf("~a: %08b\n", f);

    // Perform bitwise left shift operation on a by 2 bits
    uint8_t g = a << 2;

    // Print result of left shift operation
    printf("a << 2: %08b\n", g);

    // Perform bitwise right shift operation on a by 2 bits
    uint8_t h = a >> 2;

    // Print result of right shift operation
    printf("a >> 2: %08b\n", h);

    // Perform bitwise rotate left operation on a by 2 bits
    uint8_t i = (a << 2) | (a >> 6);

    // Print result of rotate left operation
    printf("rotate left(a, 2): %08b\n", i);

    // Perform bitwise rotate right operation on a by 2 bits
    uint8_t j = (a >> 2) | (a << 6);

    // Print result of rotate right operation
    printf("rotate right(a, 2): %08b\n", j);

    // Perform bitwise bitfield extraction operation
    uint8_t k = (a & 0b11110000) >> 4;

    // Print result of bitfield extraction operation
    printf("bitfield extraction(a): %08b\n", k);

    // Perform bitwise bitfield insertion operation
    uint8_t l = (a & 0b00001111) | (k << 4);

    // Print result of bitfield insertion operation
    printf("bitfield insertion(a, k): %08b\n", l);

    return 0;
}