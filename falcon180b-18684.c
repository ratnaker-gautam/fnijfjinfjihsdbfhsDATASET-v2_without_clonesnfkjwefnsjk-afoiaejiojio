//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of samples
#define Fs 44100 // sampling frequency
#define PI 3.14159265358979323846

int main() {
    double x[N]; // input signal
    double y[N]; // output signal
    double h[N]; // impulse response
    double freq; // frequency of interest
    int i, j;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2*PI*i/Fs) + rand()%10; // add some noise
    }

    // generate impulse response
    for (i = 0; i < N; i++) {
        h[i] = 0;
    }
    h[N/2] = 1;

    // apply low-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (j = 0; j < N; j++) {
            y[i] += h[j]*x[i-j];
        }
    }

    // find frequency of interest
    freq = 1000; // Hz
    for (i = 0; i < N; i++) {
        if (y[i] > 0.5) {
            freq = Fs*i/N;
            break;
        }
    }

    // display results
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

    printf("Frequency of interest: %f Hz\n", freq);

    return 0;
}