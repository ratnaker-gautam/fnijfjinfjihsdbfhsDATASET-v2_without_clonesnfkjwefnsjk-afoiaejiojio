//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 1024
#define FREQUENCY 50  // Frequency of the sine wave
#define NUM_SAMPLES 1024

void generateSineWave(double *buffer, int num_samples, double frequency) {
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = sin(2 * M_PI * frequency * i / SAMPLE_RATE);
    }
}

void fft(complex double *x, int N) {
    if (N <= 1) return;

    // Split into even and odd parts
    complex double even[N/2];
    complex double odd[N/2];

    for (int i = 0; i < N / 2; i++) {
        even[i] = x[i * 2];
        odd[i] = x[i * 2 + 1];
    }

    // Recursive FFT
    fft(even, N / 2);
    fft(odd, N / 2);

    for (int k = 0; k < N / 2; k++) {
        complex double t = cexp(-2.0 * I * M_PI * k / N) * odd[k];
        x[k] = even[k] + t;
        x[k + N / 2] = even[k] - t;
    }
}

int main() {
    // Step 1: Generate a sine wave
    double signal[NUM_SAMPLES];
    generateSineWave(signal, NUM_SAMPLES, FREQUENCY);

    // Step 2: Prepare for FFT
    complex double complex_signal[NUM_SAMPLES];
    for (int i = 0; i < NUM_SAMPLES; i++) {
        complex_signal[i] = signal[i];  // Convert real to complex
    }

    // Step 3: Execute FFT
    fft(complex_signal, NUM_SAMPLES);

    // Step 4: Display the results
    printf("Frequency Spectrum:\n");
    for (int i = 0; i < NUM_SAMPLES / 2; i++) {
        double amplitude = cabs(complex_signal[i]);
        printf("Bin %d: Amplitude = %f\n", i, amplitude);
    }

    return 0;
}