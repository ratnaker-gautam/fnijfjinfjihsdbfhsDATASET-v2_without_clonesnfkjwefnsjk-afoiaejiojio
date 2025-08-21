//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 512
#define FS 44100
#define PI 3.14159265358979323846

void FFT(double x[], int n)
{
    int m, p, q, k, l;
    double w, wk, wr, theta;
    double *even, *odd;

    even = (double *)malloc(n * sizeof(double));
    odd = (double *)malloc(n * sizeof(double));

    for (k = 0; k < n; k++)
    {
        even[k] = x[k];
        odd[k] = 0;
    }

    for (m = 1; m < n; m *= 2)
    {
        for (k = 0; k < n; k += 2 * m)
        {
            p = k;
            q = k + m / 2;
            wk = PI / m;
            w = cos(wk);
            wr = sin(wk);
            theta = -2 * wk * p;

            for (l = 0; l < m / 2; l++)
            {
                even[p] += even[q] * w;
                odd[p] += odd[q] * wr;
                even[q] += even[p] * wr;
                odd[q] += odd[p] * w;
                p++;
                q++;
            }
        }
    }

    for (k = 0; k < n; k++)
    {
        x[k] = even[k] + odd[k] * 1i;
    }

    free(even);
    free(odd);
}

int main()
{
    int i;
    double x[N];

    for (i = 0; i < N; i++)
    {
        x[i] = 0;
    }

    x[0] = 1;

    FFT(x, N);

    for (i = 0; i < N / 2; i++)
    {
        printf("%d %f %f\n", i, creal(x[i]), cimag(x[i]));
    }

    return 0;
}