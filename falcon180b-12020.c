//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: complete
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define N 1024 // number of samples
#define Fs 44100 // sampling rate

int main() {
    float x[N]; // time-domain signal
    float y[N]; // frequency-domain signal
    float f[N]; // frequency axis
    int i;

    // generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * 440 * i / Fs);
    }

    // perform FFT
    fft(x, y, N);

    // compute frequency axis
    for (i = 0; i < N; i++) {
        f[i] = i * Fs / N;
    }

    // plot frequency spectrum
    for (i = 0; i < N / 2; i++) {
        printf("%f %f\n", f[i], 2 * abs(y[i]) / N);
    }

    return 0;
}

void fft(float x[], float y[], int n) {
    int i, j, k, m, is, js, t;
    float w, wk, wr, theta, tempr, tempi;
    float *even, *odd;

    even = (float *) malloc(n * sizeof(float));
    odd = (float *) malloc(n * sizeof(float));

    for (i = 0; i < n; i++) {
        even[i] = x[i];
    }

    for (i = 0; i < n; i++) {
        odd[i] = 0;
    }

    for (m = 1; m < n; m *= 2) {
        is = 0;
        for (i = 0; i < n; i += 2 * m) {
            for (js = 0; js < m; js++) {
                wr = cos(2 * M_PI / m * js * is);
                wk = cos(2 * M_PI / m * (js + m / 2) * is);
                tempr = even[i + js];
                tempi = odd[i + js];
                even[i + js] = tempr + wk * tempi;
                odd[i + js] = tempi - wr * tempr;
            }
            is += 2 * m;
        }
    }

    for (i = 0; i < n; i++) {
        y[i] = even[i];
    }

    free(even);
    free(odd);
}