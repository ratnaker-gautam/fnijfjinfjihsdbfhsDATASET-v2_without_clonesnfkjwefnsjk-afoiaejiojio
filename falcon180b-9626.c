//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLES 1000

int main() {
    double x[SAMPLES];
    double y[SAMPLES];
    double f[SAMPLES];
    double p[SAMPLES];
    double b[SAMPLES];
    double a[SAMPLES];
    double gain;

    // Generate a sine wave signal
    for (int i = 0; i < SAMPLES; i++) {
        x[i] = sin(2 * M_PI * i / SAMPLES);
    }

    // Apply a low-pass filter
    for (int i = 0; i < SAMPLES; i++) {
        y[i] = 0;
        for (int j = 0; j < i; j++) {
            y[i] += x[j] * (1 - (double)i / SAMPLES);
        }
        y[i] /= SAMPLES;
    }

    // Apply a high-pass filter
    for (int i = 0; i < SAMPLES; i++) {
        f[i] = 0;
        for (int j = i; j < SAMPLES; j++) {
            f[i] += x[j] * ((double)i / SAMPLES - (double)j / SAMPLES);
        }
        f[i] /= SAMPLES;
    }

    // Apply a band-pass filter
    for (int i = 0; i < SAMPLES; i++) {
        p[i] = 0;
        for (int j = 0; j < i; j++) {
            p[i] += x[j] * ((double)i / SAMPLES - (double)j / SAMPLES);
        }
        p[i] /= SAMPLES;
    }

    // Apply a band-stop filter
    for (int i = 0; i < SAMPLES; i++) {
        b[i] = 0;
        for (int j = 0; j < i; j++) {
            b[i] += x[j] * (1 - (double)i / SAMPLES);
        }
        b[i] /= SAMPLES;
    }

    // Apply a notch filter
    for (int i = 0; i < SAMPLES; i++) {
        a[i] = 0;
        for (int j = 0; j < i; j++) {
            a[i] += x[j] * (1 - (double)i / SAMPLES);
        }
        a[i] /= SAMPLES;
    }

    // Apply a peak filter
    for (int i = 0; i < SAMPLES; i++) {
        gain = 1;
        for (int j = 0; j < i; j++) {
            gain *= (1 - (double)i / SAMPLES);
        }
        a[i] = x[i] * gain;
    }

    // Plot the results
    for (int i = 0; i < SAMPLES; i++) {
        printf("%f ", x[i]);
        printf("%f ", y[i]);
        printf("%f ", f[i]);
        printf("%f ", p[i]);
        printf("%f ", b[i]);
        printf("%f ", a[i]);
        printf("\n");
    }

    return 0;
}