//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, j, k, l, r, b, a[100], e[100], f[100], g[100], h[100], m[100];
    n = rand() % 10 + 1;
    for (i = 0; i < n; i++)
    {
        a[i] = rand() % 10 + 1;
    }
    for (i = 0; i < n; i++)
    {
        e[i] = a[i] * 2;
    }
    for (i = 0; i < n; i++)
    {
        f[i] = e[i] / 2;
    }
    g[0] = a[0];
    for (i = 1; i < n; i++)
    {
        g[i] = g[i - 1] + a[i];
    }
    h[0] = e[0];
    for (i = 1; i < n; i++)
    {
        h[i] = h[i - 1] - e[i];
    }
    m[0] = a[0];
    for (i = 1; i < n; i++)
    {
        m[i] = m[i - 1] * 2;
    }
    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", e[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", f[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", g[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", h[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%d ", m[i]);
    }
    printf("\n");
    return 0;
}