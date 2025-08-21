//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.14159265358979323846
#define TWOPI 6.28318530717958647692

int main()
{
    int i, n;
    float x[N], y[N], xf[N], yf[N], xf_hat[N], yf_hat[N];
    float h[N];
    float h_hat[N];
    float x_hat[N], y_hat[N];
    float alpha;

    // Generate a low-pass filter
    for (i = 0; i < N; i++)
    {
        h[i] = sin(TWOPI * i / N) / (TWOPI * i / N);
    }

    // Apply the filter to a sine wave
    for (i = 0; i < N; i++)
    {
        x[i] = sin(TWOPI * i / N);
    }

    for (i = 0; i < N; i++)
    {
        x_hat[i] = 0;
        y_hat[i] = 0;
    }

    for (i = 0; i < N; i++)
    {
        xf_hat[i] = h[i] * xf_hat[i-1] + x[i] - h[i] * yf_hat[i-1];
        yf_hat[i] = h[i] * yf_hat[i-1] + xf_hat[i-1];
        xf[i] = xf_hat[i];
        yf[i] = yf_hat[i];
    }

    // Plot the original signal and the filtered signal
    for (i = 0; i < N; i++)
    {
        printf("%f %f\n", x[i], xf[i]);
    }

    return 0;
}