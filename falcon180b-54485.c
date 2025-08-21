//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define fs 44100 // sampling frequency in Hz
#define pi 3.14159265358979323846 // constant pi

int main()
{
    double x[N], y[N], z[N]; // signal arrays
    int i;

    // generate a sine wave signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * pi * i * 440 / fs); // 440 Hz tone
    }

    // perform FFT on the signal
    fft(x, N);

    // generate a spectrogram
    for (i = 0; i < N; i++) {
        z[i] = abs(x[i]); // magnitude of FFT
    }

    // plot the spectrogram
    for (i = 0; i < N; i++) {
        printf("%d %d\n", i, z[i]);
    }

    return 0;
}

// function to perform FFT
void fft(double x[], int n)
{
    int i, j, k, m, is;
    double w, wk, wr, theta, t;

    theta = pi / n;
    w = exp(-2 * pi * theta);
    is = 1;

    for (m = 1; m < n; m++) {
        is *= 2;
        t = sin(theta * is / 2);
        wk = -2 * t * w;
        wr = cos(theta * is / 2);
        for (i = 0; i < n; i += is) {
            for (j = 0; j < m; j += is) {
                x[i + j] += x[i + j + m / 2] * wr;
                x[i + j] -= x[i + j + m / 2] * wk;
            }
        }
    }
}