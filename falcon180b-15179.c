//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define N 1024
#define Fs 44100
#define Fc 2000

int main() {
    int i, n, m;
    float t, dt, x[N], y[N], amp, freq, phase;
    float real[N], imag[N], mag[N];
    complex float cx[N], cy[N];

    // Initialize signal parameters
    amp = 1.0;
    freq = Fc / Fs;
    phase = 0.0;

    // Generate signal
    for(i = 0; i < N; i++) {
        t = (float)i / Fs;
        x[i] = amp * cos(2.0 * PI * freq * t + phase);
    }

    // Plot signal
    printf("Time\tSignal\n");
    for(i = 0; i < N; i++) {
        printf("%f\t%f\n", t, x[i]);
        t += dt;
    }

    // Perform FFT
    for(i = 0; i < N; i++) {
        cx[i] = x[i];
        cy[i] = 0.0;
    }
    fft(cx, cy, N);

    // Plot magnitude spectrum
    printf("\nFrequency\tMagnitude\n");
    for(i = 0; i < N/2; i++) {
        mag[i] = cabs(cx[i]) / N;
        printf("%f\t%f\n", i * Fs / N, mag[i]);
    }

    return 0;
}

void fft(complex float x[], complex float y[], int n) {
    int i, j, k, l;
    complex float w, u, v;

    for(l = 2; l <= n; l *= 2) {
        for(i = 0; i < n; i += l) {
            w = cexp(-2.0 * PI * I / l);
            for(j = 0; j < l/2; j++) {
                for(k = 0; k < n; k += l) {
                    u = x[k + j + i];
                    v = x[k + j + i + l/2];
                    x[k + j + i] = u + v;
                    x[k + j + i + l/2] = u - v;
                }
            }
        }
    }

    for(i = 0; i < n; i++) {
        y[i] = x[i];
    }
}