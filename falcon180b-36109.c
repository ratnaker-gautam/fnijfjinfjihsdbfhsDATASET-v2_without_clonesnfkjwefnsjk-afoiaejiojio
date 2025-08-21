//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

int main() {
    int a = 0b10101010;
    int b = 0b01010101;

    // Bitwise OR
    int c = a | b;
    printf("Bitwise OR: %d\n", c);

    // Bitwise AND
    int d = a & b;
    printf("Bitwise AND: %d\n", d);

    // Bitwise XOR
    int e = a ^ b;
    printf("Bitwise XOR: %d\n", e);

    // Bitwise NOT
    int f = ~a;
    printf("Bitwise NOT: %d\n", f);

    // Bitwise left shift
    int g = a << 2;
    printf("Left shift by 2: %d\n", g);

    // Bitwise right shift
    int h = a >> 2;
    printf("Right shift by 2: %d\n", h);

    // Bitwise complement
    int i = ~a;
    printf("Bitwise complement: %d\n", i);

    // Bitwise AND with a mask
    int j = a & 0b11111111;
    printf("Bitwise AND with a mask: %d\n", j);

    // Bitwise XOR with a mask
    int k = a ^ 0b11111111;
    printf("Bitwise XOR with a mask: %d\n", k);

    // Bitwise OR with a mask
    int l = a | 0b00000001;
    printf("Bitwise OR with a mask: %d\n", l);

    // Bitwise shift with a mask
    int m = a << 2 & 0b11111111;
    printf("Bitwise shift with a mask: %d\n", m);

    // Bitwise rotate
    int n = (a << 2) | (a >> 4);
    printf("Bitwise rotate: %d\n", n);

    // Bitwise rotate with a mask
    int o = (a << 2) & 0b11111111;
    printf("Bitwise rotate with a mask: %d\n", o);

    // Bitwise shift and rotate
    int p = (a << 2) ^ (a >> 4);
    printf("Bitwise shift and rotate: %d\n", p);

    return 0;
}