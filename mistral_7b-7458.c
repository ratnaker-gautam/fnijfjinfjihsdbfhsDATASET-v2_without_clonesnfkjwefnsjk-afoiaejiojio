//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define Fs 8000
#define Q 2 // Order of Butterworth filter

typedef struct {
    double b[Q + 1];
    double a[Q + 1];
} Butterworth_Coeffs;

void butterworth_design(Butterworth_Coeffs* coeffs, double cutoff_freq, double sampling_freq) {
    double wn, z, b0, a1, a2;
    int i;

    wn = 2.0 * M_PI * cutoff_freq / sampling_freq;
    z = cexp(-I * wn);

    a1 = 1.0;
    a2 = (1.0 - pow(z, 2 * Q)) / (1.0 + pow(z, 2 * Q));

    b0 = 1.0 / (1.0 + a2);

    for (i = 0; i <= Q; i++) {
        coeffs->b[i] = b0 * pow(z, i);
        coeffs->a[i] = a1 * (i >= 1 ? coeffs->a[i - 1] + coeffs->a[i] : coeffs->a[i]);
        a1 *= i;
    }
}

void filter(double* input, double* output, Butterworth_Coeffs* coeffs, int length) {
    int i;
    double y, b0, b1, a1, a2;

    b0 = coeffs->b[0];
    for (i = 0; i < length; i++) {
        y = b0 * input[i];
        a1 = coeffs->a[0];
        a2 = coeffs->a[1];

        for (int j = 1; j <= Q; j++) {
            y += input[i - j] * coeffs->b[j + 1] - y * coeffs->a[j + 1];
            a1 *= i;
            a2 += a1 * coeffs->a[j];
        }

        output[i] = y / (a2 + a1 * coeffs->a[0]);
    }
}

int main() {
    double* input = calloc(N, sizeof(double));
    double* output = calloc(N, sizeof(double));
    Butterworth_Coeffs coeffs;
    int i;

    for (i = 0; i < N; i++)
        input[i] = 10.0 * sin(2.0 * M_PI * 0.2 * i / N); // Input signal generation

    butterworth_design(&coeffs, 0.5, Fs); // Butterworth filter design

    filter(input, output, &coeffs, N); // Filtering

    for (i = 0; i < N; i++)
        printf("%.4f\n", output[i]); // Displaying the output signal

    free(input);
    free(output);

    return 0;
}