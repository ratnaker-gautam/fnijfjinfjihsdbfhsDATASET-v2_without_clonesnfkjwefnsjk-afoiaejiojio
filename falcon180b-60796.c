//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 256 //number of samples
#define FS 44100 //sampling frequency

int main()
{
    int i;
    float x[N], y[N]; //input and output arrays
    float h[N]; //impulse response array
    float sum; //accumulator for convolution
    
    //generate input signal
    for(i=0; i<N; i++)
    {
        x[i] = sin(2*PI*i/N);
    }
    
    //design low-pass filter
    for(i=0; i<N; i++)
    {
        h[i] = 0.5 - 0.5*cos(2*PI*i/N);
    }
    
    //convolve input signal with filter
    for(i=0; i<N; i++)
    {
        sum = 0;
        for(int j=0; j<N; j++)
        {
            sum += x[j]*h[i-j-1];
        }
        y[i] = sum;
    }
    
    //print results
    printf("Input Signal:\n");
    for(i=0; i<N; i++)
    {
        printf("%f\t", x[i]);
    }
    printf("\n");
    
    printf("Output Signal:\n");
    for(i=0; i<N; i++)
    {
        printf("%f\t", y[i]);
    }
    printf("\n");
    
    return 0;
}