//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 200 // number of samples
#define L 10 // length of the window

// function to calculate the FFT
void fft(double x[], int n) {
    int i, j, k, m;
    double theta, w, wk, t;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                x[j] = 0;
            }
        }
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if ((i + j) % 2 == 0) {
                x[j] += x[i];
            } else {
                x[j] -= x[i];
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] /= n;
    }

    for (m = 1; m < n; m *= 2) {
        theta = -2 * M_PI / m;
        for (j = 0; j < n; j += m) {
            w = cos(theta * j) + 1i * sin(theta * j);
            for (k = 0; k < m; k++) {
                t = x[j + k] * w;
                x[j + k] = x[j + k] - t * conj(w);
            }
        }
    }
}

// function to apply windowing
void window(double x[], int n, int win_size) {
    int i;
    double sum = 0;

    for (i = 0; i < n; i++) {
        if (i >= win_size && i < n - win_size) {
            x[i] *= 0.5;
        } else if (i < win_size) {
            sum += x[i];
        } else if (i >= n - win_size) {
            sum += x[i];
        }
    }

    for (i = 0; i < n; i++) {
        x[i] /= sum;
    }
}

// function to generate a sine wave
void generate_sine(double x[], int n, int freq) {
    int i;
    double t = 2 * M_PI * freq / (double) n;

    for (i = 0; i < n; i++) {
        x[i] = sin(t * i);
    }
}

int main() {
    int i;
    double x[N], y[N];

    // generate a sine wave
    generate_sine(x, N, 100);

    // apply windowing
    window(x, N, L);

    // calculate the FFT
    fft(x, N);

    // print the results
    for (i = 0; i < N; i++) {
        printf("%.2f ", x[i]);
    }

    return 0;
}