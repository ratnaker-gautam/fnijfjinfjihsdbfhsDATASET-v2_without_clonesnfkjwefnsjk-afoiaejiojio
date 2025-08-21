//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define Fs 44100 // sampling frequency
#define PI 3.14159265358979323846

int main()
{
    double x[N], y[N]; // input and output signals
    double w[N]; // window function
    int i, n;
    
    // generate input signal
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2*PI*i/Fs) + 0.1*sin(4*PI*i/Fs);
    }
    
    // apply window function
    for (i = 0; i < N; i++)
    {
        w[i] = 0.5 - 0.5*cos(2*PI*i/N);
    }
    
    for (i = 0; i < N; i++)
    {
        x[i] *= w[i];
    }
    
    // apply Fourier transform
    for (i = 0; i < N/2; i++)
    {
        y[i] = 2.0*x[i]*cos(2*PI*i/N);
        y[N-i] = y[i];
    }
    
    // apply inverse Fourier transform
    for (i = 0; i < N; i++)
    {
        x[i] = (1.0/N)*y[i];
    }
    
    // write output signal to file
    FILE *fp = fopen("output.txt", "w");
    for (i = 0; i < N; i++)
    {
        fprintf(fp, "%f\n", x[i]);
    }
    fclose(fp);
    
    return 0;
}