//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {

    int N = 100; // Number of samples
    double fs = 1000; // Sample rate in Hz
    double fc = 50; // Cutoff frequency in Hz
    double t = 1/fs; // Time step
    double dt = t/N; // Time step for each sample

    double *x = (double *) malloc(N * sizeof(double)); // Time-domain signal
    double *y = (double *) malloc(N * sizeof(double)); // Frequency-domain signal
    double *b = (double *) malloc(N * sizeof(double)); // Filter coefficients
    double *a = (double *) malloc(N * sizeof(double)); // Filter coefficients

    // Generate time-domain signal
    for (int n = 0; n < N; n++) {
        x[n] = sin(2*M_PI*fc*n*dt);
    }

    // Design low-pass filter
    for (int n = 0; n < N; n++) {
        b[n] = 2*sin(M_PI*fc*n*dt)/(M_PI*fc*dt);
        a[n] = 1 - b[n]*b[n];
    }

    // Apply low-pass filter
    for (int n = 0; n < N; n++) {
        y[n] = 0;
        for (int k = 0; k < N; k++) {
            y[n] += x[k]*b[k]*exp(-1j*2*M_PI*k*n/N);
        }
    }

    // Plot frequency response
    FILE *fp = fopen("freq_resp.txt", "w");
    for (int n = 0; n < N; n++) {
        fprintf(fp, "%f %f\n", n*fs/N, 20*log10(abs(y[n])));
    }
    fclose(fp);

    // Plot time-domain signal and filtered signal
    FILE *fp2 = fopen("signal.txt", "w");
    for (int n = 0; n < N; n++) {
        fprintf(fp2, "%f %f\n", n*dt, x[n]);
        fprintf(fp2, "%f %f\n", n*dt, y[n]);
    }
    fclose(fp2);

    free(x);
    free(y);
    free(b);
    free(a);

    return 0;

}