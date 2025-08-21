//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1024

int main()
{
    double x[N], y[N], window[N];
    int i, j;

    // Generate a sine wave with frequency = 100 Hz
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * 100 * i / N);
    }

    // Apply a window function to the sine wave
    for (i = 0; i < N; i++)
    {
        window[i] = 0.5 - 0.5 * cos(2 * PI * i / N);
    }

    // Multiply the sine wave by the window function
    for (i = 0; i < N; i++)
    {
        y[i] = x[i] * window[i];
    }

    // Compute the FFT of the windowed sine wave
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            if (i == j)
            {
                x[j] = 0;
            }
            else if (i < j)
            {
                x[j] = x[j] - (2 * x[i] * cos(2 * PI * i * j / N));
            }
            else
            {
                x[j] = x[j] + (2 * x[i] * cos(2 * PI * i * j / N));
            }
        }
    }

    // Compute the magnitude of the FFT
    for (i = 0; i < N; i++)
    {
        x[i] = sqrt(x[i] * x[i] + y[i] * y[i]);
    }

    // Print the magnitude of the FFT
    for (i = 0; i < N; i++)
    {
        printf("%f\n", x[i]);
    }

    return 0;
}