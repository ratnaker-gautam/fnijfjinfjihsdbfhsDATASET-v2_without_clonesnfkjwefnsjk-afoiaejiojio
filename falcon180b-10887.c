//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024 // Number of samples
#define FS 44100 // Sampling frequency
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double* data) {
    double frequency = 440; // Hz
    double amplitude = 0.5;
    double phase = 0;
    double t = 0;
    for (int i = 0; i < N; i++) {
        t = (double)i / FS;
        data[i] = amplitude * sin(2 * PI * frequency * t + phase);
    }
}

// Function to perform FFT
void fft(double* data, int n, int sign) {
    int logn = log(n) / log(2);
    int is = 1;
    for (int i = 0; i < logn; i++) {
        int m = is << i;
        for (int j = 0; j < n / m; j++) {
            double w = exp(-2 * PI * I * j * is / n);
            for (int k = 0; k < m / 2; k++) {
                double u = data[j * m + k];
                double v = data[j * m + k + m / 2];
                data[j * m + k] = u + v * w;
                data[j * m + k + m / 2] = u - v * w;
            }
        }
        is *= 2;
    }
}

// Function to plot frequency spectrum
void plot_spectrum(double* data, int n) {
    printf("Frequency (Hz)\tAmplitude\n");
    for (int i = 0; i < n / 2; i++) {
        double frequency = (double)i * FS / n;
        double amplitude = sqrt(data[i] * data[i] + data[n - i - 1] * data[n - i - 1]) / n;
        printf("%f\t%f\n", frequency, amplitude);
    }
}

int main() {
    double* data = (double*)malloc(N * sizeof(double));
    generate_sine_wave(data);
    fft(data, N, 1); // Forward FFT
    plot_spectrum(data, N / 2);
    free(data);
    return 0;
}