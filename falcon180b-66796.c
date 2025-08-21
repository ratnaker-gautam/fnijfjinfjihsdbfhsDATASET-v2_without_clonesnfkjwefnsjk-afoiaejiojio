//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define PI 3.14159265358979323846

int main() {
    int n;
    double freq, t, dt;
    complex double *signal, *fft;

    // Initialize signal
    n = 1024;
    signal = (complex double *) malloc(n * sizeof(complex double));
    for (int i = 0; i < n; i++) {
        signal[i] = 0;
    }
    signal[0] = 1;

    // Generate signal
    freq = 100;
    t = 0;
    dt = 1 / (double) n;
    for (int i = 1; i < n; i++) {
        t += dt;
        signal[i] = 0.5 * sin(2 * PI * freq * t);
    }

    // Compute FFT
    fft = (complex double *) malloc(n * sizeof(complex double));
    for (int i = 0; i < n; i++) {
        fft[i] = 0;
    }
    for (int i = 0; i < n / 2; i++) {
        double angle = 2 * PI * i / n;
        fft[i] = signal[i] + signal[n - i - 1] * cos(angle) - signal[n - i - 1] * sin(angle);
    }
    for (int i = n / 2; i < n; i++) {
        double angle = 2 * PI * i / n;
        fft[i] = signal[i] + signal[n - i - 1] * cos(angle) + signal[n - i - 1] * sin(angle);
    }

    // Print FFT
    printf("FFT:\n");
    for (int i = 0; i < n / 2; i++) {
        printf("%d %.4f %.4fi\n", i, creal(fft[i]), cimag(fft[i]));
    }

    // Free memory
    free(signal);
    free(fft);

    return 0;
}