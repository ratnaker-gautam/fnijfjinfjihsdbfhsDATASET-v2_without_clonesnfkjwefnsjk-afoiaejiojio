//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Ada Lovelace
#include <stdio.h>

int main() {
    int a, b, c, d, e, f;

    a = 12;
    b = 34;
    c = 56;
    d = 78;
    e = 90;
    f = 102;

    // Bitwise AND operation
    printf("Bitwise AND operation:\n");
    printf("%d & %d = %d\n", a, b, a & b);
    printf("%d & %d = %d\n", c, d, c & d);
    printf("%d & %d = %d\n", e, f, e & f);

    // Bitwise OR operation
    printf("\nBitwise OR operation:\n");
    printf("%d | %d = %d\n", a, b, a | b);
    printf("%d | %d = %d\n", c, d, c | d);
    printf("%d | %d = %d\n", e, f, e | f);

    // Bitwise XOR operation
    printf("\nBitwise XOR operation:\n");
    printf("%d ^ %d = %d\n", a, b, a ^ b);
    printf("%d ^ %d = %d\n", c, d, c ^ d);
    printf("%d ^ %d = %d\n", e, f, e ^ f);

    // Bitwise NOT operation
    printf("\nBitwise NOT operation:\n");
    printf("%d = %d\n", a, ~a);
    printf("%d = %d\n", b, ~b);
    printf("%d = %d\n", c, ~c);

    // Bitwise left shift operation
    printf("\nBitwise left shift operation:\n");
    printf("%d << 2 = %d\n", a, a << 2);
    printf("%d << 2 = %d\n", b, b << 2);
    printf("%d << 2 = %d\n", c, c << 2);

    // Bitwise right shift operation
    printf("\nBitwise right shift operation:\n");
    printf("%d >> 2 = %d\n", a, a >> 2);
    printf("%d >> 2 = %d\n", b, b >> 2);
    printf("%d >> 2 = %d\n", c, c >> 2);

    return 0;
}