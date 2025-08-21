//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // length of signal
#define M 512  // length of filter
#define PI 3.14159265358979323846

double signal[N]; // input signal
double filter[M]; // filter coefficients
double output[N]; // output signal

int main() {
    // generate input signal
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * i / N);
    }

    // generate filter coefficients
    for (int i = 0; i < M; i++) {
        filter[i] = sin(2 * PI * i / M);
    }

    // convolution
    for (int i = 0; i < N; i++) {
        output[i] = 0;
        for (int j = 0; j < M; j++) {
            output[i] += signal[i - j] * filter[j];
        }
    }

    // print results
    printf("Input signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");

    printf("Filter coefficients:\n");
    for (int i = 0; i < M; i++) {
        printf("%f ", filter[i]);
    }
    printf("\n");

    printf("Output signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", output[i]);
    }
    printf("\n");

    return 0;
}