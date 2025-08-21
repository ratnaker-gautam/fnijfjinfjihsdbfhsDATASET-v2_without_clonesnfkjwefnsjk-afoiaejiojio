//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define N 1024

void FFT(int n, double x[], double y[], int flag)
{
    int i, j, k, l;
    double theta, w, w_r, w_i, t_r, t_i;
    double *v = malloc(n * sizeof(double));
    double *u = malloc(n * sizeof(double));

    for (i = 0; i < n; i++)
    {
        v[i] = x[i];
        u[i] = 0.0;
    }

    for (l = 1; l < n; l *= 2)
    {
        theta = PI / l;
        w_r = cos(theta);
        w_i = sin(theta);

        for (i = 0; i < n; i += 2 * l)
        {
            for (j = 0; j < l; j++)
            {
                t_r = w_r * v[i + j] - w_i * v[i + j + l];
                t_i = w_r * v[i + j + l] + w_i * v[i + j];

                v[i + j] = t_r;
                v[i + j + l] = t_i;
            }
        }
    }

    if (flag == -1)
    {
        for (i = 0; i < n; i++)
        {
            x[i] = v[i];
        }
    }
    else
    {
        for (i = 0; i < n; i++)
        {
            y[i] = v[i];
        }
    }

    free(v);
    free(u);
}

int main()
{
    int i, n;
    double x[N], y[N];
    double freq, t;

    // Generate a sine wave with frequency 100 Hz
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * 100 * i / N);
    }

    // Perform FFT on the signal
    FFT(N, x, y, 1);

    // Print the frequency spectrum
    for (i = 0; i < N / 2; i++)
    {
        freq = i * (N / 2) / N;
        t = (double)i / N * (double)N / 100.0;
        printf("%d Hz : %f\n", freq, abs(y[i]));
    }

    return 0;
}