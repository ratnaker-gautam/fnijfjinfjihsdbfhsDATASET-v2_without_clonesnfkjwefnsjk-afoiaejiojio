//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main(void) {
    int a = 5;
    int b = 3;
    int c = 0;
    int d = 0;
    int e = 0;
    int f = 0;
    int g = 0;
    int h = 0;

    // Bitwise OR
    c = a | b;
    printf("Bitwise OR of %d and %d is %d\n", a, b, c);

    // Bitwise AND
    d = a & b;
    printf("Bitwise AND of %d and %d is %d\n", a, b, d);

    // Bitwise XOR
    e = a ^ b;
    printf("Bitwise XOR of %d and %d is %d\n", a, b, e);

    // Bitwise NOT
    f = ~a;
    printf("Bitwise NOT of %d is %d\n", a, f);

    // Left Shift
    g = a << 3;
    printf("Left shift of %d by 3 is %d\n", a, g);

    // Right Shift
    h = a >> 2;
    printf("Right shift of %d by 2 is %d\n", a, h);

    // Bitwise OR with multiple variables
    int i = 10;
    int j = 20;
    int k = 30;
    int l = i | j | k;
    printf("Bitwise OR of %d, %d and %d is %d\n", i, j, k, l);

    // Bitwise AND with multiple variables
    int m = 40;
    int n = 50;
    int o = 60;
    int p = m & n & o;
    printf("Bitwise AND of %d, %d and %d is %d\n", m, n, o, p);

    // Bitwise XOR with multiple variables
    int q = 70;
    int r = 80;
    int s = 90;
    int t = q ^ r ^ s;
    printf("Bitwise XOR of %d, %d and %d is %d\n", q, r, s, t);

    return 0;
}