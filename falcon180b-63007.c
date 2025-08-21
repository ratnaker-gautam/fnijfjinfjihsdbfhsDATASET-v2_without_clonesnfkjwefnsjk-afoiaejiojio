//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256 // number of samples
#define FS 44100 // sampling frequency
#define PI 3.14159265358979323846

int main() {

    // generate a sine wave with frequency 440 Hz
    double t[N];
    for (int n = 0; n < N; n++) {
        t[n] = (double)n / FS;
    }
    double x[N];
    for (int n = 0; n < N; n++) {
        x[n] = sin(2 * PI * 440 * t[n]);
    }

    // apply a low-pass filter to the signal
    double b[3] = {1, -2, 1};
    double a[3] = {1, -2, 1};
    double y[N];
    for (int n = 0; n < N; n++) {
        double x_n = x[n];
        double y_n = 0;
        for (int k = 0; k < 3; k++) {
            y_n += b[k] * x[n - k] - a[k] * y[n - k - 1];
        }
        y[n] = y_n;
    }

    // compute the power spectral density of the signal
    double P[N];
    for (int n = 0; n < N; n++) {
        double x_n = x[n];
        double y_n = y[n];
        double P_n = x_n * x_n + y_n * y_n;
        P[n] = P_n;
    }

    // print the results
    printf("Time domain signal:\n");
    for (int n = 0; n < N; n++) {
        printf("%f\n", x[n]);
    }
    printf("\n");

    printf("Frequency domain signal:\n");
    for (int n = 0; n < N; n++) {
        printf("%f\n", P[n]);
    }

    return 0;
}