//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1024
#define FS 44100

int main()
{
    double t[N], x[N], y[N], f[N], w[N];
    int i, j, n;
    double dt, df, twopi;

    // Initialize time array
    dt = 1.0 / FS;
    for(i = 0; i < N; i++)
    {
        t[i] = i * dt;
    }

    // Initialize signal
    for(i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * 440 * t[i]);
    }

    // Compute window function
    twopi = 2 * PI;
    for(i = 0; i < N; i++)
    {
        w[i] = 0.5 * (1 - cos(twopi * i / N));
    }

    // Apply window function
    for(i = 0; i < N; i++)
    {
        x[i] *= w[i];
    }

    // Compute DFT
    for(n = 0; n < N; n++)
    {
        for(i = 0; i < N; i++)
        {
            f[i] = 0;
            for(j = 0; j < N; j++)
            {
                f[i] += x[j] * cos(2 * PI * i * j / N);
            }
        }
        for(i = 0; i < N; i++)
        {
            y[i] = f[i];
        }
    }

    // Compute frequency axis
    df = FS / N;
    for(i = 0; i < N; i++)
    {
        f[i] = i * df;
    }

    // Plot results
    for(i = 0; i < N; i++)
    {
        printf("%f %f\n", f[i], y[i]);
    }

    return 0;
}