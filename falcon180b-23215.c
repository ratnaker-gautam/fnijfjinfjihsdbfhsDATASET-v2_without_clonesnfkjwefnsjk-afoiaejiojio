//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the length of the signal
#define N 1000

// Define the sampling frequency
#define fs 1000

// Define the signal frequency
#define f 50

// Define the time vector
double t[N];

// Define the signal vector
double x[N];

// Define the frequency vector
double f_vec[N];

// Define the FFT function
void fft(double x[], int n) {
    int i, j, k;
    double w_r, w_i, w_k;
    double temp_r, temp_i;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                continue;
            }
            w_r = cos(2 * M_PI * i * j / n);
            w_i = -sin(2 * M_PI * i * j / n);
            for (k = 0; k < n; k++) {
                temp_r = x[k] * w_r - x[k + i] * w_i;
                temp_i = x[k] * w_i + x[k + i] * w_r;
                x[k] = x[k + i];
                x[k + i] = temp_r + temp_i * 1i;
            }
        }
    }
}

// Define the main function
int main() {
    int i;
    double t_step;
    t_step = 1.0 / fs;
    for (i = 0; i < N; i++) {
        t[i] = i * t_step;
        x[i] = sin(2 * M_PI * f * t[i]);
    }
    fft(x, N);
    for (i = 0; i < N / 2; i++) {
        printf("%lf %lf\n", creal(x[i]), cimag(x[i]));
    }
    return 0;
}