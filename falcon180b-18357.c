//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024 // number of samples
#define FS 44100 // sampling frequency

int main() {
    float x[N]; // time-domain signal
    float y[N]; // frequency-domain signal
    float window[N]; // window function
    int i;

    // generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * 440 * i / FS);
    }

    // apply window function
    for (i = 0; i < N; i++) {
        window[i] = 0.5 * (1 - cos(2 * M_PI * i / (N / 2)));
        x[i] *= window[i];
    }

    // perform FFT
    fft(x, N);

    // print magnitude spectrum
    for (i = 0; i < N / 2; i++) {
        printf("%d %f\n", i, cabs(y[i]));
    }

    return 0;
}

void fft(float x[], int n) {
    int i, j, k, m;
    float w, wr, wk, t;
    float even[n / 2], odd[n / 2];

    for (i = 0; i < n / 2; i++) {
        even[i] = x[2 * i];
        odd[i] = x[2 * i + 1];
    }

    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n / 2; i++) {
            w = cexp(-2 * M_PI * i * j / n);
            wr = 1.0;
            for (k = 0; k < m / 2; k++) {
                t = even[i + k];
                even[i + k] = even[i + k] + wr * odd[i + k];
                odd[i + k] = odd[i + k] - wr * t;
                wr *= w;
            }
        }
    }

    for (i = 0; i < n / 2; i++) {
        x[i] = even[i];
        x[i + n / 2] = odd[i];
    }
}