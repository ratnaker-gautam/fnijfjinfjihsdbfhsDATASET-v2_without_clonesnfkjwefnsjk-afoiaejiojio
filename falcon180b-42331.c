//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define PI 3.14159265358979323846

int main()
{
    float x[N], y[N];
    float fc = 1000;
    float fs = Fs;
    float dt = 1.0 / fs;
    float t = 0.0;
    float wc = 2.0 * PI * fc / fs;
    float twopi = 2.0 * PI;
    int i;

    // Initialize the signal
    for (i = 0; i < N; i++)
    {
        x[i] = 0.0;
        y[i] = 0.0;
    }

    // Generate the signal
    for (i = 0; i < N; i++)
    {
        x[i] = sin(twopi * i / N);
    }

    // Apply the low-pass filter
    for (i = 0; i < N; i++)
    {
        y[i] = 0.0;
        for (int j = 0; j < i; j++)
        {
            y[i] += x[j] * exp(-2.0 * PI * wc * t * j);
        }
        y[i] += x[i] * exp(-2.0 * PI * wc * t * i);
        t += dt;
    }

    // Plot the input and output signals
    printf("Time\tInput Signal\tOutput Signal\n");
    for (i = 0; i < N; i++)
    {
        printf("%f\t%f\t%f\n", t, x[i], y[i]);
        t += dt;
    }

    return 0;
}