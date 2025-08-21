//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 64 // number of samples
#define PI 3.14159265358979323846 // value of pi

// struct to hold complex number
typedef struct {
    double real;
    double imag;
} Complex;

// function to perform FFT
void fft(Complex* x, int n) {
    int i, j, k;
    Complex w;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            w.real = cos(2 * PI * j * i / n);
            w.imag = sin(2 * PI * j * i / n);
            x[i * n + j] = w;
        }
    }
}

// main function
int main() {
    Complex x[N]; // input signal
    Complex y[N]; // output signal
    int i;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i].real = sin(2 * PI * i / N);
        x[i].imag = 0;
    }

    // perform FFT
    fft(x, N);

    // print input and output signals
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%d: %lf + %lfi\n", i, x[i].real, x[i].imag);
    }

    printf("\nOutput signal:\n");
    for (i = 0; i < N; i++) {
        printf("%d: %lf + %lfi\n", i, y[i].real, y[i].imag);
    }

    return 0;
}