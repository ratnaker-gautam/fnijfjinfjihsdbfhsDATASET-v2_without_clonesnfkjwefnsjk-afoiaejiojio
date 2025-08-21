//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define Fs 44100 // sampling frequency
#define Fc 1000 // cutoff frequency
#define T 1/Fs // sampling period
#define PI 3.14159265358979323846 // pi

int main()
{
    float x[N], y[N]; // input and output arrays
    float b[2], a[2]; // filter coefficients
    int i;

    // generate input signal
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2*PI*1000*i/Fs);
    }

    // design low-pass filter
    b[0] = 1;
    a[0] = -1;
    b[1] = 0;
    a[1] = 1;

    // apply filter to input signal
    for (i = 0; i < N; i++)
    {
        y[i] = 0;
        for (int j = 0; j < 2; j++)
        {
            y[i] += x[i-j]*b[j];
        }
        x[i] = y[i];
    }

    // write output signal to file
    FILE *fp;
    fp = fopen("output.txt", "w");
    for (i = 0; i < N; i++)
    {
        fprintf(fp, "%f\n", x[i]);
    }
    fclose(fp);

    return 0;
}