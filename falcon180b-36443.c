//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // signal length
#define M 512 // filter length
#define L 512 // decimation factor
#define PI 3.14159265358979323846

void fir_filter(double* signal, double* filter_coefs, int signal_length, int filter_length, int decimation_factor, double* output) {
    int i, j, k, n, m;
    double sum = 0.0;

    for (i = 0; i < signal_length; i += decimation_factor) {
        for (j = 0; j < filter_length; j++) {
            sum += signal[i + j * decimation_factor] * filter_coefs[j];
        }
        output[i / decimation_factor] = sum;
        sum = 0.0;
    }
}

int main() {
    int i, j;
    double signal[N], filter_coefs[M], output[N / L];

    // generate a random signal
    for (i = 0; i < N; i++) {
        signal[i] = rand() % 100;
    }

    // generate a low-pass filter
    for (i = 0; i < M; i++) {
        filter_coefs[i] = 1.0 / (1.0 + i * PI / (M - 1));
    }

    // apply the filter
    fir_filter(signal, filter_coefs, N, M, L, output);

    // print the results
    printf("Original signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (i = 0; i < N / L; i++) {
        printf("%f ", output[i]);
    }
    printf("\n");

    return 0;
}