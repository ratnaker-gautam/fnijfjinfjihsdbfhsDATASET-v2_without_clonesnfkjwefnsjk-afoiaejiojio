//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 1024
#define NUM_SAMPLES 256

// Function prototypes
void generate_signal(float *signal);
void fft(float *real, float *imag, int n);
void print_frequency_spectrum(float *real, float *imag, int n);

int main() {
    // Create arrays for the signal and its FFT components
    float signal[NUM_SAMPLES];
    float real[NUM_SAMPLES];
    float imag[NUM_SAMPLES] = {0};

    // Generate the mystical signal
    generate_signal(signal);

    // Perform FFT on the signal
    for (int i = 0; i < NUM_SAMPLES; i++) {
        real[i] = signal[i];
    }
    fft(real, imag, NUM_SAMPLES);

    // Print the frequency spectrum
    printf("Frequency Spectrum:\n");
    print_frequency_spectrum(real, imag, NUM_SAMPLES);

    return 0;
}

// Function to generate a signal with mystical properties of sine and noise
void generate_signal(float *signal) {
    for (int i = 0; i < NUM_SAMPLES; i++) {
        signal[i] = 0.5 * sin(2.0 * M_PI * (i / 64.0)) + 
                     0.25 * sin(2.0 * M_PI * (i / 32.0)) + 
                     (rand() % 200 - 100) / 100.0; // Add random noise
    }
}

// Fast Fourier Transform (FFT) implementation
void fft(float *real, float *imag, int n) {
    if (n <= 1) return;

    // Divide step
    float even_real[n / 2], even_imag[n / 2];
    float odd_real[n / 2], odd_imag[n / 2];
    
    for (int i = 0; i < n / 2; i++) {
        even_real[i] = real[i * 2];
        even_imag[i] = imag[i * 2];
        odd_real[i] = real[i * 2 + 1];
        odd_imag[i] = imag[i * 2 + 1];
    }

    // Recursive FFT
    fft(even_real, even_imag, n / 2);
    fft(odd_real, odd_imag, n / 2);

    // Combine step
    for (int k = 0; k < n / 2; k++) {
        float t_real = cos(2 * M_PI * k / n) * odd_real[k] + sin(2 * M_PI * k / n) * odd_imag[k];
        float t_imag = -sin(2 * M_PI * k / n) * odd_real[k] + cos(2 * M_PI * k / n) * odd_imag[k];
        
        real[k] = even_real[k] + t_real;
        imag[k] = even_imag[k] + t_imag;
        real[k + n / 2] = even_real[k] - t_real;
        imag[k + n / 2] = even_imag[k] - t_imag;
    }
}

// Function to print the frequency spectrum
void print_frequency_spectrum(float *real, float *imag, int n) {
    for (int i = 0; i < n; i++) {
        float magnitude = sqrt(real[i] * real[i] + imag[i] * imag[i]);
        printf("Frequency %d: Magnitude = %.2f\n", i, magnitude);
    }
}