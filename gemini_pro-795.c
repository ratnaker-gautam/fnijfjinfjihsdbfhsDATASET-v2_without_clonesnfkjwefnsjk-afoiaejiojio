//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the complex number data type
typedef struct {
    double real;
    double imag;
} complex_t;

// Define the complex number operations
complex_t complex_add(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

complex_t complex_subtract(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

complex_t complex_multiply(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

complex_t complex_divide(complex_t a, complex_t b) {
    complex_t c;
    double denominator = b.real * b.real + b.imag * b.imag;
    c.real = (a.real * b.real + a.imag * b.imag) / denominator;
    c.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return c;
}

// Define the DFT function
void DFT(complex_t *x, int N, complex_t *X) {
    for (int k = 0; k < N; k++) {
        X[k].real = 0;
        X[k].imag = 0;
        for (int n = 0; n < N; n++) {
            double angle = -2 * M_PI * k * n / N;
            complex_t Wn;
            Wn.real = cos(angle);
            Wn.imag = sin(angle);
            complex_t product = complex_multiply(x[n], Wn);
            X[k] = complex_add(X[k], product);
        }
    }
}

// Define the IDFT function
void IDFT(complex_t *X, int N, complex_t *x) {
    for (int n = 0; n < N; n++) {
        x[n].real = 0;
        x[n].imag = 0;
        for (int k = 0; k < N; k++) {
            double angle = 2 * M_PI * k * n / N;
            complex_t Wk;
            Wk.real = cos(angle);
            Wk.imag = sin(angle);
            complex_t product = complex_multiply(X[k], Wk);
            x[n] = complex_add(x[n], product);
        }
        x[n].real /= N;
        x[n].imag /= N;
    }
}

// Define the main function
int main() {
    // Create the input signal
    int N = 8;
    complex_t x[N];
    for (int n = 0; n < N; n++) {
        x[n].real = sin(2 * M_PI * n / N);
        x[n].imag = 0;
    }

    // Create the output signal
    complex_t X[N];

    // Compute the DFT of the input signal
    DFT(x, N, X);

    // Compute the IDFT of the DFT signal
    complex_t y[N];
    IDFT(X, N, y);

    // Print the input and output signals
    printf("Input signal:\n");
    for (int n = 0; n < N; n++) {
        printf("%f + %fi\n", x[n].real, x[n].imag);
    }

    printf("DFT signal:\n");
    for (int k = 0; k < N; k++) {
        printf("%f + %fi\n", X[k].real, X[k].imag);
    }

    printf("IDFT signal:\n");
    for (int n = 0; n < N; n++) {
        printf("%f + %fi\n", y[n].real, y[n].imag);
    }

    return 0;
}