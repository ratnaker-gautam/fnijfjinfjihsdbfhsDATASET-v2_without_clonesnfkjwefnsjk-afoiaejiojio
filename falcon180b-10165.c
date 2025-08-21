//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846
#define MAX_AMPLITUDE 1000

int main() {

    double x[N], y[N], z[N]; // Time domain signals
    double X[N], Y[N], Z[N]; // Frequency domain signals

    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / (N - 1)); // Sine wave in time domain
        y[i] = sin(2 * PI * i / (N - 1) + PI / 4); // Sine wave with phase shift in time domain
        z[i] = sin(2 * PI * i / (N - 1) - PI / 4); // Sine wave with negative phase shift in time domain
    }

    for (int i = 0; i < N; i++) {
        X[i] = 0;
        Y[i] = 0;
        Z[i] = 0;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                X[i] += x[j];
                Y[i] += y[j];
                Z[i] += z[j];
            } else {
                X[i] += x[j] * cos(2 * PI * i * j / (N - 1));
                Y[i] += y[j] * cos(2 * PI * i * j / (N - 1));
                Z[i] += z[j] * cos(2 * PI * i * j / (N - 1));
            }
        }
    }

    for (int i = 0; i < N; i++) {
        X[i] /= N;
        Y[i] /= N;
        Z[i] /= N;
    }

    for (int i = 0; i < N; i++) {
        double real = X[i];
        double imag = 0;
        if (i % 2 == 0) {
            imag = Y[i];
        } else {
            imag = -Y[i];
        }
        printf("(%d, %d)\n", (int)round(real * MAX_AMPLITUDE), (int)round(imag * MAX_AMPLITUDE));
    }

    return 0;
}