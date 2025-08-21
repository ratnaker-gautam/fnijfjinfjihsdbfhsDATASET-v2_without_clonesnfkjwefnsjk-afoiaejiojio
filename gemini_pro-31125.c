//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// A structure to hold a complex number
typedef struct {
    double real;
    double imag;
} complex_t;

// A function to calculate the magnitude of a complex number
double magnitude(complex_t c) {
    return sqrt(c.real * c.real + c.imag * c.imag);
}

// A function to calculate the phase of a complex number
double phase(complex_t c) {
    return atan2(c.imag, c.real);
}

// A function to calculate the DFT of a real-valued signal
void dft(double *x, complex_t *X, int N) {
    for (int k = 0; k < N; k++) {
        X[k].real = 0;
        X[k].imag = 0;
        for (int n = 0; n < N; n++) {
            X[k].real += x[n] * cos(2 * M_PI * k * n / N);
            X[k].imag += x[n] * sin(2 * M_PI * k * n / N);
        }
    }
}

// A function to calculate the IDFT of a complex-valued signal
void idft(complex_t *X, double *x, int N) {
    for (int n = 0; n < N; n++) {
        x[n] = 0;
        for (int k = 0; k < N; k++) {
            x[n] += X[k].real * cos(2 * M_PI * k * n / N) + X[k].imag * sin(2 * M_PI * k * n / N);
        }
    }
}

int main() {
    // Define the input signal
    double x[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int N = sizeof(x) / sizeof(double);

    // Calculate the DFT of the input signal
    complex_t X[N];
    dft(x, X, N);

    // Print the magnitude and phase of each frequency component
    for (int k = 0; k < N; k++) {
        printf("Frequency component %d: magnitude = %f, phase = %f\n", k, magnitude(X[k]), phase(X[k]));
    }

    // Calculate the IDFT of the output signal
    double y[N];
    idft(X, y, N);

    // Print the reconstructed signal
    for (int n = 0; n < N; n++) {
        printf("Reconstructed signal: %f\n", y[n]);
    }

    return 0;
}