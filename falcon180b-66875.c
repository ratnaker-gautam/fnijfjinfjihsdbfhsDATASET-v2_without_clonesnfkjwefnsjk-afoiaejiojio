//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000
#define fs 44100

int main(void)
{
    int i, j;
    double t, x[N], y[N], f[N], mag_f[N], p[N], q[N], mag_q[N];

    // Generate a sine wave
    for (i = 0; i < N; i++)
    {
        t = i / fs;
        x[i] = sin(2 * PI * 440 * t);
    }

    // Calculate FFT
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            if (i == j)
            {
                f[j] = x[j];
            }
            else if (i < j)
            {
                f[j] = x[j] + x[i];
            }
            else
            {
                f[j] = x[j] - x[i];
            }
        }
        for (j = 0; j < N; j++)
        {
            p[j] = f[j];
            q[j] = 0;
        }
        for (j = 0; j < N / 2; j++)
        {
            int k = N / 2;
            while (k > j + 1)
            {
                k--;
                double temp = p[k];
                p[k] = p[k] + q[j];
                q[j] = temp - p[k];
            }
        }
        for (j = 0; j < N; j++)
        {
            f[j] = p[j];
        }
    }

    // Calculate magnitude
    for (i = 0; i < N; i++)
    {
        mag_f[i] = sqrt(f[i] * f[i] + q[i] * q[i]);
    }

    // Print results
    printf("Time domain signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%f\n", x[i]);
    }

    printf("\nFrequency domain signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%f\n", f[i]);
    }

    printf("\nMagnitude of frequency domain signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%f\n", mag_f[i]);
    }

    return 0;
}