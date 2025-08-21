//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1024 // number of samples
#define Fs 44100 // sampling frequency

// generate a sine wave with frequency 440 Hz
void generate_sine_wave(double *signal, int length) {
    double t = 0.0;
    for (int i = 0; i < length; i++) {
        signal[i] = sin(2 * PI * 440.0 * t);
        t += 1.0 / Fs;
    }
}

// apply a low-pass filter to the signal
void low_pass_filter(double *signal, int length) {
    double b = 0.1; // filter coefficient
    double a = 1 - b; // filter coefficient
    double y[N];
    double x[N];
    for (int i = 0; i < length; i++) {
        x[i] = signal[i];
    }
    y[0] = x[0];
    for (int i = 1; i < length; i++) {
        y[i] = a * x[i] + b * y[i - 1];
    }
    for (int i = 0; i < length; i++) {
        signal[i] = y[i];
    }
}

// compute the power spectral density of the signal
void power_spectral_density(double *signal, int length) {
    double freq[N / 2];
    double psd[N / 2];
    for (int i = 0; i < N / 2; i++) {
        freq[i] = i * Fs / N;
    }
    for (int i = 0; i < N / 2; i++) {
        double sum = 0.0;
        for (int j = 0; j < length; j++) {
            sum += signal[j] * cos(2 * PI * freq[i] * j / Fs);
        }
        psd[i] = sum * sum / length;
    }
    for (int i = 0; i < N / 2; i++) {
        printf("%f %f\n", freq[i], psd[i]);
    }
}

int main() {
    double signal[N];
    generate_sine_wave(signal, N);
    low_pass_filter(signal, N);
    power_spectral_density(signal, N);
    return 0;
}