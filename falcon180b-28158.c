//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double* signal) {
    int i;
    for (i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * i / N);
    }
}

// Function to perform Fourier Transform
void fourier_transform(double* signal, double* fourier_coeff) {
    int i, j;
    double sum = 0;

    // Compute Fourier coefficients
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            sum += signal[i] * cos(2 * PI * j * i / N);
        }
        fourier_coeff[i] = sum;
        sum = 0;
    }
}

// Function to plot frequency response
void plot_frequency_response(double* fourier_coeff) {
    int i;
    for (i = 0; i < N / 2; i++) {
        printf("%d %lf\n", i, fourier_coeff[i]);
    }
}

int main() {
    double signal[N], fourier_coeff[N / 2];

    // Generate a sine wave
    generate_sine_wave(signal);

    // Perform Fourier Transform
    fourier_transform(signal, fourier_coeff);

    // Plot frequency response
    plot_frequency_response(fourier_coeff);

    return 0;
}