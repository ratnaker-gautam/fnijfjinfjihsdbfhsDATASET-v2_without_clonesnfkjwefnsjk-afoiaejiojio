//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
 
#define N 1000
#define PI 3.14159265
 
int main()
{
    double x[N], y[N], f[N];
    int i, n;
    double dt, t, k, omega, A;
 
    // Sampling frequency
    dt = 0.001;
 
    // Time duration
    t = 1.0;
 
    // Frequency of the signal
    omega = 2*PI*50;
 
    // Amplitude of the signal
    A = 1.0;
 
    // Generate signal
    for (i=0; i<N; i++)
    {
        t = i*dt;
        x[i] = A*sin(omega*t);
    }
 
    // Low pass filter
    for (i=0; i<N; i++)
    {
        f[i] = x[i];
        for (n=1; n<i; n++)
        {
            f[i] += f[i-n]*cos(2*PI*n*i/N);
        }
        f[i] /= N;
    }
 
    // Plot the signal
    printf("Time\tSignal\n");
    for (i=0; i<N; i++)
    {
        printf("%f\t%f\n", i*dt, x[i]);
    }
    printf("\n");
 
    // Plot the filtered signal
    printf("Time\tFiltered Signal\n");
    for (i=0; i<N; i++)
    {
        printf("%f\t%f\n", i*dt, f[i]);
    }
    printf("\n");
 
    return 0;
}