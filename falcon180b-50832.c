//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

#define N 1024 // length of signal
#define M 512 // length of filter
#define PI 3.14159265358979323846

void generate_signal(double signal[N]) {
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * i / N);
    }
}

void generate_filter(double filter[M]) {
    for (int i = 0; i < M; i++) {
        filter[i] = sin(2 * PI * i / M);
    }
}

void convolution(double signal[N], double filter[M], double output[N]) {
    for (int i = 0; i < N; i++) {
        output[i] = 0;
        for (int j = 0; j < M; j++) {
            output[i] += signal[i - j + M] * filter[j];
        }
    }
}

int main() {
    double signal[N], filter[M], output[N];

    generate_signal(signal);
    generate_filter(filter);

    convolution(signal, filter, output);

    printf("Signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", signal[i]);
    }

    printf("\nFilter:\n");
    for (int i = 0; i < M; i++) {
        printf("%f ", filter[i]);
    }

    printf("\nOutput:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", output[i]);
    }

    return 0;
}