//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Complex number multiplication
complex double cmul(complex double a, complex double b) {
    return creal(a) * creal(b) - cimag(a) * cimag(b) + I * (creal(a) * cimag(b) + cimag(a) * creal(b));
}

// Fast Fourier Transform (FFT)
void fft(complex double *x, int n) {
    if (n == 1) return;
    complex double wn = cexp(-2 * M_PI * I / n);
    complex double w = 1;
    for (int i = 0; i < n / 2; i++) {
        complex double temp = x[i];
        x[i] = cmul(temp, w);
        x[i + n / 2] = cmul(temp, conj(w));
        w = cmul(w, wn);
    }
    fft(x, n / 2);
    fft(x + n / 2, n / 2);
}

// Inverse Fast Fourier Transform (IFFT)
void ifft(complex double *x, int n) {
    fft(x, n);
    for (int i = 0; i < n; i++) {
        x[i] = conj(x[i]) / n;
    }
}

// Low-pass filter
void lowpass(complex double *x, int n, double cutoff) {
    for (int i = 0; i < n; i++) {
        if (cabs(x[i]) < cutoff) x[i] = 0;
    }
}

// High-pass filter
void highpass(complex double *x, int n, double cutoff) {
    for (int i = 0; i < n; i++) {
        if (cabs(x[i]) > cutoff) x[i] = 0;
    }
}

// Band-pass filter
void bandpass(complex double *x, int n, double low, double high) {
    for (int i = 0; i < n; i++) {
        if (cabs(x[i]) < low || cabs(x[i]) > high) x[i] = 0;
    }
}

// Main function
int main() {
    int n = 1024;
    complex double *x = malloc(n * sizeof(complex double));

    // Generate a signal
    for (int i = 0; i < n; i++) {
        x[i] = cexp(2 * M_PI * I * i / n);
    }

    // Apply FFT
    fft(x, n);

    // Filter the signal
    lowpass(x, n, 0.5);
    // highpass(x, n, 0.5);
    // bandpass(x, n, 0.25, 0.75);

    // Apply IFFT
    ifft(x, n);

    // Plot the filtered signal
    for (int i = 0; i < n; i++) {
        printf("%f\n", creal(x[i]));
    }

    return 0;
}