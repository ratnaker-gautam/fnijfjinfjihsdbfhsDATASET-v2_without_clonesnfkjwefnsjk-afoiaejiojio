//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 8  // Number of points for FFT

void fft(complex double *x, int n) {
    if (n <= 1) return;

    // Divide
    complex double *even = malloc(n / 2 * sizeof(complex double));
    complex double *odd = malloc(n / 2 * sizeof(complex double));
    for (int i = 0; i < n / 2; i++) {
        even[i] = x[i * 2];
        odd[i] = x[i * 2 + 1];
    }

    // Conquer
    fft(even, n / 2);
    fft(odd, n / 2);

    // Combine
    for (int k = 0; k < n / 2; k++) {
        complex double t = cexp(-2.0 * I * M_PI * k / n) * odd[k];
        x[k] = even[k] + t;
        x[k + n / 2] = even[k] - t;
    }
    
    free(even);
    free(odd);
}

int main() {
    // Sample input data (complex numbers)
    complex double x[N];
    
    // Generating a sample waveform as input
    for (int i = 0; i < N; i++) {
        x[i] = cos(2 * M_PI * i / N) + I * sin(2 * M_PI * i / N); // Sample complex waveform
    }

    printf("Input data:\n");
    for (int i = 0; i < N; i++) {
        printf("x[%d] = %.2f + %.2fi\n", i, creal(x[i]), cimag(x[i]));
    }

    // Perform FFT
    fft(x, N);

    printf("\nFFT output:\n");
    for (int i = 0; i < N; i++) {
        printf("X[%d] = %.2f + %.2fi\n", i, creal(x[i]), cimag(x[i]));
    }

    return 0;
}