//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846
#define FS 44100

int main()
{
    double x[N], y[N];
    for (int i=0; i<N; i++)
    {
        x[i] = sin(2*PI*i/N);
        y[i] = 0;
    }

    // Apply a low-pass filter
    double b[3] = {1, -1, 1};
    double a[3] = {1, -1, 0.5};
    double x_filtered[N];
    for (int n=0; n<N; n++)
    {
        double y_n = 0;
        for (int k=0; k<3; k++)
        {
            y_n += b[k]*x[(n-k+N)%N];
        }
        x_filtered[n] = y_n;
    }

    // Compute the power spectral density
    double f[N/2];
    for (int k=0; k<N/2; k++)
    {
        f[k] = k*FS/N;
    }
    double X[N/2], Y[N/2];
    for (int k=0; k<N/2; k++)
    {
        double sum = 0;
        for (int n=0; n<N; n++)
        {
            sum += x_filtered[n]*cos(2*PI*f[k]*n/FS);
        }
        X[k] = 2*sum;
    }
    for (int k=0; k<N/2; k++)
    {
        double sum = 0;
        for (int n=0; n<N; n++)
        {
            sum += x_filtered[n]*sin(2*PI*f[k]*n/FS);
        }
        Y[k] = 2*sum;
    }

    // Plot the results
    FILE *fp;
    fp = fopen("output.txt", "w");
    fprintf(fp, "Frequency (Hz)\tPower Spectral Density (dB)\n");
    for (int k=0; k<N/2; k++)
    {
        fprintf(fp, "%f\t%f\n", f[k], 10*log10(X[k]*X[k] + Y[k]*Y[k]));
    }
    fclose(fp);

    return 0;
}