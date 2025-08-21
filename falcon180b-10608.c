//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main()
{
    // Define signal parameters
    int N = 1024; // Signal length
    double fs = 44100; // Sampling frequency
    double fc = 1000; // Cutoff frequency
    double T = 1.0 / fs; // Sampling period

    // Generate signal
    double t[N];
    for (int n = 0; n < N; n++)
    {
        t[n] = n * T;
    }
    double x[N];
    for (int n = 0; n < N; n++)
    {
        x[n] = sin(2 * M_PI * fc * t[n]) + 0.1 * sin(4 * M_PI * fc * t[n]);
    }

    // Apply low-pass filter
    double b[3] = {1, -2, 1};
    double a[3] = {1, -2, 1};
    double y[N];
    for (int n = 0; n < N; n++)
    {
        y[n] = 0;
        for (int m = 0; m < 3; m++)
        {
            y[n] += b[m] * x[(n - m + N) % N] - a[m] * y[(n - m + 1) % N];
        }
    }

    // Plot signal and filtered signal
    FILE *fp;
    fp = fopen("signal.dat", "w");
    for (int n = 0; n < N; n++)
    {
        fprintf(fp, "%f\n", t[n]);
        fprintf(fp, "%f\n", x[n]);
    }
    fclose(fp);

    fp = fopen("filtered.dat", "w");
    for (int n = 0; n < N; n++)
    {
        fprintf(fp, "%f\n", t[n]);
        fprintf(fp, "%f\n", y[n]);
    }
    fclose(fp);

    return 0;
}