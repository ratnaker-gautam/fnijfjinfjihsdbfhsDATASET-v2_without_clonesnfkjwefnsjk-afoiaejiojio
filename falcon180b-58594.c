//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1000
#define PI 3.14159265358979323846

int main() {
    int n;
    int i;
    float x[N];
    float y[N];
    float t;
    float dt;
    float omega;
    float omega_rad;
    float sum;
    float real, imag;
    float magnitude;
    float phase;

    // Generate a sine wave with frequency 10 Hz
    for (i = 0; i < N; i++) {
        t = (float)i / 50.0; // Time in seconds
        x[i] = sin(2 * PI * 10 * t); // Sine wave with frequency 10 Hz
    }

    // Compute the discrete Fourier transform
    for (n = 0; n < N; n++) {
        sum = 0.0;
        for (i = 0; i < N; i++) {
            sum += x[i] * cos(2 * PI * (float)n * (float)i / N);
        }
        y[n] = sum;
    }

    // Plot the magnitude and phase of the Fourier transform
    printf("Magnitude:\n");
    for (n = 0; n < N / 2; n++) {
        magnitude = sqrt(y[n] * y[n] + y[N - n - 1] * y[N - n - 1]);
        printf("%d %f\n", n, magnitude);
    }

    printf("Phase:\n");
    for (n = 0; n < N / 2; n++) {
        real = y[n];
        imag = y[N - n - 1];
        phase = atan2(imag, real);
        printf("%d %f\n", n, phase * (180 / PI));
    }

    return 0;
}