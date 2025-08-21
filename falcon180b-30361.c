//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Number of samples
#define FS 44100 // Sampling frequency
#define F_CUTOFF 8000 // Cutoff frequency
#define PI 3.14159265358979323846

int main()
{
    double x[N], y[N]; // Input and output arrays
    double b[3], a[3]; // Filter coefficients
    int i;

    // Generate input signal
    for(i=0; i<N; i++)
    {
        x[i] = sin(2*PI*i/FS);
    }

    // Design low-pass filter
    b[0] = 1.0;
    b[1] = 2.0;
    b[2] = 1.0;
    a[0] = 1.0;
    a[1] = -2.0*cos(2*PI*F_CUTOFF/FS);
    a[2] = 1.0;

    // Apply filter
    for(i=0; i<N; i++)
    {
        y[i] = 0.0;
        for(int j=0; j<3; j++)
        {
            y[i] += b[j]*x[(i-j+N)%N];
        }
        x[(i+1)%N] = y[i];
    }

    // Write output to file
    FILE *fp;
    fp = fopen("output.txt", "w");
    for(i=0; i<N; i++)
    {
        fprintf(fp, "%f\n", x[i]);
    }
    fclose(fp);

    return 0;
}