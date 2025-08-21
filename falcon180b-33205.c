//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void generate_signal(double*, int);
void apply_filter(double*, double*, int);
void plot_signal(double*, int);

int main() {
    int n;
    double signal[1000], filter_coeffs[5] = {1, -1, 2, -2, 1};

    // Generate a signal
    generate_signal(signal, 1000);

    // Apply a filter
    apply_filter(signal, filter_coeffs, 1000);

    // Plot the signal
    plot_signal(signal, 1000);

    return 0;
}

// Function to generate a signal
void generate_signal(double* signal, int n) {
    for (int i = 0; i < n; i++) {
        signal[i] = sin(2 * M_PI * i / n) + 0.5 * sin(4 * M_PI * i / n);
    }
}

// Function to apply a filter
void apply_filter(double* signal, double* filter_coeffs, int n) {
    double output[n];
    int i, j;

    for (i = 0; i < n; i++) {
        output[i] = 0;
        for (j = 0; j < 5; j++) {
            output[i] += filter_coeffs[j] * signal[(i - j + n) % n];
        }
    }

    for (i = 0; i < n; i++) {
        signal[i] = output[i];
    }
}

// Function to plot a signal
void plot_signal(double* signal, int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%lf ", signal[i]);
    }
    printf("\n");
}