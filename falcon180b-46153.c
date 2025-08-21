//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 512
#define PI 3.14159265358979323846

int main()
{
    int i, n;
    float x[N], y[N], h[N];
    complex float X[N], Y[N], H[N];

    // Create a low-pass filter with a cutoff frequency of 100 Hz
    for (i = 0; i < N; i++)
    {
        h[i] = sin(2 * PI * 100 * i / (float)N) / (2 * PI * 100);
    }

    // Generate a sine wave with a frequency of 500 Hz
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * 500 * i / (float)N);
    }

    // Apply the filter to the input signal
    for (i = 0; i < N; i++)
    {
        X[i] = 0;
        Y[i] = 0;
        for (n = 0; n < N; n++)
        {
            X[i] += h[n] * x[(i - n + N) % N];
            Y[i] += h[n] * y[(i - n + N) % N];
        }
        x[i] = X[i];
        y[i] = Y[i];
    }

    // Plot the input and output signals
    FILE *fp;
    fp = fopen("input_signal.txt", "w");
    for (i = 0; i < N; i++)
    {
        fprintf(fp, "%f\n", x[i]);
    }
    fclose(fp);

    fp = fopen("output_signal.txt", "w");
    for (i = 0; i < N; i++)
    {
        fprintf(fp, "%f\n", y[i]);
    }
    fclose(fp);

    return 0;
}