//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 256 // number of samples
#define PI 3.14159265358979323846 // pi

void generate_signal(double *signal) {
    int i;
    for (i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * i / N); // generate sine wave
    }
}

void apply_filter(double *signal, double *filter_coeffs, double *output) {
    int i, j;
    double sum = 0;
    for (i = 0; i < N; i++) {
        sum = 0;
        for (j = 0; j < N; j++) {
            sum += signal[j] * filter_coeffs[i - j]; // convolution
        }
        output[i] = sum;
    }
}

int main() {
    double signal[N], filter_coeffs[N], output[N];
    generate_signal(signal); // generate signal
    int i;
    for (i = 0; i < N; i++) {
        filter_coeffs[i] = sin(2 * PI * i / N); // generate filter coefficients
    }
    apply_filter(signal, filter_coeffs, output); // apply filter
    printf("Signal:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", signal[i]);
    }
    printf("\n");
    printf("Filter coefficients:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", filter_coeffs[i]);
    }
    printf("\n");
    printf("Output:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", output[i]);
    }
    printf("\n");
    return 0;
}