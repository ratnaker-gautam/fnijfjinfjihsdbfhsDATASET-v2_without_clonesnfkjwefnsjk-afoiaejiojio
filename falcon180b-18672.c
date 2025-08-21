//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define N 1024 // Length of signal
#define M 256 // Length of filter
#define PI 3.14159265358979323846

void generate_signal(double* signal, int length) {
    int i;
    for (i = 0; i < length; i++) {
        signal[i] = sin(2 * PI * i / (double)length);
    }
}

void generate_filter(double* filter, int length) {
    int i;
    for (i = 0; i < length; i++) {
        filter[i] = 1.0 / (double)length;
    }
}

void convolution(double* signal, double* filter, double* output, int signal_length, int filter_length) {
    int i, j, k;
    for (i = 0; i < signal_length + filter_length - 1; i++) {
        output[i] = 0.0;
        for (j = 0; j < filter_length; j++) {
            k = i - j;
            if (k >= 0 && k < signal_length) {
                output[i] += signal[k] * filter[j];
            }
        }
    }
}

void print_vector(double* vector, int length) {
    int i;
    for (i = 0; i < length; i++) {
        printf("%f ", vector[i]);
    }
    printf("\n");
}

int main() {
    double signal[N], filter[M], output[N+M-1];
    int i;

    // Generate signal
    generate_signal(signal, N);

    // Generate filter
    generate_filter(filter, M);

    // Convolve signal and filter
    convolution(signal, filter, output, N, M);

    // Print results
    printf("Signal:\n");
    print_vector(signal, N);
    printf("Filter:\n");
    print_vector(filter, M);
    printf("Output:\n");
    print_vector(output, N+M-1);

    return 0;
}