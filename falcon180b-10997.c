//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: realistic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define N 1024 // Length of signal
#define M 512 // Length of filter
#define PI 3.14159265358979323846 

int main()
{
    double x[N]; // Signal
    double y[N]; // Filtered signal
    double h[M]; // Filter coefficients

    // Generate signal
    for (int i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * i / N); // Sine wave
    }

    // Generate filter
    for (int i = 0; i < M; i++)
    {
        h[i] = 0.5 * (1 - cos(2 * PI * i / (M - 1))); // Low-pass filter
    }

    // Convolve signal and filter
    for (int i = 0; i < N; i++)
    {
        y[i] = 0;
        for (int j = 0; j < M; j++)
        {
            y[i] += x[i - j] * h[j];
        }
    }

    // Print results
    printf("Signal:\n");
    for (int i = 0; i < N; i++)
    {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Filter:\n");
    for (int i = 0; i < M; i++)
    {
        printf("%f ", h[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (int i = 0; i < N; i++)
    {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}