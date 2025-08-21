//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    float real;
    float imag;
} complex;

complex multiply_complex(complex a, complex b) {
    complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

void butterworth_filter(float *input, float *output, int length, float cutoff) {
    complex b[3];
    complex a[3];
    float w, xr, xi, yr, yi;
    int i;

    a[0].real = 1.0;
    a[0].imag = 0.0;
    a[1].real = -2.0 * cos(cutoff * PI);
    a[1].imag = -2.0 * sin(cutoff * PI);
    a[2].real = 1.0;

    b[0].real = 1.0 / (a[0].real * a[1].real + a[0].imag * a[1].imag);
    b[0].imag = -a[2].real * b[0].real;

    for (i = 0; i < length; i++) {
        xr = input[i];
        xi = 0.0;

        w = 2.0 * PI * (i + 0.5) / length;

        yr = xr * b[0].real;
        yi = xi * b[0].real + xr * b[0].imag;

        output[i] = yr;

        for (int j = 1; j < 3; j++) {
            xr = xi;
            xi = -a[j].real * xr - a[j].imag * xi + input[i + j];
        }

        output[i] += yi;
    }
}

int main() {
    int N = 1024;
    float input[N], output[N];
    float cutoff = 0.5;

    for (int i = 0; i < N; i++) {
        input[i] = sin(2.0 * PI * i / N);
    }

    butterworth_filter(input, output, N, cutoff);

    for (int i = 0; i < N; i++) {
        printf("%.10f\n", output[i]);
    }

    return 0;
}