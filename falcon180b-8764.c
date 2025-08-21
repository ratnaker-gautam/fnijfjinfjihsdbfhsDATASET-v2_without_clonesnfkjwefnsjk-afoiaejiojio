//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the power of a number
double power(double x, int y) {
    double result = 1.0;

    for (int i = 0; i < y; i++) {
        result *= x;
    }

    return result;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    int result = 1;

    for (int i = 1; i <= n; i++) {
        result *= i;
    }

    return result;
}

// Function to calculate the Fourier transform of a signal
void fourier_transform(double* signal, int n, double* fourier_coefficients) {
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        sum += signal[i];
    }

    double factor = 2.0 / n;

    for (int i = 0; i < n; i++) {
        fourier_coefficients[i] = factor * signal[i];
    }

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i % 2 == 0) {
                fourier_coefficients[i] += signal[j] * cos(PI * j * i / n);
            } else {
                fourier_coefficients[i] -= signal[j] * cos(PI * j * i / n);
            }
        }
    }
}

// Function to calculate the inverse Fourier transform of a signal
void inverse_fourier_transform(double* fourier_coefficients, int n, double* signal) {
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        sum += fourier_coefficients[i];
    }

    double factor = 2.0 / n;

    for (int i = 0; i < n; i++) {
        signal[i] = factor * fourier_coefficients[i];
    }

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i % 2 == 0) {
                signal[j] += fourier_coefficients[i] * cos(PI * j * i / n);
            } else {
                signal[j] -= fourier_coefficients[i] * cos(PI * j * i / n);
            }
        }
    }
}

int main() {
    double signal[8] = {1.0, 2.0, 3.0, 4.0, 3.0, 2.0, 1.0, 0.0};
    int n = 8;
    double fourier_coefficients[8];
    double inverse_fourier_coefficients[8];

    fourier_transform(signal, n, fourier_coefficients);

    for (int i = 0; i < n; i++) {
        printf("Fourier coefficient %d: %lf\n", i, fourier_coefficients[i]);
    }

    inverse_fourier_transform(fourier_coefficients, n, inverse_fourier_coefficients);

    for (int i = 0; i < n; i++) {
        printf("Inverse Fourier coefficient %d: %lf\n", i, inverse_fourier_coefficients[i]);
    }

    return 0;
}