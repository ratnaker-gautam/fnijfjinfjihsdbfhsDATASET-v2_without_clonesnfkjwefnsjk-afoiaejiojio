//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to compute the FFT of a signal using recursion
void FFT(double *signal, int N) {
    // Base case
    if (N == 1) {
        return;
    }

    // Compute the FFT of the first half of the signal
    FFT(signal, N/2);

    // Compute the FFT of the second half of the signal
    FFT(signal + N/2, N/2);

    // Combine the results
    for (int i = 0; i < N/2; i++) {
        double even_real = signal[i];
        double odd_imag = signal[i+N/2];
        double even_imag = signal[i+N/2];
        double odd_real = signal[i];
        signal[i] = even_real + odd_imag;
        signal[i+N/2] = even_imag - odd_real;
    }
}

// Function to window a signal using the Hanning window
void windowing(double *signal, int N) {
    // Compute the window coefficients
    double alpha = 0.5;
    double w[N];
    for (int i = 0; i < N; i++) {
        w[i] = 0.5 - 0.5*cos(2*M_PI*i/(N-1));
    }

    // Apply the window
    for (int i = 0; i < N; i++) {
        signal[i] *= w[i];
    }
}

// Function to compute the power spectrum of a signal using the FFT
void power_spectrum(double *signal, int N) {
    // Window the signal
    windowing(signal, N);

    // Compute the FFT
    FFT(signal, N);

    // Compute the power spectrum
    for (int i = 0; i < N/2; i++) {
        signal[i] *= signal[i];
    }
}

int main() {
    // Generate a signal
    double signal[100];
    for (int i = 0; i < 100; i++) {
        signal[i] = sin(2*M_PI*i/(100-1));
    }

    // Compute the power spectrum of the signal
    power_spectrum(signal, 100);

    // Print the power spectrum
    for (int i = 0; i < 50; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");

    return 0;
}