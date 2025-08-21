//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0]))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main() {
    int n, i, j, k, l;
    int a[1000];
    int b[1000];
    int c[1000];
    int d[1000];
    int e[1000];
    int f[1000];
    int g[1000];
    int h[1000];
    int t[1000];
    int u[1000];
    int v[1000];
    int w[1000];
    int x[1000];
    int y[1000];
    int z[1000];

    memset(a, 0, sizeof(a));
    memset(b, 0, sizeof(b));
    memset(c, 0, sizeof(c));
    memset(d, 0, sizeof(d));
    memset(e, 0, sizeof(e));
    memset(f, 0, sizeof(f));
    memset(g, 0, sizeof(g));
    memset(h, 0, sizeof(h));
    memset(t, 0, sizeof(t));
    memset(u, 0, sizeof(u));
    memset(v, 0, sizeof(v));
    memset(w, 0, sizeof(w));
    memset(x, 0, sizeof(x));
    memset(y, 0, sizeof(y));
    memset(z, 0, sizeof(z));

    a[0] = 0;
    a[1] = 1;
    b[0] = 1;
    b[1] = 1;
    c[0] = 1;
    c[1] = 2;
    d[0] = 2;
    d[1] = 3;
    e[0] = 3;
    e[1] = 5;
    f[0] = 5;
    f[1] = 8;
    g[0] = 8;
    g[1] = 13;
    h[0] = 13;
    h[1] = 21;
    t[0] = 21;
    t[1] = 34;
    u[0] = 34;
    u[1] = 55;
    v[0] = 55;
    v[1] = 89;
    w[0] = 89;
    w[1] = 144;
    x[0] = 144;
    x[1] = 233;
    y[0] = 233;
    y[1] = 377;
    z[0] = 377;
    z[1] = 610;

    for (i = 2; i < 1000; i++) {
        a[i] = a[i - 1] + a[i - 2];
        b[i] = b[i - 1] + b[i - 2];
        c[i] = c[i - 1] + c[i - 2];
        d[i] = d[i - 1] + d[i - 2];
        e[i] = e[i - 1] + e[i - 2];
        f[i] = f[i - 1] + f[i - 2];
        g[i] = g[i - 1] + g[i - 2];
        h[i] = h[i - 1] + h[i - 2];
        t[i] = t[i - 1] + t[i - 2];
        u[i] = u[i - 1] + u[i - 2];
        v[i] = v[i - 1] + v[i - 2];
        w[i] = w[i - 1] + w[i - 2];
        x[i] = x[i - 1] + x[i - 2];
        y[i] = y[i - 1] + y[i - 2];
        z[i] = z[i - 1] + z[i - 2];
    }

    while (true) {
        printf("Enter a number (0 to exit): ");
        scanf("%d", &n);

        if (n == 0) {
            break;
        }

        for (i = 0; i < n; i++) {
            printf("%d ", a[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", b[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", c[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", d[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", e[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", f[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", g[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", h[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", t[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", u[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", v[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", w[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", x[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", y[i]);
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            printf("%d ", z[i]);
        }
        printf("\n");
    }

    return 0;
}