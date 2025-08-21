//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // Signal length
#define M 1000 // Impulse response length

int main()
{
    int i, j, k;
    double x[N], h[M], y[N], z[N];

    // Generate signal
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * M_PI * i / (N / 2));
    }

    // Generate impulse response
    for (i = 0; i < M; i++)
    {
        h[i] = sin(2 * M_PI * i / (M / 2));
    }

    // Convolution
    for (i = 0; i < N; i++)
    {
        y[i] = 0;
        for (j = 0; j < M; j++)
        {
            k = i - j;
            if (k >= 0 && k < N)
            {
                y[i] += x[k] * h[j];
            }
        }
    }

    // Zero-padding
    for (i = 0; i < M - 1; i++)
    {
        z[i] = y[i];
    }
    for (i = M - 1; i < N; i++)
    {
        z[i] = y[N - 1];
    }

    // Inverse FFT
    for (i = 0; i < N; i++)
    {
        x[i] = z[i];
    }
    for (i = 0; i < N / 2; i++)
    {
        for (j = 0; j < N; j++)
        {
            k = i;
            while (k < N / 2)
            {
                double t = x[k] * x[j] - x[k + N / 2] * x[j + N / 2];
                x[k] = x[k] + x[j + N / 2];
                x[j] = x[j] - t;
                k++;
            }
        }
    }

    // Output
    for (i = 0; i < N; i++)
    {
        printf("%.6f\n", x[i]);
    }

    return 0;
}