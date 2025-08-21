//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, k, n, m, t, x, y, z;
    double a, b, c, d, e, f, g, h, i1, i2, i3, j1, j2, j3, k1, k2, k3;
    time_t start, end;

    start = time(NULL);

    n = 100000;
    m = 200000;
    for (t = 0; t < 10; t++)
    {
        for (x = 0; x < n; x++)
        {
            for (y = 0; y < m; y++)
            {
                for (z = 0; z < 5; z++)
                {
                    a = 2.5 * x + 3.7 * y - 4.8 * z;
                    b = 5.2 * x - 6.3 * y + 7.4 * z;
                    c = 8.7 * x + 9.2 * y - 10.3 * z;
                    d = 11.6 * x - 12.7 * y + 13.8 * z;
                    e = 14.1 * x + 15.2 * y - 16.3 * z;
                    f = 17.4 * x - 18.5 * y + 19.6 * z;
                    g = 20.7 * x + 21.8 * y - 22.9 * z;
                    h = 23.2 * x - 24.3 * y + 25.4 * z;
                }
            }
        }
    }

    end = time(NULL);

    i1 = end - start;
    i2 = (double)i1 * n;
    i3 = (double)i2 * m;

    j1 = i1 * 1000;
    j2 = i2 * 1000;
    j3 = i3 * 1000;

    k1 = i1 * n * m;
    k2 = i2 * n * m;
    k3 = i3 * n * m;

    printf("Time taken for the program to complete: %.2lf seconds\n", i1);
    printf("Time taken for the program to complete: %.2lf milliseconds\n", j1);
    printf("Time taken for the program to complete: %.2lf microseconds\n", k1);
    printf("Number of iterations completed: %.2lf million iterations\n", i2);
    printf("Number of iterations completed: %.2lf million iterations\n", j2);
    printf("Number of iterations completed: %.2lf million iterations\n", k2);
    printf("Number of operations performed: %.2lf billion operations\n", i3);
    printf("Number of operations performed: %.2lf billion operations\n", j3);
    printf("Number of operations performed: %.2lf billion operations\n", k3);

    return 0;
}