//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: brave
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to compute the DFT of a signal
void dft(int signal[], int N, double* result) {
    int n;
    double c, cn, s, sm;

    for (n = 0; n < N; n++) {
        c = (double) signal[n];
        cn = cos(2.0 * M_PI * n / N);
        s = sin(2.0 * M_PI * n / N);
        sm = 1.0 / N;

        result[n] = c * cn - s * sm;
    }
}

// Function to plot the DFT of a signal
void plot_dft(double result[], int N) {
    int i;

    printf("Real Part: ");
    for (i = 0; i < N; i++) {
        printf("%f ", result[i]);
    }
    printf("\n");

    printf("Imaginary Part: ");
    for (i = 0; i < N; i++) {
        printf("%f ", result[i] * 2.0);
    }
    printf("\n");
}

// Function to generate a test signal
void generate_signal(int signal[], int N) {
    int i;

    for (i = 0; i < N; i++) {
        signal[i] = (rand() % 100) / 100.0;
    }
}

int main() {
    int N = 1024;
    int signal[N];
    double result[N];
    int i;

    // Generate a test signal
    generate_signal(signal, N);

    // Compute the DFT of the signal
    dft(signal, N, result);

    // Plot the DFT of the signal
    plot_dft(result, N);

    return 0;
}