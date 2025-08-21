//Code Llama-13B DATASET v1.0 Category: Digital signal processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the discrete Fourier transform (DFT) of a sequence
void dft(double x[], int n) {
    // Initialize the complex DFT of x
    double X[n];
    for (int k = 0; k < n; k++) {
        X[k] = 0;
    }

    // Perform the DFT
    for (int k = 0; k < n; k++) {
        for (int n = 0; n < n; n++) {
            X[k] += x[n] * cos(2 * M_PI * k * n / n) - x[n] * sin(2 * M_PI * k * n / n);
        }
    }
}

// Function to calculate the inverse discrete Fourier transform (IDFT) of a sequence
void idft(double X[], int n) {
    // Initialize the complex IDFT of X
    double x[n];
    for (int k = 0; k < n; k++) {
        x[k] = 0;
    }

    // Perform the IDFT
    for (int k = 0; k < n; k++) {
        for (int n = 0; n < n; n++) {
            x[k] += X[n] * cos(2 * M_PI * k * n / n) + X[n] * sin(2 * M_PI * k * n / n);
        }
    }
}

int main() {
    // Define the sample rate and the length of the signal
    double fs = 1000;
    int n = 1000;

    // Define the signal
    double signal[n];
    for (int i = 0; i < n; i++) {
        signal[i] = sin(2 * M_PI * 10 * i / fs);
    }

    // Calculate the DFT of the signal
    dft(signal, n);

    // Calculate the IDFT of the DFT of the signal
    idft(signal, n);

    // Print the original signal and the recovered signal
    printf("Original signal:\n");
    for (int i = 0; i < n; i++) {
        printf("%f ", signal[i]);
    }
    printf("\nRecovered signal:\n");
    for (int i = 0; i < n; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");

    return 0;
}