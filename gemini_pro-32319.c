//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char *argv[])
{
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int a[10000000];
    char b[10000000];
    float c[10000000];
    double d[10000000];
    long long e[10000000];
    unsigned long long f[10000000];
    long double g[10000000];

    for (i = 0; i < 10000000; i++)
    {
        a[i] = i;
        b[i] = 'a' + i;
        c[i] = 1.0 + i;
        d[i] = 2.0 + i;
        e[i] = 3LL + i;
        f[i] = 4ULL + i;
        g[i] = 5.0L + i;
    }

    for (i = 0; i < 10000000; i++)
    {
        for (j = 0; j < 10000000; j++)
        {
            for (k = 0; k < 10000000; k++)
            {
                for (l = 0; l < 10000000; l++)
                {
                    for (m = 0; m < 10000000; m++)
                    {
                        for (n = 0; n < 10000000; n++)
                        {
                            for (o = 0; o < 10000000; o++)
                            {
                                for (p = 0; p < 10000000; p++)
                                {
                                    for (q = 0; q < 10000000; q++)
                                    {
                                        for (r = 0; r < 10000000; r++)
                                        {
                                            for (s = 0; s < 10000000; s++)
                                            {
                                                for (t = 0; t < 10000000; t++)
                                                {
                                                    for (u = 0; u < 10000000; u++)
                                                    {
                                                        for (v = 0; v < 10000000; v++)
                                                        {
                                                            for (w = 0; w < 10000000; w++)
                                                            {
                                                                for (x = 0; x < 10000000; x++)
                                                                {
                                                                    for (y = 0; y < 10000000; y++)
                                                                    {
                                                                        for (z = 0; z < 10000000; z++)
                                                                        {
                                                                            if (a[i] + b[j] + c[k] + d[l] + e[m] + f[n] + g[o] + p + q + r + s + t + u + v + w + x + y + z == 0)
                                                                            {
                                                                                printf("%d\n", i);
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return 0;
}