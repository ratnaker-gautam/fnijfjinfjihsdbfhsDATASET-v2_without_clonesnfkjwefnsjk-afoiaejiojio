//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define M 1000000
#define N 1000
#define P 100

int main() {
    int i, j, k, l, m, n, p;
    long long a, b, c, d, e, f, g, h, i1, i2, j1, j2, k1, k2, l1, l2, m1, m2;
    double s1, s2, t1, t2, u1, u2, v1, v2, w1, w2, x1, x2, y1, y2, z1, z2;

    // Generate random numbers
    srand(time(NULL));
    for (i = 0; i < M; i++) {
        a = (rand() % 1000) + 1;
        b = (rand() % 1000) + 1;
        c = (rand() % 1000) + 1;
        d = (rand() % 1000) + 1;
        e = (rand() % 1000) + 1;
        f = (rand() % 1000) + 1;
        g = (rand() % 1000) + 1;
        h = (rand() % 1000) + 1;
        i1 = (rand() % 1000) + 1;
        i2 = (rand() % 1000) + 1;
        j1 = (rand() % 1000) + 1;
        j2 = (rand() % 1000) + 1;
        k1 = (rand() % 1000) + 1;
        k2 = (rand() % 1000) + 1;
        l1 = (rand() % 1000) + 1;
        l2 = (rand() % 1000) + 1;
        m1 = (rand() % 1000) + 1;
        m2 = (rand() % 1000) + 1;

        // Calculate expressions
        s1 = a + b;
        s2 = c + d;
        t1 = e + f;
        t2 = g + h;
        u1 = i1 + j1;
        u2 = i2 + j2;
        v1 = k1 + l1;
        v2 = k2 + l2;
        w1 = m1 + n;
        w2 = m2 + n;
        x1 = s1 + t1;
        x2 = s2 + t2;
        y1 = u1 + v1;
        y2 = u2 + v2;
        z1 = w1 + x1;
        z2 = w2 + x2;

        // Print results
        printf("(a + b) + (c + d) = %lld + %lld = %lld\n", a, b, c, d, z1);
        printf("(e + f) + (g + h) = %lld + %lld = %lld\n", e, f, g, h, z2);
        printf("(i1 + j1) + (i2 + j2) = %d + %d = %d\n", i1, j1, i2, j2, u1);
        printf("(k1 + l1) + (k2 + l2) = %d + %d = %d\n", k1, l1, k2, l2, v1);
        printf("(m1 + n) + (m2 + n) = %d + %d = %d\n", m1, n, m2, n, w1);
    }

    return 0;
}