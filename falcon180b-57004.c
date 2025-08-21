//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846
#define WINDOW_SIZE 64

int main() {
    // Generate a sine wave signal
    double frequency = 440; // Hz
    double amplitude = 0.5;
    double phase = 0;
    double t = 0;
    double dt = 1.0 / 44100; // Sampling rate
    double signal[N];

    for (int i = 0; i < N; i++) {
        t += dt;
        signal[i] = amplitude * sin(2 * PI * frequency * t + phase);
    }

    // Apply a window function to the signal
    double window[N];
    for (int i = 0; i < N; i++) {
        window[i] = 0.5 * (1 - cos(2 * PI * i / (N - 1)));
    }

    for (int i = 0; i < N; i++) {
        signal[i] *= window[i];
    }

    // Perform FFT on the signal
    double fft[N];
    for (int i = 0; i < N; i++) {
        fft[i] = signal[i];
    }

    for (int n = 1; n < N; n *= 2) {
        double angle = PI / n;
        for (int k = 0; k < N; k += 2 * n) {
            double c = cos(angle * k);
            double s = sin(angle * k);

            for (int i = 0; i < n; i++) {
                double fft_temp = fft[k + i] * c - fft[k + i + n / 2] * s;
                fft[k + i] = fft[k + i] * c + fft[k + i + n / 2] * s;
                fft[k + i + n / 2] = fft_temp;
            }
        }
    }

    // Plot the frequency spectrum
    for (int i = 0; i < N / 2; i++) {
        double freq = i * (double)44100 / N;
        double magnitude = sqrt(fft[i] * fft[i] + fft[i + 1] * fft[i + 1]);
        printf("%d %d %d\n", i, freq, magnitude * 100);
    }

    return 0;
}