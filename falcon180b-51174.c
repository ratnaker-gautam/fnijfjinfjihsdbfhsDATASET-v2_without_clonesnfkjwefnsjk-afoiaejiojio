//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256
#define PI 3.14159265358979323846

int main() {

    // Declare variables
    int i, j;
    float x[N], y[N];
    float t;
    float dt;
    float f;
    float fs;
    float tmax;
    float tmin;

    // Initialize variables
    t = 0.0;
    dt = 1.0 / (float)N;
    f = 50.0;
    fs = 1000.0;
    tmax = dt * (float)N;
    tmin = 0.0;

    // Generate sine wave
    for (i = 0; i < N; i++) {
        t += dt;
        if (t > tmax) {
            t = tmin;
        }
        x[i] = sin(2 * PI * f * t);
    }

    // Perform FFT
    for (i = 0; i < N; i++) {
        y[i] = x[i];
    }
    for (i = 1; i < N; i *= 2) {
        for (j = 0; j < N; j += 2 * i) {
            float theta = PI / (float)i;
            float w = cos(theta) - 1.0i * sin(theta);
            float u = y[j] + y[j + i];
            float v = y[j] - y[j + i];
            y[j] = u + w * v;
            y[j + i] = u - w * v;
        }
    }

    // Print results
    printf("Sample rate: %f Hz\n", fs);
    printf("Frequency: %f Hz\n", f);
    printf("Time: %f seconds\n", tmax);
    for (i = 0; i < N / 2; i++) {
        printf("Frequency %d: %f\n", i, fs / (float)i);
    }

    return 0;
}