//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: lively
#include <stdio.h>
#include <math.h>
#include <complex.h>

// Function to perform convolution
double convolution(double* x, double* y, int n) {
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        result += x[i] * y[i];
    }
    return result;
}

// Function to perform filtering
double filter(double* x, double* h, int n) {
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        result += x[i] * h[i];
    }
    return result;
}

// Function to perform FFT
complex double fft(double* x, int n) {
    complex double result = { 0.0, 0.0 };
    for (int i = 0; i < n; i++) {
        result += (complex double) cos(2 * M_PI * i * x[i] / n);
    }
    return result;
}

int main() {
    // Define signal x
    double x[] = { 1.0, 2.0, 3.0, 4.0, 5.0 };

    // Define filter h
    double h[] = { 0.1, 0.2, 0.3, 0.4, 0.5 };

    // Define size of signal
    int n = sizeof(x) / sizeof(x[0]);

    // Perform convolution
    double result_convolution = convolution(x, h, n);
    printf("Result of convolution: %f\n", result_convolution);

    // Perform filtering
    double result_filtering = filter(x, h, n);
    printf("Result of filtering: %f\n", result_filtering);

    // Perform FFT
    complex double result_fft = fft(x, n);
    printf("Result of FFT: %f + %fi\n", creal(result_fft), cimag(result_fft));

    return 0;
}