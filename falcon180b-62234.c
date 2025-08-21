//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {
    // Define signal parameters
    int N = 512; // Signal length
    double fs = 44100; // Sampling frequency
    double fc = 1000; // Signal frequency

    // Generate signal
    double t[N]; // Time vector
    for (int n=0; n<N; n++) {
        t[n] = (double)n/fs;
    }
    double x[N]; // Signal vector
    for (int n=0; n<N; n++) {
        x[n] = sin(2*M_PI*fc*t[n]);
    }

    // Define filter parameters
    double cutoff = 0.5; // Cutoff frequency
    double ripple = 0.1; // Ripple in passband
    int filter_order = 6; // Filter order

    // Design filter coefficients
    double wc = 2*M_PI*cutoff/fs;
    double beta = sin(wc);
    double alpha = 1 - beta*ripple;
    double b[filter_order];
    double a[filter_order];
    b[0] = alpha;
    a[0] = 1;
    for (int n=1; n<filter_order; n++) {
        b[n] = beta*b[n-1] - a[n-1];
        a[n] = 1 - beta*a[n-1] - b[n];
    }

    // Apply filter to signal
    double y[N];
    for (int n=0; n<N; n++) {
        y[n] = 0;
        for (int m=0; m<filter_order; m++) {
            y[n] += b[m]*x[n-m] - a[m]*y[n-1-m];
        }
    }

    // Plot signal and filtered signal
    FILE *fp;
    fp = fopen("signal.txt", "w");
    for (int n=0; n<N; n++) {
        fprintf(fp, "%lf %lf\n", t[n], x[n]);
    }
    fclose(fp);

    fp = fopen("filtered.txt", "w");
    for (int n=0; n<N; n++) {
        fprintf(fp, "%lf %lf\n", t[n], y[n]);
    }
    fclose(fp);

    return 0;
}