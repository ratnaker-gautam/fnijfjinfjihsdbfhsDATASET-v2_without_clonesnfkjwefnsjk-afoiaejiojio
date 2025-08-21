//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define N 8  // Size of the input signal (must be a power of 2)

// Function to swap two elements
void swap(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}

// Fast Fourier Transform (FFT) algorithm
void fft(double *real, double *imag, int n) {
    // Bit-reversal permutation
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (i < j) {
            swap(&real[i], &real[j]);
            swap(&imag[i], &imag[j]);
        }
        int m = n / 2;
        while (m <= j) {
            j -= m;
            m /= 2;
        }
        j += m;
    }

    // FFT computation
    for (int s = 1; s <= log2(n); s++) {
        int m = 1 << s;      // m = 2^s
        double wm_real = cos(2 * M_PI / m);
        double wm_imag = -sin(2 * M_PI / m);
        for (int j = 0; j < n; j += m) {
            double wr_real = 1.0;
            double wr_imag = 0.0;
            for (int k = 0; k < m / 2; k++) {
                double t_real = wr_real * real[j + k + m / 2] - wr_imag * imag[j + k + m / 2];
                double t_imag = wr_real * imag[j + k + m / 2] + wr_imag * real[j + k + m / 2];
                real[j + k + m / 2] = real[j + k] - t_real;
                imag[j + k + m / 2] = imag[j + k] - t_imag;
                real[j + k] += t_real;
                imag[j + k] += t_imag;

                double temp_real = wr_real * wm_real - wr_imag * wm_imag;
                wr_imag = wr_real * wm_imag + wr_imag * wm_real;
                wr_real = temp_real;
            }
        }
    }
}

// Function to compute the magnitude spectrum
void magnitude_spectrum(double *real, double *imag, double *magnitude, int n) {
    for (int i = 0; i < n; i++) {
        magnitude[i] = sqrt(real[i] * real[i] + imag[i] * imag[i]);
    }
}

// Main function
int main() {
    double real[N] = { 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };  // Example signal: impulse at first sample
    double imag[N] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 }; // Imaginary part
    double magnitude[N]; // Array to hold the magnitude spectrum

    // Output original signal
    printf("Original signal:\n");
    for (int i = 0; i < N; i++) {
        printf("Sample %d: %f + %fi\n", i, real[i], imag[i]);
    }

    // Perform FFT
    fft(real, imag, N);

    // Calculate magnitude spectrum
    magnitude_spectrum(real, imag, magnitude, N);

    // Output the magnitude spectrum
    printf("\nMagnitude Spectrum:\n");
    for (int i = 0; i < N; i++) {
        printf("Frequency bin %d: %f\n", i, magnitude[i]);
    }

    return 0;
}