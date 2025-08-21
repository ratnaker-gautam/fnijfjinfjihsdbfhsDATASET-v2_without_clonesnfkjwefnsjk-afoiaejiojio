//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>

int main() {
    int a, b, c, d, e, f;
    unsigned int m, n, o, p;

    // Bitwise AND
    a = 0b11110111;
    b = 0b11101010;
    c = a & b;
    printf("Bitwise AND of 0b11110111 and 0b11101010: %x\n", c);

    // Bitwise OR
    a = 0b11110111;
    b = 0b11101010;
    c = a | b;
    printf("Bitwise OR of 0b11110111 and 0b11101010: %x\n", c);

    // Bitwise XOR
    a = 0b11110111;
    b = 0b11101010;
    c = a ^ b;
    printf("Bitwise XOR of 0b11110111 and 0b11101010: %x\n", c);

    // Bitwise SHIFT LEFT
    a = 0b11110111;
    b = 4;
    c = a << b;
    printf("Bitwise SHIFT LEFT of 0b11110111 by 4: %x\n", c);

    // Bitwise SHIFT RIGHT
    a = 0b11110111;
    b = 4;
    c = a >> b;
    printf("Bitwise SHIFT RIGHT of 0b11110111 by 4: %x\n", c);

    // Bitwise NOT
    a = 0b11110111;
    c = ~a;
    printf("Bitwise NOT of 0b11110111: %x\n", c);

    // Bitwise IF-THEN-ELSE
    a = 0b11110111;
    b = 0b11101010;
    c = (a == b) ? 1 : 0;
    printf("Bitwise IF-THEN-ELSE of 0b11110111 and 0b11101010: %d\n", c);

    // Bitwise SWAP
    a = 0b11110111;
    b = 0b11101010;
    c = (a ^ b) ^ (a & b);
    printf("Bitwise SWAP of 0b11110111 and 0b11101010: %x\n", c);

    // Bitwise FLIP-FLOP
    a = 0b11110111;
    b = 0b11101010;
    c = (a & b) | (~a & ~b);
    printf("Bitwise FLIP-FLOP of 0b11110111 and 0b11101010: %x\n", c);

    return 0;
}