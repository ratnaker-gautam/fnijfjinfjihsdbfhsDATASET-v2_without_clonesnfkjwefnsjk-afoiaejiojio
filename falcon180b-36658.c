//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main() {
    int a = 10;
    int b = 20;

    printf("Before Bitwise Operations:\n");
    printf("a = %d\n", a);
    printf("b = %d\n", b);

    // Bitwise AND
    a &= b;
    printf("a &= b = %d\n", a);

    // Bitwise OR
    a |= b;
    printf("a |= b = %d\n", a);

    // Bitwise XOR
    a ^= b;
    printf("a ^= b = %d\n", a);

    // Bitwise NOT
    a = ~a;
    printf("a = ~a = %d\n", a);

    // Bitwise Left Shift
    a <<= 2;
    printf("a <<= 2 = %d\n", a);

    // Bitwise Right Shift
    a >>= 2;
    printf("a >>= 2 = %d\n", a);

    // Bitwise Right Shift with Zero Fill
    a >>= 4;
    printf("a >>= 4 = %d\n", a);

    // Bitwise Rotate Left
    a = (a << 4) | (a >> 28);
    printf("a = (a << 4) | (a >> 28) = %d\n", a);

    // Bitwise Rotate Right
    a = (a >> 4) | (a << 28);
    printf("a = (a >> 4) | (a << 28) = %d\n", a);

    return 0;
}