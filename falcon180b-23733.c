//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024   // Signal length
#define Fs 44100 // Sampling frequency

// Signal generation function
void generate_signal(double* signal) {
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * M_PI * i / (N / 4));
    }
}

// FFT function
void fft(double* signal, double* fft_result) {
    int n = N / 2;
    int logn = log2(N);
    double twiddle[n];
    for (int k = 0; k < n; k++) {
        twiddle[k] = exp(-2 * M_PI * k * (double)k / N);
    }

    for (int i = 0; i < N; i++) {
        fft_result[i] = 0;
    }

    for (int i = 0; i < N; i++) {
        for (int k = 0; k < n; k++) {
            fft_result[k] += signal[i] * twiddle[k];
        }
    }
}

// Main function
int main() {
    double signal[N];
    double fft_result[N / 2];

    // Signal generation
    generate_signal(signal);

    // FFT computation
    fft(signal, fft_result);

    // FFT result printing
    printf("FFT result:\n");
    for (int i = 0; i < N / 2; i++) {
        printf("%f ", fft_result[i]);
    }

    return 0;
}