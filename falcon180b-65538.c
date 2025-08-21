//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

int main() {
    int a = 0x7F;
    int b = 0x80;
    int c = a | b;
    printf("%d | %d = %d\n", a, b, c);

    int d = 0b10101010;
    int e = 0b00001010;
    int f = d ^ e;
    printf("%d ^ %d = %d\n", d, e, f);

    int g = 0b11001100;
    int h = 0b00110011;
    int i = g & h;
    printf("%d & %d = %d\n", g, h, i);

    int j = 0b11001100;
    int k = 0b00110011;
    int l = j ^ k;
    printf("%d ^ %d = %d\n", j, k, l);

    int m = 0b11001100;
    int n = 0b00110011;
    int o = ~(m | n);
    printf("%d | %d = %d\n", m, n, o);

    int p = 0x7F;
    int q = 0x80;
    int r = p << 1;
    printf("%d << 1 = %d\n", p, r);

    int s = 0x80;
    int t = s >> 1;
    printf("%d >> 1 = %d\n", s, t);

    int u = 0b10101010;
    int v = 0b00001010;
    int w = (u & ~v) | (v & ~u);
    printf("%d & ~%d | %d & ~%d = %d\n", u, v, v, u, w);

    int x = 0b11001100;
    int y = 0b00110011;
    int z = (x & y) | (x ^ y);
    printf("%d & %d | %d ^ %d = %d\n", x, y, x, y, z);

    return 0;
}