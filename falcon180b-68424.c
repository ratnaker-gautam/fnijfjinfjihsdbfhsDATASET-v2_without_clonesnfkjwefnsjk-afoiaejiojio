//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define Fs 44100 // sampling frequency
#define Fc 2000 // cutoff frequency
#define B 0.7071 // gain

int main() {
    float x[N]; // input signal
    float y[N]; // output signal
    float b[4]; // coefficients
    float a[4]; // coefficients
    float h[4]; // impulse response
    float d[4]; // delay line
    int i;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * (i * Fc / Fs));
    }

    // calculate coefficients
    b[0] = 1;
    b[1] = -2 * B * cos(2 * M_PI * Fc / Fs);
    b[2] = B * 2 * cos(2 * M_PI * Fc / Fs);
    b[3] = -B * 2 * cos(2 * M_PI * Fc / Fs);
    a[0] = 1;
    a[1] = -2 * B * cos(2 * M_PI * Fc / Fs);
    a[2] = B * 2 * cos(2 * M_PI * Fc / Fs);
    a[3] = -B * 2 * cos(2 * M_PI * Fc / Fs);

    // calculate impulse response
    h[0] = b[0];
    h[1] = b[1];
    h[2] = b[2];
    h[3] = b[3];
    for (i = 0; i < 4; i++) {
        d[i] = 0;
        for (int j = 0; j < 4; j++) {
            d[i] += a[j] * h[i - j];
        }
    }

    // apply filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (int j = 0; j < 4; j++) {
            y[i] += d[j] * x[i - j];
        }
        x[i] = y[i];
    }

    // print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Output signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}