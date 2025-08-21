//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define Fs 44100 // sampling frequency
#define PI 3.14159265358979323846 // value of pi

int main() {
    float x[N], y[N], z[N]; // input, output and intermediate arrays
    float freq, amp, phase; // frequency, amplitude and phase shift variables
    int i; // loop index

    // generate a sine wave with frequency 440 Hz and amplitude 0.5
    freq = 440;
    amp = 0.5;
    phase = 0;
    for (i = 0; i < N; i++) {
        x[i] = amp * sin(2 * PI * freq * i / Fs + phase);
    }

    // apply a low-pass filter with cutoff frequency 1000 Hz
    for (i = 0; i < N; i++) {
        y[i] = x[i] * (1 - exp(-2 * PI * 1000 * i / Fs));
    }

    // apply a high-pass filter with cutoff frequency 200 Hz
    for (i = 0; i < N; i++) {
        z[i] = x[i] - y[i];
    }

    // plot the results
    printf("Time domain signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }
    printf("\n");

    printf("Frequency domain signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }
    printf("\n");

    printf("High-pass filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", z[i]);
    }
    printf("\n");

    return 0;
}