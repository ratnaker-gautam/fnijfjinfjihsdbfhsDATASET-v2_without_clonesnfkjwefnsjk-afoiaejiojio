//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Number of samples
#define Fs 44100 // Sampling frequency
#define PI 3.14159265358979323846

int main()
{
    double x[N], y[N], window[N]; // Declare arrays for data and window function
    int i, j;
    double sum = 0; // Initialize sum variable to zero

    // Initialize window function with Hanning window
    for (i = 0; i < N; i++)
    {
        window[i] = 0.5 - 0.5 * cos(2 * PI * i / (N - 1));
    }

    // Generate a sine wave signal
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * 440 * i / Fs); // 440 Hz sine wave
    }

    // Apply window function to signal
    for (i = 0; i < N; i++)
    {
        y[i] = x[i] * window[i];
    }

    // Compute Fourier transform of signal
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            sum += y[i] * cos(2 * PI * i * j / N) + y[j] * cos(2 * PI * i * j / N);
        }
    }

    // Compute magnitude of Fourier transform
    for (i = 0; i < N; i++)
    {
        y[i] = sqrt(y[i] * y[i] + y[i + N / 2] * y[i + N / 2]);
    }

    // Print magnitude spectrum
    for (i = 0; i < N / 2; i++)
    {
        printf("%d %.4f\n", i, y[i]);
    }

    return 0;
}