//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 100 // Number of samples
#define fs 1000 // Sampling frequency in Hz
#define fc 50 // Cutoff frequency in Hz
#define Ts (1.0/fs) // Sampling period in seconds

int main()
{
    double x[N]; // Input signal
    double y[N]; // Output signal
    double h[10]; // Impulse response of low-pass filter
    int i,j,k;

    // Generate input signal
    for (i=0; i<N; i++)
    {
        x[i] = sin(2*PI*50*i/fs) + 0.5*sin(2*PI*120*i/fs) + rand()%10;
    }

    // Design low-pass filter
    h[0] = 1;
    for (i=1; i<10; i++)
    {
        h[i] = 2*h[i-1]*cos(2*PI*fc*i/fs) - h[i-1];
    }

    // Convolve input signal with filter
    for (i=0; i<N; i++)
    {
        y[i] = 0;
        for (j=0; j<10; j++)
        {
            k = i - j + 1;
            if (k >= 0 && k < N)
            {
                y[i] += x[k]*h[j];
            }
        }
    }

    // Plot input and output signals
    printf("Input Signal:\n");
    for (i=0; i<N; i++)
    {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Output Signal:\n");
    for (i=0; i<N; i++)
    {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}