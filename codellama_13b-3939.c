//Code Llama-13B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
/*
 * Digital signal processing example program
 * Rigorous style
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SAMPLES 1000

typedef struct {
    double real;
    double imag;
} Complex;

void fft(Complex *x, int n) {
    // Base case: n = 1
    if (n == 1) {
        x[0].real = x[0].real;
        x[0].imag = x[0].imag;
        return;
    }

    // Recursive case: n > 1
    int k, i;
    int n1 = n / 2;
    int n2 = n - n1;

    Complex *x1 = (Complex *)malloc(n1 * sizeof(Complex));
    Complex *x2 = (Complex *)malloc(n2 * sizeof(Complex));

    for (k = 0; k < n1; k++) {
        x1[k] = x[2 * k];
    }

    for (k = 0; k < n2; k++) {
        x2[k] = x[2 * k + 1];
    }

    fft(x1, n1);
    fft(x2, n2);

    for (k = 0; k < n1; k++) {
        Complex t = x1[k];
        x1[k].real = t.real + cos(2 * M_PI * k / n) * x2[k].real - sin(2 * M_PI * k / n) * x2[k].imag;
        x1[k].imag = t.imag + sin(2 * M_PI * k / n) * x2[k].real + cos(2 * M_PI * k / n) * x2[k].imag;
    }

    for (k = 0; k < n2; k++) {
        Complex t = x2[k];
        x2[k].real = t.real + cos(2 * M_PI * k / n) * x1[k].real - sin(2 * M_PI * k / n) * x1[k].imag;
        x2[k].imag = t.imag + sin(2 * M_PI * k / n) * x1[k].real + cos(2 * M_PI * k / n) * x1[k].imag;
    }

    for (i = 0; i < n; i++) {
        x[i] = x1[i];
    }

    free(x1);
    free(x2);
}

int main() {
    Complex x[MAX_SAMPLES];
    int n = MAX_SAMPLES;

    // Generate a random signal
    for (int i = 0; i < n; i++) {
        x[i].real = (double)rand() / RAND_MAX;
        x[i].imag = (double)rand() / RAND_MAX;
    }

    // Perform the FFT
    fft(x, n);

    // Print the results
    for (int i = 0; i < n; i++) {
        printf("%d: (%f, %f)\n", i, x[i].real, x[i].imag);
    }

    return 0;
}