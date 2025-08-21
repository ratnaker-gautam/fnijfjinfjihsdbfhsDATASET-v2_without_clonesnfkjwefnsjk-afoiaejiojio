//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define CONFIG_A 1
#define CONFIG_B 0
#define CONFIG_C 1

int main(void)
{
    int a = 10;
    int b = 20;
    int c = 30;

    // Bitwise AND
    printf("Bitwise AND:\n");
    printf("a & b = %d\n", a & b);
    printf("a & c = %d\n", a & c);

    // Bitwise OR
    printf("Bitwise OR:\n");
    printf("a | b = %d\n", a | b);
    printf("a | c = %d\n", a | c);

    // Bitwise XOR
    printf("Bitwise XOR:\n");
    printf("a ^ b = %d\n", a ^ b);
    printf("a ^ c = %d\n", a ^ c);

    // Bitwise NOT
    printf("Bitwise NOT:\n");
    printf("~a = %d\n", ~a);
    printf("~b = %d\n", ~b);
    printf("~c = %d\n", ~c);

    // Bitwise left shift
    printf("Bitwise left shift:\n");
    printf("a << 1 = %d\n", a << 1);
    printf("b << 2 = %d\n", b << 2);
    printf("c << 3 = %d\n", c << 3);

    // Bitwise right shift
    printf("Bitwise right shift:\n");
    printf("a >> 1 = %d\n", a >> 1);
    printf("b >> 2 = %d\n", b >> 2);
    printf("c >> 3 = %d\n", c >> 3);

#if CONFIG_A
    // Bitwise rotate left
    printf("Bitwise rotate left:\n");
    printf("a << 1 | a >> 31 = %d\n", (a << 1) | (a >> 31));
    printf("b << 2 | b >> 30 = %d\n", (b << 2) | (b >> 30));
    printf("c << 3 | c >> 29 = %d\n", (c << 3) | (c >> 29));
#endif

#if CONFIG_B
    // Bitwise rotate right
    printf("Bitwise rotate right:\n");
    printf("a >> 1 | a << 31 = %d\n", (a >> 1) | (a << 31));
    printf("b >> 2 | b << 30 = %d\n", (b >> 2) | (b << 30));
    printf("c >> 3 | c << 29 = %d\n", (c >> 3) | (c << 29));
#endif

#if CONFIG_C
    // Bitwise count set bits
    printf("Bitwise count set bits:\n");
    printf("__builtin_popcount(a) = %d\n", __builtin_popcount(a));
    printf("__builtin_popcount(b) = %d\n", __builtin_popcount(b));
    printf("__builtin_popcount(c) = %d\n", __builtin_popcount(c));

    // Bitwise count trailing zeros
    printf("Bitwise count trailing zeros:\n");
    printf("__builtin_ctz(a) = %d\n", __builtin_ctz(a));
    printf("__builtin_ctz(b) = %d\n", __builtin_ctz(b));
    printf("__builtin_ctz(c) = %d\n", __builtin_ctz(c));
#endif

    return 0;
}