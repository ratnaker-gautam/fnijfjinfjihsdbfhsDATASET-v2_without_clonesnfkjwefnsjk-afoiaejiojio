//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Number of samples
#define Fs 44100 // Sampling frequency
#define PI 3.14159265358979323846 // Pi
#define TWO_PI 6.28318530717958647692 // 2*Pi

int main() {
    double x[N], y[N], z[N]; // Samples
    int i, j; // Loop indices
    double freq, amp, phase, t; // Signal parameters
    double sum, real, imag; // Fourier transform results

    // Generate a sine wave with a frequency of 1000 Hz and an amplitude of 1
    freq = 1000;
    amp = 1;
    phase = 0;
    t = 0;
    for (i = 0; i < N; i++) {
        x[i] = amp * sin(TWO_PI * freq * t + phase);
        t += 1.0 / Fs;
    }

    // Apply a low-pass filter to the signal
    for (i = 0; i < N; i++) {
        sum = 0.0;
        for (j = 0; j < N; j++) {
            sum += x[j] * cos(TWO_PI * i * j / N);
        }
        y[i] = sum;
    }

    // Compute the Fourier transform of the filtered signal
    for (i = 0; i < N; i++) {
        real = 0.0;
        imag = 0.0;
        for (j = 0; j < N; j++) {
            real += y[j] * cos(TWO_PI * i * j / N);
            imag -= y[j] * sin(TWO_PI * i * j / N);
        }
        z[i] = sqrt(real * real + imag * imag);
    }

    // Plot the frequency spectrum
    printf("Frequency (Hz)\tAmplitude\n");
    for (i = 0; i < N / 2; i++) {
        freq = i * Fs / N;
        amp = z[i] / N;
        printf("%d\t%f\n", freq, amp);
    }

    return 0;
}