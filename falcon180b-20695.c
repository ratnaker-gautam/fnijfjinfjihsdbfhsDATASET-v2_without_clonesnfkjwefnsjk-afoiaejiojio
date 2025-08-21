//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100 // number of samples

// function to calculate FFT
void fft(double x[], int n) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                x[i] = 1;
            } else {
                x[i] = 0;
            }
        }
    }
    for (k = 1; k < n; k++) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                x[i] += x[j] * cos(2 * M_PI * i * j / n);
            }
        }
    }
}

// function to calculate power spectral density
void psd(double x[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += x[i] * x[i];
    }
    printf("Power spectral density: %lf\n", sum / N);
}

// main function
int main() {
    double x[N]; // input signal
    double y[N]; // FFT of input signal
    double psd_x[N]; // power spectral density of input signal

    // generate input signal
    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / N);
    }

    // perform FFT
    fft(x, N);

    // calculate power spectral density
    psd(x, N);

    // perform inverse FFT
    for (int i = 0; i < N; i++) {
        y[i] = x[i] / N;
    }
    fft(y, N);

    // calculate power spectral density of reconstructed signal
    psd(y, N);

    return 0;
}