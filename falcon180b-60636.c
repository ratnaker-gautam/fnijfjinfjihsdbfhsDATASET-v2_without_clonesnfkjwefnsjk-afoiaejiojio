//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024 // number of samples
#define fs 44100 // sampling frequency
#define pi 3.14159265359 // value of pi
#define twopi 2*pi // 2*pi value

int main()
{
    double x[N]; // input signal
    double y[N]; // output signal
    double freq; // frequency of the sine wave
    double amp; // amplitude of the sine wave
    int i; // loop variable
    
    // generate a sine wave with frequency of 440 Hz and amplitude of 0.5
    freq = 440;
    amp = 0.5;
    for(i=0; i<N; i++)
    {
        x[i] = amp*sin(2*pi*freq*i/fs);
    }
    
    // apply a low-pass filter with cutoff frequency of 1000 Hz
    for(i=0; i<N; i++)
    {
        y[i] = 0;
        for(int j=0; j<N; j++)
        {
            y[i] += x[j]*exp(-2*pi*i*j/N);
        }
    }
    
    // display the input and output signals
    printf("Input Signal:\n");
    for(i=0; i<N; i++)
    {
        printf("%lf ", x[i]);
    }
    
    printf("\nOutput Signal:\n");
    for(i=0; i<N; i++)
    {
        printf("%lf ", y[i]);
    }
    
    return 0;
}