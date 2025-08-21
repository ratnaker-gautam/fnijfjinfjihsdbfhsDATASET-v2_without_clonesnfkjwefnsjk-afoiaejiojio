//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define TWO_PI 6.283185307179586

// Function to generate a sine wave
void generate_sine_wave(double* wave, int length) {
    for (int i = 0; i < length; i++) {
        wave[i] = sin(TWO_PI * i / N);
    }
}

// Function to perform FFT on the input wave
void fft(double* wave, int length) {
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < length; j++) {
            double real = 0.0;
            double imag = 0.0;
            for (int k = 0; k < length; k++) {
                real += wave[k] * cos(TWO_PI * i * k / length);
                imag -= wave[k] * sin(TWO_PI * j * k / length);
            }
            wave[i] = real;
            wave[j] = imag;
        }
    }
}

// Function to print the frequency spectrum
void print_spectrum(double* wave, int length) {
    for (int i = 0; i < length / 2; i++) {
        printf("%.2f ", wave[i] / length);
    }
}

int main() {
    double wave[N];

    // Generate a sine wave
    generate_sine_wave(wave, N);

    // Perform FFT on the wave
    fft(wave, N);

    // Print the frequency spectrum
    printf("Frequency spectrum:\n");
    print_spectrum(wave, N);

    return 0;
}